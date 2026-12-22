"""Parse WinDAS ECS command/register files (*.bus = ECS type 1, *.ec2 = ECS type 2).

Format recovered from windas.exe.bak (see docs/notes_cmdtable.md):
  0x40e740 CEcsPort::LoadCommands   -> section "====FOR=" , count, "====", count * 0x98 command entries
  0x40d098 CEcsDevice::LoadTables   -> then "GRP=" (0x20 each), "R_B=" (0x10 each), "REG=" (0x24 each)
Each section header is 16 bytes: 4 + 4 + uint32 count + 4. The loader reads the 3 filler dwords
and ignores them (no magic check); the saver (0x40e833 / 0x40d29c) writes "====", "<TAG>=", count, "====".

Usage:  python -I tools/ecs_cmds.py [--regs] [--type 1|2] FILE...
Prints commands (id, name, send template, reply template, mode dword) and, with --regs, the
GRP / R_B / REG tables. Ends each file with a check report (leftover bytes, unknown tokens, ...).
"""
import struct
import sys

CMD_SIZE, GRP_SIZE, RB_SIZE, REG_SIZE = 0x98, 0x20, 0x10, 0x24
SECTIONS = (("FOR", CMD_SIZE), ("GRP", GRP_SIZE), ("R_B", RB_SIZE), ("REG", REG_SIZE))


def cstr(b):
    """Return (text, garbage_after_nul)."""
    n = b.find(b"\0")
    if n < 0:
        return b.decode("latin-1"), False
    return b[:n].decode("latin-1"), any(b[n:])


def parse(data):
    off = 0
    out = {}
    notes = []
    for tag, size in SECTIONS:
        if off + 16 > len(data):
            notes.append(f"truncated before {tag} header at 0x{off:x}")
            return out, notes, off
        h = data[off:off + 16]
        cnt = struct.unpack_from("<I", h, 8)[0]
        if h[0:4] != b"====" or h[4:8] != tag.encode() + b"=" or h[12:16] != b"====":
            notes.append(f"{tag}: unexpected header bytes {h.hex(' ')} (loader ignores them)")
        off += 16
        recs = []
        for i in range(cnt):
            r = data[off:off + size]
            if len(r) != size:
                notes.append(f"{tag}: record {i} truncated")
                break
            recs.append(r)
            off += size
        out[tag] = recs
    return out, notes, off


TOK_END1, TOK_END2 = 0xFF, 0x8000


def detect_type(cmds):
    for r in cmds:
        w = struct.unpack_from("<38I", r)
        if TOK_END2 in w[5:0x25]:
            return 2
    return 1


def render(tmpl, etype, problems, where):
    """Render one 16-dword template. Returns (text, wire_len_without_trailer)."""
    end = TOK_END1 if etype == 1 else TOK_END2
    parts, nbytes = [], 0
    for i, t in enumerate(tmpl):
        if t == end:
            rest = tmpl[i + 1:]
            if any(rest):
                # Transact stops at the first end token, so these are dead (editor leftovers)
                problems.append(f"NOTE {where}: ignored dwords after end token: {[hex(x) for x in rest if x]}")
            parts.append("<END>")
            return " ".join(parts), nbytes, True
        if t < 0x100:
            parts.append(f"{t:02X}")
            nbytes += 1
        elif t == 0x1000:
            parts.append("A")
            nbytes += 1
        elif t == 0x4000:
            parts.append("B")
            nbytes += 1
        elif t & 0x2000:
            n = t & ~0x2000
            if etype == 1:
                # n wire bytes: pairs of nibbles, odd tail = one whole byte (0x40dab2 / 0x40e080)
                parts.append(f"D[{n}nib={(n + 1) // 2}B]")
            else:
                parts.append(f"D[{n}B]")
            nbytes += n
        else:
            parts.append(f"?{t:#x}")
            problems.append(f"{where}: unknown token {t:#x}")
    if where.startswith("cmd 0 "):
        # Transact returns 1 immediately for id 0, so entry 0 is never expanded
        problems.append(f"NOTE {where}: no end token (entry 0 is never sent)")
    else:
        problems.append(f"{where}: no end token in 16 dwords")
    return " ".join(parts), nbytes, False


