"""Parser and dumper for WinDAS .prc adjustment-procedure files.

Layout recovered from windas.exe.bak (see docs/notes_prc.md):
  * loader      0x42f074  reads 0x80-byte header, then up to 255 0x80-byte step records
  * step loop   0x42f85f  per-step SG set / wait / dispatch / auto-advance
  * step exec   0x4302e2  switch on record byte 0x19 (the "JOB" code)

File = N * 0x80 bytes.  Record 0 is the header, records 1..N-1 are steps.
Bytes the program never reads are reported as "unused"; runs that are all
0xCD are MSVC debug-heap fill (uninitialised editor struct), anything else in
an unused area is stale data left by the editor (DasEdit) from an earlier
step type or an earlier, longer name.

Usage:
  python -I tools/prc.py FILE_OR_DIR [...]          dump readable text
  python -I tools/prc.py --check FILE_OR_DIR [...]  parse everything, list problems only
  python -I tools/prc.py --raw ...                   also print unused/stale byte runs
"""
import os
import struct
import sys

REC = 0x80
MAX_STEPS = 255          # loader loop: index 1..0xFF

# Button ids -> labels (string table built at 0x42d3ed into 0x46009c[]).
BUTTONS = ["NON", "OK", "CANCEL", "READJUST", "FAIL_INFO", "TEST", "BYPASS",
           "CONTINUE", "VERIFY", "MAGENTA", "WHITE", "PIN", "KEY", "TILT",
           "OTHER", "LCC", "ADJUST", "PREVIOUS", "RED", "GREEN", "BLUE",
           "NEXT", "HIGH", "LOW"]

# Wait code (record byte 0x17) -> milliseconds, from the switch at 0x435867.
WAIT_MS = {1: 10, 2: 20, 3: 30, 4: 40, 5: 50, 6: 60, 7: 70, 8: 80, 9: 90, 10: 100,
           11: 150, 12: 200, 13: 250, 14: 300, 15: 350, 16: 400, 17: 450, 18: 500,
           19: 600, 20: 700, 21: 800, 22: 900, 23: 1000, 24: 1500, 25: 2000,
           26: 2500, 27: 3000, 28: 3500, 29: 4000, 30: 4500, 31: 5000, 32: 6000,
           33: 7000, 34: 8000, 35: 9000, 36: 10000, 37: 15000, 38: 20000,
           39: 25000, 40: 30000}

# ---------------------------------------------------------------- field kinds
# (name, offset, kind, count)
#   kind: 'reg'  u16 register id (hi byte = register group, lo = index), list ends at 0xFFFF
#         'regp' like reg but list ends at the first value < 1 (signed)   [adjust lists]
#         'reg1' a single register id, 0xFFFF = none
#         'reg0' register list that ends at the first 0 (JOB_DCNV_RST)
#         'regs4' fixed-length register list, all entries used
#         'msg'  u16 message id (hi byte 'A'..'R' = message table, lo = index), ends at 0xFFFF
#         'btn'  u8 button id, list ends at 0
#         'jmp'  u8 step number to jump to (0 = next step)
#         'vix'  u8 V-variable index 1..100, list ends at 0
#         's16'  signed 16-bit value(s)
#         'u8'   byte value(s)
#         'cstr' NUL-terminated string (max `count` bytes)
ADJ_COMMON = [("messages", 0x1A, "msg", 8),
              ("buttons", 0x2A, "btn", 5),
              ("jumps", 0x2F, "jmp", 5)]

# code: (name, auto_advance, fields, note)
#   auto_advance: True = step runs and the loop moves on; False = waits for an F-key/button.
#   name with '?' = no name string in the exe; name is ours.
OPCODES = {
    0x01: ("ADJUST", False, ADJ_COMMON + [("adjust_regs", 0x34, "regp", 8)],
           "show messages + sliders for up to 8 registers; user adjusts, then presses a button"),
    0x02: ("MESSAGE", False, ADJ_COMMON,
           "show messages and buttons only (operator instruction / question)"),
    0x03: ("JOB_SERVICE_SAVE", True, [], "write model's service-save register (model+0x14) with 0"),
    0x04: ("JOB_USER_SAVE", True, [], "write model's user-save register (model+0x16) with 0"),
    0x05: ("JOB_COLOR_SAVE", True, [], "write model's color-save register (model+0x22) with 0"),
    0x06: ("JOB_AUDIO_SAVE", True, [], "write model's audio-save register (model+0x18) with 0"),
    0x07: ("JOB_READ", True, [("regs", 0x1A, "reg", 25), ("to_V", 0x4C, "u8", 25)],
           "read each register into V[to_V[i]]"),
    0x08: ("JOB_WRITE", True, [("regs", 0x1A, "reg", 25), ("from_V", 0x4C, "u8", 25)],
           "write V[from_V[i]] to each register"),
    0x09: ("JOB_REG_WRITE", True, [("regs", 0x1A, "reg", 25), ("values", 0x4C, "s16", 25)],
           "write a constant to each register"),
    0x0A: ("JOB_FACTORY", True, [], "modal factory dialog (which dialog depends on SG type)"),
    0x0B: ("JOB_FAIL_INFO", True, [], "modal fail-info dialog"),
    0x0C: ("JOB_MATH", True, [("expr", 0x1A, "cstr", 0x7E - 0x1A)],
           "evaluate 'Vn=expr' over V variables (+ - * / & and parentheses)"),
    0x0D: ("SKIP", True, [], "no-op; also skips the SG/wait prologue"),
    0x0E: ("JOB_ABL", True, [("to_V", 0x1A, "u8", 1)],
           "read the model's ABL register (model+0x28) into V[to_V]"),
    0x0F: ("JOB_RSV_SET", True, [("regs", 0x1A, "reg", 25)],
           "remember a list of 'reserve' registers"),
    0x10: ("JOB_RSV_READ", True, [], "read all reserve registers into a save buffer"),
    0x11: ("JOB_RSV_WRITE", True, [], "write the save buffer back to the reserve registers"),
    0x12: ("JOB_RGB_MIN_JMP", True, [("regs", 0x1A, "reg", 3), ("jumps", 0x20, "jmp", 3)],
           "read 3 registers, jump to the step paired with the smallest value"),
    0x13: ("JOB_RGB_MAX_JMP", True, [("regs", 0x1A, "reg", 3), ("jumps", 0x20, "jmp", 3)],
           "read 3 registers, jump to the step paired with the largest value"),
    0x14: ("JOB_IRE_SET", True, [("ire", 0x1A, "s16", 1), ("box_pct", 0x1C, "s16", 1)],
           "set generator window pattern level (IRE 0..100) and box size (0..100 %)"),
    0x15: ("JOB_MAX_MIN", True, [("mode", 0x1A, "s16", 1), ("V_list", 0x1C, "vix", 25),
                                  ("result_V", 0x35, "u8", 1)],
           "mode 1: V[result]=max(V_list); mode 2: min"),
    0x16: ("JOB_SG_SET", True, [("reg_set1", 0x1A, "reg1", 1), ("toggle_regA", 0x1C, "reg1", 1),
                                 ("toggle_regB", 0x1E, "reg1", 1), ("toggle_regC", 0x20, "reg1", 1)],
           "write 1 to reg_set1; remember 3 toggle registers used for colour on SG type 9"),
    0x17: ("JOB_DCNV_COND", True, [("grid_cols", 0x1A, "u8", 1), ("grid_rows", 0x1B, "u8", 1),
                                    ("row_bypass_jumps", 0x1C, "jmp", 15), ("reset_reg", 0x36, "reg1", 1)],
           "set up the dynamic-convergence point grid"),
    0x18: ("JOB_DCNV_RST", True, [("base_regs", 0x1A, "reg0", 11), ("values", 0x30, "s16", 11),
                                   ("counts", 0x46, "u8", 11)],
           "for each i (until base_regs[i]==0): write values[i] to registers base..base+counts[i]-1"),
    0x19: ("DCNV_ADJUST?", False, [("grid_x", 0x1A, "u8", 1), ("grid_y", 0x1B, "u8", 1),
                                   ("adjust_regs", 0x1C, "regp", 8), ("buttons", 0x2C, "btn", 5),
                                   ("jumps", 0x31, "jmp", 5), ("messages", 0x36, "msg", 5)],
           "convergence-point adjust at grid cell (x,y); needs a prior JOB_DCNV_COND"),
    0x1A: ("DCNV_TABLE?", True, [("column", 0x1A, "s16", 1), ("table", 0x1C, "reg", 48)],
           "fill column (1..4) of the 48x4 DCNV jump table (matched against DCNV_ADJUST regs)"),
    0x1B: ("ADJUST_MONITOR?", False, ADJ_COMMON + [("adjust_regs", 0x34, "regp", 8),
                                                   ("monitor_regs", 0x44, "reg", 8),
                                                   ("monitor_delay_ms", 0x54, "s16", 8)],
           "ADJUST plus up to 4 read-back registers shown after each change (delay before each read)"),
    0x1C: ("PRODUCT_INFO?", False, ADJ_COMMON + [("year_reg", 0x34, "reg1", 1), ("week_reg", 0x36, "reg1", 1),
                                                 ("serial_regs", 0x38, "regs4", 4)],
           "YEAR/WEEK/SERIAL entry; on button: year-1990, week 0..53, serial as 4 bytes LSB first"),
    0x1D: ("ADJUST_RESULT?", False, ADJ_COMMON + [("adjust_regs", 0x34, "regp", 8),
                                                  ("monitor_regs", 0x46, "regs4", 2),
                                                  ("trigger_reg", 0x4A, "reg1", 1),
                                                  ("trigger_value", 0x4C, "s16", 1)],
           "ADJUST; after each change write trigger_reg=trigger_value, wait 300 ms, show 2 read-back regs"),
    0x1E: ("POLARITY_SWEEP?", False, ADJ_COMMON,
           "per-mode register sweep driven by model tables (0x437ea5), then messages/buttons"),
    0x1F: ("POLARITY_SHOW?", False, ADJ_COMMON,
           "read/show per-mode polarity registers (0x4383da), then messages/buttons"),
    0x28: ("END?", True, [], "last record of every file; no handler (falls through switch)"),
    0x63: ("EMPTY", True, [], "in-memory fill for unused slots; never seen on disk"),
}


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def s16(b, o):
    return struct.unpack_from("<h", b, o)[0]