def dump(path, show_regs, force_type=None):
    data = open(path, "rb").read()
    secs, notes, end = parse(data)
    problems = list(notes)
    print(f"=== {path}  ({len(data)} bytes)")
    cmds = secs.get("FOR", [])
    etype = force_type or detect_type(cmds)
    print(f"ECS type {etype} ({'nibble data, 0xFF end' if etype == 1 else 'raw data, len byte[1], 8-bit sum'})")
    if len(cmds) > 64:
        problems.append(f"{len(cmds)} commands > 64-entry table (would overflow calloc(0x40,0x98))")
    print(f"--- commands: {len(cmds)}")
    print("  id  name                 mode  send -> reply")
    for i, r in enumerate(cmds):
        w = struct.unpack_from("<38I", r)
        name, garb = cstr(r[:20])
        if garb:
            problems.append(f"cmd {i}: garbage after NUL in name")
        s, slen, sok = render(w[5:0x15], etype, problems, f"cmd {i} send")
        q, qlen, qok = render(w[0x15:0x25], etype, problems, f"cmd {i} reply")
        mode = w[0x25]
        if mode not in (0, 1, 2):
            problems.append(f"cmd {i}: unusual mode dword {mode:#x}")
        if etype == 2 and i != 0:
            # byte[1] of a type-2 packet is its total length incl. checksum (RecvPacket reads to len-1)
            for lbl, t, ln in (("send", w[5:0x15], slen), ("reply", w[0x15:0x25], qlen)):
                if len(t) > 1 and t[1] < 0x100 and t[1] != ln + 1:
                    problems.append(f"NOTE cmd {i} '{name}' {lbl}: length byte {t[1]:#x} != computed {ln + 1:#x}")
        trail = " +FF" if etype == 1 else " +SUM"
        print(f"  {i:2d}  {name:<20} {mode:4d}  {s.replace(' <END>', trail)}  ->  {q.replace(' <END>', trail)}")

    grps = secs.get("GRP", [])
    rbs = secs.get("R_B", [])
    regs = secs.get("REG", [])
    rb_total = sum(r[0] for r in rbs)
    if rbs and rb_total != len(regs):
        problems.append(f"NOTE sum of R_B counts {rb_total} != REG count {len(regs)}"
                        " (loader does not check; extra REG records have no handle)")
    for i, r in enumerate(grps):
        if cstr(r[:16])[1]:
            problems.append(f"GRP {i}: garbage after NUL in name")
        if r[0x17] or r[0x12:0x14] != b"\0\0":
            problems.append(f"GRP {i}: nonzero unexplained bytes {r[0x12:0x14].hex()} / {r[0x17]:02x}")
    rb_garbage = sum(1 for r in rbs if cstr(r[1:])[1])
    for i, r in enumerate(regs):
        if r[0x1b] or any(r[0x20:0x24]):
            problems.append(f"REG {i}: nonzero pad/cache bytes {r[0x1b:0x24].hex(' ')}")
        if cstr(r[:16])[1]:
            problems.append(f"REG {i}: garbage after NUL in name")
        # 0x40c1c0 etc. index CEcsPort table with these bytes; must be < command count
        for o in (0x10, 0x13, 0x16):
            if r[o] >= len(cmds):
                problems.append(f"NOTE REG {i} '{cstr(r[:16])[0]}': cmd byte at +{o:#x} = {r[o]} >= {len(cmds)}"
                                " (table slot is calloc zeros: Transact would run off the template)")
        if r[0x19] >= len(grps):
            problems.append(f"REG {i}: group {r[0x19]} out of range")

    if show_regs:
        print(f"--- GRP (register groups): {len(grps)}")
        print("  idx name                 +10(reg?) flags      tmo  argB  max    min")
        for i, r in enumerate(grps):
            name = cstr(r[:16])[0]
            g10 = struct.unpack_from("<I", r, 0x10)[0]
            mx, mn = struct.unpack_from("<ii", r, 0x18)
            fl = r[0x14]
            fls = "".join(c for b, c in ((0x80, "W"), (0x40, "R"), (0x04, "16"), (0x02, "x2")) if fl & b)
            print(f"  {i:3d} {name:<20} {g10:5d}   {fl:02X}={fls:<5} {r[0x15]:3d} {r[0x16]:4d}  {mx:<6d} {mn}")
        print(f"--- R_B (register blocks): {len(rbs)}  (garbage after name in {rb_garbage} records: uninitialised memory)")
        start = 0
        for i, r in enumerate(rbs):
            print(f"  blk {i:2d} (handle 0x{i:02X}xx) {cstr(r[1:])[0]:<14} count {r[0]:3d}  REG[{start}..{start + r[0] - 1}]")
            start += r[0]
        print(f"--- REG (registers): {len(regs)}")
        print("  handle  idx  name             W(cmd,A,off)  R(cmd,A,off)  R2(cmd,A,off) grp shift mask")
        bi, bstart = 0, 0
        for i, r in enumerate(regs):
            while bi < len(rbs) and i >= bstart + rbs[bi][0]:
                bstart += rbs[bi][0]
                bi += 1
            h = (bi << 8) | (i - bstart)
            name = cstr(r[:16])[0]
            mask = struct.unpack_from("<I", r, 0x1c)[0]
            def trip(o):
                return f"{r[o]:2d},{r[o+1]:02X},{r[o+2]:<3d}"
            print(f"  0x{h:04X} {i:4d}  {name:<16} {trip(0x10)}   {trip(0x13)}   {trip(0x16)}    {r[0x19]:3d} {r[0x1a]:3d}  0x{mask:X}")

    if end != len(data):
        problems.append(f"{len(data) - end} leftover bytes after REG section (offset 0x{end:x})")
    print(f"--- check: parsed {end} of {len(data)} bytes; R_B sum {rb_total} vs REG {len(regs)}")
    real = [p for p in problems if not p.startswith("NOTE ")]
    for p in problems:
        print("  " + p if p.startswith("NOTE ") else "  PROBLEM: " + p)
    if not real:
        print("  OK: every byte accounted for, no unknown tokens" + (" (see NOTEs: data quirks)" if problems else ""))
    print()
    return not real


def main(argv):
    show_regs = "--regs" in argv
    force = None
    args = [a for a in argv if a != "--regs"]
    if "--type" in args:
        k = args.index("--type")
        force = int(args[k + 1])
        del args[k:k + 2]
    ok = True
    for p in args:
        ok &= dump(p, show_regs, force)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