def cstr(b):
    n = b.find(b"\0")
    return (b if n < 0 else b[:n]).decode("latin1"), (len(b) if n < 0 else n + 1)


def fmt_reg(v):
    return "none" if v == 0xFFFF else f"{v >> 8:02X}:{v & 0xFF:02X}"


def fmt_msg(v):
    hi = v >> 8
    if 0x41 <= hi <= 0x5A:
        return f"{chr(hi)}{v & 0xFF}"
    return f"?{v:04X}"


class Field:
    def __init__(self, name, off, kind, count):
        self.name, self.off, self.kind, self.count = name, off, kind, count

    @property
    def size(self):
        if self.kind in ("reg", "regp", "reg1", "reg0", "regs4", "msg", "s16"):
            return 2 * self.count
        return self.count

    def decode(self, r):
        o, k, n = self.off, self.kind, self.count
        if k == "cstr":
            s, _ = cstr(r[o:o + n])
            return s
        if k in ("reg", "msg"):
            out = []
            for i in range(n):
                v = u16(r, o + 2 * i)
                if v == 0xFFFF:
                    break
                out.append(v)
            return out
        if k == "regp":
            out = []
            for i in range(n):
                v = s16(r, o + 2 * i)
                if v < 1:
                    break
                out.append(v & 0xFFFF)
            return out
        if k == "reg1":
            return u16(r, o)
        if k == "regs4":
            return [u16(r, o + 2 * i) for i in range(n)]
        if k == "reg0":
            out = []
            for i in range(n):
                v = u16(r, o + 2 * i)
                if v == 0:
                    break
                out.append(v)
            return out
        if k == "s16":
            vals = [s16(r, o + 2 * i) for i in range(n)]
            return vals[0] if n == 1 else vals
        if k in ("btn", "vix"):
            out = []
            for i in range(n):
                if r[o + i] == 0:
                    break
                out.append(r[o + i])
            return out
        vals = list(r[o:o + n])          # u8 / jmp
        return vals[0] if n == 1 else vals


class Step:
    def __init__(self, index, raw):
        self.index = index
        self.raw = raw
        self.name, nlen = cstr(raw[0:0x14])
        self.name_len = nlen               # bytes incl. NUL that the program sees
        self.signal = raw[0x14]
        self.pattern = raw[0x15]
        self.rgb = raw[0x16]
        self.wait = raw[0x17]
        self.pad18 = raw[0x18]
        self.op = raw[0x19]
        spec = OPCODES.get(self.op)
        self.opname = spec[0] if spec else f"UNKNOWN_{self.op:02X}"
        self.fields = [Field(*f) for f in spec[2]] if spec else []
        self.values = {f.name: f.decode(raw) for f in self.fields}

    def used_mask(self):
        """Bytes windas.exe reads for this record (conservative: whole declared field)."""
        m = bytearray(REC)
        for i in range(self.name_len):
            m[i] = 1
        if self.op != 0x0D:                  # SKIP returns before the SG/wait prologue
            for i in range(0x14, 0x18):
                m[i] = 1
        m[0x19] = 1
        for f in self.fields:
            if f.kind == "cstr":
                _, n = cstr(self.raw[f.off:f.off + f.count])
                for i in range(f.off, f.off + n):
                    m[i] = 1
            else:
                for i in range(f.off, f.off + f.size):
                    m[i] = 1
        return m


def _cls(b):
    return 0 if b == 0xCD else (1 if b == 0 else 2)


def _kind(chunk):
    """Classify an unread run: 0xCD heap fill, zero padding, or other stale editor data."""
    if chunk == b"\xCD" * len(chunk):
        return "fill"
    if chunk == b"\0" * len(chunk):
        return "zero"
    return "stale"


class PrcFile:
    def __init__(self, path):
        self.path = path
        self.data = open(path, "rb").read()
        self.problems = []
        d = self.data
        if len(d) < REC:
            self.problems.append(f"file shorter than one record ({len(d)} bytes)")
            self.steps = []
            return
        if len(d) % REC:
            self.problems.append(f"size {len(d)} is not a multiple of 0x80 (trailing {len(d) % REC} bytes ignored by loader)")
        h = d[:REC]
        self.chs, self.chs_len = cstr(h[0:0x0C])
        self.title, self.title_len = cstr(h[0x0C:0x2A])
        self.step_count = s16(h, 0x2A)
        nrec = len(d) // REC
        self.steps = [Step(i, d[i * REC:(i + 1) * REC]) for i in range(1, nrec)]
        if nrec - 1 > MAX_STEPS:
            self.problems.append(f"{nrec - 1} step records; loader only reads {MAX_STEPS}")
        if self.step_count != nrec - 1:
            self.problems.append(f"header step_count {self.step_count} != records {nrec - 1}")
        if h[0x2C:] != b"\xCD" * (REC - 0x2C):
            self.problems.append("header bytes 0x2C..0x7F are not all 0xCD")
        for s in self.steps:
            if s.op not in OPCODES:
                self.problems.append(f"step {s.index}: unknown opcode 0x{s.op:02X}")
            if s.pad18 != 0xCD:
                self.problems.append(f"step {s.index}: byte 0x18 = 0x{s.pad18:02X} (expected 0xCD fill)")
            if s.raw[0x7E:0x80] != b"\xCD\xCD":
                self.problems.append(f"step {s.index}: bytes 0x7E..0x7F not 0xCD")
            if s.op == 0x0C:
                e = s.values["expr"]
                if len(e) >= 60:
                    self.problems.append(f"step {s.index}: JOB_MATH expression {len(e)} chars overflows the 60-byte buffer in 0x435ddf")
            for f in s.fields:
                if f.kind == "jmp":
                    v = s.values[f.name]
                    for j in (v if isinstance(v, list) else [v]):
                        if j > self.step_count:
                            self.problems.append(f"step {s.index}: {f.name} target {j} > step_count")
        if self.steps and self.steps[-1].op != 0x28:
            self.problems.append(f"last record opcode 0x{self.steps[-1].op:02X}, not 0x28 (END)")

    # ------------------------------------------------------------ accounting
    def unused_runs(self, step):
        """Runs of bytes the program never reads, as (start, end, kind)."""
        m = step.used_mask()
        runs, i = [], 0
        while i < REC:
            if m[i]:
                i += 1
                continue
            cls = _cls(step.raw[i])
            j = i
            while j < REC and not m[j] and _cls(step.raw[j]) == cls:
                j += 1
            runs.append((i, j, _kind(step.raw[i:j])))
            i = j
        return runs

    def header_runs(self):
        """Same for the header: chs string, title string and step_count are read."""
        h = self.data[:REC]
        m = bytearray(REC)
        for i in range(self.chs_len):
            m[i] = 1          # UNSURE: the exe never reads the chassis name; counted as data anyway
        for i in range(0x0C, 0x0C + self.title_len):
            m[i] = 1
        m[0x2A] = m[0x2B] = 1
        runs, i = [], 0
        while i < REC:
            if m[i]:
                i += 1
                continue
            cls = _cls(h[i])
            j = i
            while j < REC and not m[j] and _cls(h[j]) == cls:
                j += 1
            runs.append((i, j, _kind(h[i:j])))
            i = j
        return runs, sum(m)


# ---------------------------------------------------------------- dumping
def fmt_value(f, v, step_count):
    k = f.kind
    if k == "cstr":
        return repr(v)
    if k in ("reg", "regp", "reg0", "regs4"):
        return "[" + ", ".join(fmt_reg(x) for x in v) + "]"
    if k == "reg1":
        return fmt_reg(v)
    if k == "msg":
        return "[" + ", ".join(fmt_msg(x) for x in v) + "]"
    if k == "btn":
        return "[" + ", ".join(BUTTONS[b] if b < len(BUTTONS) else f"btn{b}" for b in v) + "]"
    if k == "jmp":
        vs = v if isinstance(v, list) else [v]
        return "[" + ", ".join("next" if j == 0 else f"#{j}" for j in vs) + "]"
    if k == "vix":
        return "[" + ", ".join(f"V{x}" for x in v) + "]"
    return str(v)


def step_lines(p, s, raw=False):
    out = []
    head = f"#{s.index:3d} {s.opname:<17}"
    if s.name:
        head += f" \"{s.name}\""
    out.append(head)
    if s.op != 0x0D:
        pro = []
        if s.signal != 0xFF:
            pro.append("signal=" + ("model-default" if s.signal == 0xC9 else str(s.signal)))
        if s.pattern != 0xFF:
            pro.append(f"pattern={s.pattern}")
        if s.rgb != 0xFF:
            pro.append(f"rgb={s.rgb}")
        if s.wait in WAIT_MS:
            pro.append(f"wait={WAIT_MS[s.wait]}ms")
        elif s.wait not in (0, 0xFF):
            pro.append(f"wait_code={s.wait}(no-op)")
        if pro:
            out.append("      " + " ".join(pro))
    btns = s.values.get("buttons")
    jmps = s.values.get("jumps")
    for f in s.fields:
        v = s.values[f.name]
        if f.name == "jumps" and btns is not None:
            continue
        if f.name == "buttons" and jmps is not None:
            pairs = []
            for i, b in enumerate(v):
                lab = BUTTONS[b] if b < len(BUTTONS) else f"btn{b}"
                j = jmps[i]
                if b == 2:
                    tgt = "exit"
                elif j == 0:
                    tgt = "next"
                else:
                    tgt = f"#{j}"
                pairs.append(f"F{i + 1}:{lab}->{tgt}")
            out.append("      buttons: " + ", ".join(pairs))
            continue
        if f.kind in ("reg", "regp", "msg", "btn", "vix") and not v:
            continue
        if f.kind == "reg1" and v == 0xFFFF:
            continue
        if s.op in (0x07, 0x08, 0x09):
            continue                         # printed as pairs below
        if s.op == 0x15 and f.name == "mode":
            out.append(f"      mode: {v} ({ {1: 'max', 2: 'min'}.get(v, 'invalid: exe shows error') })")
            continue
        out.append(f"      {f.name}: {fmt_value(f, v, p.step_count)}")
    if s.op == 0x18:
        out = [l for l in out if not l.startswith(("      base_regs", "      values", "      counts"))]
        b, v, c = s.values["base_regs"], s.values["values"], s.values["counts"]
        for i, r in enumerate(b):
            out.append(f"      write {v[i]} to {c[i]} regs from {fmt_reg(r)}")
    if s.op in (0x07, 0x08, 0x09):
        regs = s.values["regs"]
        other = s.fields[1]
        vals = s.values[other.name]
        if s.op == 0x09:
            pairs = [f"{fmt_reg(r)}={vals[i]}" for i, r in enumerate(regs)]
        elif s.op == 0x07:
            pairs = [f"{fmt_reg(r)}->V{vals[i]}" for i, r in enumerate(regs)]
        else:
            pairs = [f"V{vals[i]}->{fmt_reg(r)}" for i, r in enumerate(regs)]
        for i in range(0, len(pairs), 6):
            out.append("      " + ", ".join(pairs[i:i + 6]))
    if raw:
        for a, b, kind in p.unused_runs(s):
            if kind == "stale":
                out.append(f"      unused 0x{a:02X}-0x{b - 1:02X} stale: {s.raw[a:b].hex(' ')}")
    return out


def dump(p, raw=False):
    out = [f"=== {p.path}",
           f"chassis={p.chs!r} title={p.title!r} steps={p.step_count} size={len(p.data)}"]
    for pr in p.problems:
        out.append(f"!! {pr}")
    if raw and hasattr(p, "chs_len"):
        for a, b, kind in p.header_runs()[0]:
            if kind == "stale":
                out.append(f"   header unused 0x{a:02X}-0x{b - 1:02X} stale: {p.data[a:b].hex(' ')}")
    for s in p.steps:
        out.extend(step_lines(p, s, raw))
    return "\n".join(out)


def iter_files(args):
    for a in args:
        if os.path.isdir(a):
            for root, _, names in os.walk(a):
                for n in sorted(names):
                    if n.lower().endswith(".prc"):
                        yield os.path.join(root, n)
        else:
            yield a


def main(argv):
    check = "--check" in argv
    raw = "--raw" in argv
    args = [a for a in argv if not a.startswith("--")]
    nfiles = nbad = 0
    stale = fill = used = zero = 0
    for path in sorted(iter_files(args)):
        nfiles += 1
        p = PrcFile(path)
        if hasattr(p, "chs_len"):
            hr, hu = p.header_runs()
            used += hu
            for a, b, kind in hr:
                if kind == "fill":
                    fill += b - a
                elif kind == "zero":
                    zero += b - a
                else:
                    stale += b - a
        for s in p.steps:
            m = s.used_mask()
            used += sum(m)
            for a, b, kind in p.unused_runs(s):
                if kind == "fill":
                    fill += b - a
                elif kind == "zero":
                    zero += b - a
                else:
                    stale += b - a
        if p.problems:
            nbad += 1
        if check:
            for pr in p.problems:
                print(f"{path}: {pr}")
        else:
            print(dump(p, raw))
            print()
    if check:
        print(f"{nfiles} files, {nbad} with problems; bytes: read-by-exe={used} unread-0xCD-fill={fill} unread-zero={zero} unread-stale={stale} total={used + fill + zero + stale}")
    return 1 if nbad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
