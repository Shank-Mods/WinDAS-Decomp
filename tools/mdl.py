"""Parser and dumper for WinDAS model data: *.mdl files and the mdlsel.* selector DB.

Formats recovered from windas.exe.bak (see docs/notes_models.md):
  .mdl reader  FUN_0041f5ae (CFile vtable+0x3c = Read), writer FUN_0041fbb8 (+0x40 = Write),
  defaults     FUN_0041ead0, timing use FUN_00420190.
  mdlsel.ins/.sel  FUN_0042475b (count = len>>7), FUN_00424a68 (read), FUN_00424da8 (write)
  mdlsel.cya/.cus/.cmm/.mai  FUN_0040453d / 0040a22d / 0040573d / 0042255d

Usage (run with python -I):
  python -I tools/mdl.py FILE.mdl [...]        dump .mdl files
  python -I tools/mdl.py --check DIR           parse every DIR/*.mdl, report problems only
  python -I tools/mdl.py --mdlsel WINDAS_DIR   dump the model selector DB (mdlsel.*)
"""
import glob
import os
import struct
import sys

# ---------------------------------------------------------------------------
# helpers

def cstr(b):
    """Bytes up to the first NUL, decoded as latin-1."""
    return b.split(b"\0", 1)[0].decode("latin-1")


def nibswap(b, n):
    """FUN_004051cc: swap the nibbles of the first n bytes, NUL-terminate at n,
    then (strcpy) the string ends at the first NUL."""
    out = bytes(((x << 4) | (x >> 4)) & 0xFF for x in b[:n])
    return cstr(out)


# ---------------------------------------------------------------------------
# .mdl

TIMING_SIZE = 0x50
MPU_DATA_SIZE = 0x200
MPU_MODE_SIZE = 0x710
SECTION_TAGS = ["PRE_PARA", "ADJ_PARA", "MPU_DATA", "MPU_MODE", "PRC_DATA",
                "TUP_DATA", "SPECIAL", "AVPRE_PARA", "UMT_NO"]
# In-memory capacity of each array (from FUN_0041ead0 / struct offsets).  The
# loader does NOT check counts against these; a bigger count overflows the struct.
CAP = {"pre": 30, "adj": 20, "mpu_data": 20, "mpu_mode": 10, "prc": 30, "tup": 5, "avpre": 10}

SYNC_TYPE = {0: "sep(0x100e)", 2: "type2(0x1010)", 3: "type3(0x100c)"}  # UNSURE names


def parse_timing(b):
    """0x50-byte timing record (PRE_PARA / ADJ_PARA / AVPRE_PARA)."""
    t = {}
    t["name"] = cstr(b[0:0x10])
    t["dotclk_mhz"], t["fh_khz"], t["fv_hz"] = struct.unpack_from("<3f", b, 0x10)
    t["pad1c"] = b[0x1C:0x20]
    (t["h_total"], t["h_blank"], t["h_fp"], t["h_sync"], t["h_bp"], t["h_active"],
     t["v_total"], t["v_blank"], t["v_fp"], t["v_sync"], t["v_bp"], t["v_active"]) = \
        struct.unpack_from("<12h", b, 0x20)
    t["sync_type"], t["flag39"], t["flag3a"], t["flag3b"] = b[0x38], b[0x39], b[0x3A], b[0x3B]
    t["size_str"] = cstr(b[0x3C:0x44])
    t["tail_raw"] = b[0x3C:0x50]
    (t["w44"],) = struct.unpack_from("<h", b, 0x44)
    t["tail46"] = b[0x46:0x50]
    return t


class MdlError(Exception):
    pass


def parse_mdl(data):
    """Parse a .mdl file exactly the way FUN_0041f5ae reads it.
    Returns (model_dict, warnings).  Raises MdlError when the file is short."""
    warn = []
    pos = 0

    def take(n):
        nonlocal pos
        if pos + n > len(data):
            raise MdlError("truncated at 0x%x (need %d bytes, have %d)" % (pos, n, len(data) - pos))
        b = data[pos:pos + n]
        pos += n
        return b

    m = {}
    hdr = [take(4) for _ in range(4)]
    # Only the 2nd dword is checked by the program ("MDL="); a mismatch shows "*.mdl data is wrong."
    if hdr[1] != b"MDL=":
        raise MdlError("magic dword is %r, not b'MDL=' (program rejects this file)" % hdr[1])
    if b"".join(hdr) != b"====MDL=========":
        warn.append("header filler differs: %r" % b"".join(hdr))
    m["chs"] = cstr(take(0x10))
    m["n_pre"], m["n_adj"], m["default_pre"], m["w16"] = struct.unpack("<4h", take(8))
    m["n_mpu_data"], m["n_mpu_mode"], m["n_prc"], m["n_tup"] = struct.unpack("<4i", take(16))
    take(4); take(4)                       # "====" "====" filler, ignored

    def tag(expect):
        t = take(0x10)
        if expect.encode() not in t:
            warn.append("section tag at 0x%x is %r, expected %s" % (pos - 0x10, t, expect))
        return t

    def check_count(key, n):
        if n < 0 or n > CAP[key]:
            warn.append("%s count %d outside program capacity %d" % (key, n, CAP[key]))

    tag("PRE_PARA")
    check_count("pre", m["n_pre"])
    m["pre"] = [parse_timing(take(TIMING_SIZE)) for _ in range(max(m["n_pre"], 0))]
    tag("ADJ_PARA")
    check_count("adj", m["n_adj"])
    m["adj"] = [parse_timing(take(TIMING_SIZE)) for _ in range(max(m["n_adj"], 0))]
    tag("MPU_DATA")
    check_count("mpu_data", m["n_mpu_data"])
    m["mpu_data"] = [list(struct.unpack("<256h", take(MPU_DATA_SIZE)))
                     for _ in range(max(m["n_mpu_data"], 0))]
    tag("MPU_MODE")
    check_count("mpu_mode", m["n_mpu_mode"])
    m["mpu_mode"] = []
    for _ in range(max(m["n_mpu_mode"], 0)):
        b = take(MPU_MODE_SIZE)
        head = struct.unpack_from("<i", b, 0)[0]
        grid = [list(struct.unpack_from("<30h", b, 4 + r * 0x3C)) for r in range(30)]
        m["mpu_mode"].append({"head": head, "grid": grid, "tail": b[0x70C:0x710]})
    tag("PRC_DATA")
    (m["n_prc2"],) = struct.unpack("<i", take(4))
    b = take(0x1E0)
    m["prc"] = [cstr(b[i * 16:(i + 1) * 16]) for i in range(30)]
    tag("TUP_DATA")
    (m["n_tup2"],) = struct.unpack("<i", take(4))
    b = take(0x50)
    m["tup"] = [cstr(b[i * 16:(i + 1) * 16]) for i in range(5)]
    m["tup_extra"] = take(0x74)
    tag("SPECIAL")
    m["sp_a"] = [struct.unpack("<6h", take(0xC)) for _ in range(15)]
    m["sp_b"] = [struct.unpack("<10h", take(0x14)) for _ in range(5)]
    m["sp_c"] = [struct.unpack("<10h", take(0x14)) for _ in range(5)]
    m["sp_d"] = [[struct.unpack("<10h", take(0x14)) for _ in range(15)] for _ in range(5)]
    tag("AVPRE_PARA")
    (m["n_avpre"],) = struct.unpack("<h", take(2))
    check_count("avpre", m["n_avpre"])
    m["avpre"] = [parse_timing(take(TIMING_SIZE)) for _ in range(max(m["n_avpre"], 0))]
    tag("UMT_NO")
    (m["umt_no"],) = struct.unpack("<h", take(2))

    if m["n_prc2"] != m["n_prc"]:
        warn.append("PRC count in header %d != in section %d (section value wins in memory)"
                    % (m["n_prc"], m["n_prc2"]))
    if m["n_tup2"] != m["n_tup"]:
        warn.append("TUP count in header %d != in section %d" % (m["n_tup"], m["n_tup2"]))
    if pos != len(data):
        warn.append("%d leftover bytes after UMT_NO (offset 0x%x)" % (len(data) - pos, pos))
    m["_size"] = len(data)
    return m, warn


def fmt_timing(i, t):
    s = ("  [%2d] %-16s clk=%8.3fMHz fH=%7.3fkHz fV=%6.2fHz  "
         "H tot/blk/fp/sync/bp/act=%d/%d/%d/%d/%d/%d  V=%d/%d/%d/%d/%d/%d  "
         "sync=%d f39=%d f3a=%d f3b=%d size=%r w44=%d"
         % (i, t["name"], t["dotclk_mhz"], t["fh_khz"], t["fv_hz"],
            t["h_total"], t["h_blank"], t["h_fp"], t["h_sync"], t["h_bp"], t["h_active"],
            t["v_total"], t["v_blank"], t["v_fp"], t["v_sync"], t["v_bp"], t["v_active"],
            t["sync_type"], t["flag39"], t["flag3a"], t["flag3b"], t["size_str"], t["w44"]))
    if any(x not in (0, 0xCC, 0xCD) for x in t["tail46"]):
        s += " tail46=" + t["tail46"].hex()
    return s


def nz_cells(rows):
    out = []
    for r, row in enumerate(rows):
        for c, v in enumerate(row):
            if v:
                out.append((r, c, v))
    return out


def dump_mdl(path, m, warn, out):
    w = out.write
    w("=== %s  (%d bytes)\n" % (os.path.basename(path), m["_size"]))
    w("chassis file : %s\n" % m["chs"])
    w("counts       : pre=%d adj=%d mpu_data=%d mpu_mode=%d prc=%d tup=%d avpre=%d\n"
      % (m["n_pre"], m["n_adj"], m["n_mpu_data"], m["n_mpu_mode"], m["n_prc"], m["n_tup"],
         m["n_avpre"]))
    w("default_pre  : %d (1-based PRE_PARA index used for timing id 201)   w16=0x%04x\n"
      % (m["default_pre"], m["w16"] & 0xFFFF))
    w("UMT_NO       : %d (1-based MPU_MODE index)\n" % m["umt_no"])
    w("PRE_PARA (preset timings, timing ids 1..99):\n")
    for i, t in enumerate(m["pre"]):
        w(fmt_timing(i + 1, t) + "\n")
    w("ADJ_PARA (adjustment timings, timing ids 101..199):\n")
    for i, t in enumerate(m["adj"]):
        w(fmt_timing(i + 101, t) + "\n")
    w("AVPRE_PARA:\n")
    for i, t in enumerate(m["avpre"]):
        w(fmt_timing(i + 1, t) + "\n")
    w("PRC_DATA (procedure files, WinDAS/<chassis>/<name>.prc): %s\n"
      % ", ".join(m["prc"][:max(m["n_prc2"], 0)]))
    w("TUP_DATA (tune-up procedures): %s\n" % ", ".join(m["tup"][:max(m["n_tup2"], 0)]))
    if any(m["tup_extra"]):
        w("TUP extra 0x74: %s\n" % m["tup_extra"].hex())
    for i, page in enumerate(m["mpu_data"]):
        w("MPU_DATA[%d] (256 x int16, register defaults by address):\n" % i)
        last = max([j for j, v in enumerate(page) if v] or [-1])
        for j in range(0, last + 1, 16):
            w("    %02x: %s\n" % (j, " ".join("%4x" % (v & 0xFFFF) for v in page[j:j + 16])))
    for i, mm in enumerate(m["mpu_mode"]):
        w("MPU_MODE[%d] head=%d tail=%s, non-zero cells (row,col)=val:\n"
          % (i, mm["head"], mm["tail"].hex()))
        cells = nz_cells(mm["grid"])
        for r in range(30):
            rc = [(c, v) for (rr, c, v) in cells if rr == r]
            if rc:
                w("    row %2d: %s\n" % (r, " ".join("%d=%d" % cv for cv in rc)))
    sp = [("A 15x6", nz_cells(m["sp_a"])), ("B 5x10", nz_cells(m["sp_b"])),
          ("C 5x10", nz_cells(m["sp_c"])),
          ("D 5x15x10", [(i, r, c, v) for i, blk in enumerate(m["sp_d"])
                         for (r, c, v) in nz_cells(blk)])]
    for name, cells in sp:
        if cells:
            w("SPECIAL %s non-zero: %s\n" % (name, cells))
    for x in warn:
        w("WARNING: %s\n" % x)
    w("\n")


# ---------------------------------------------------------------------------
# mdlsel.*

def parse_lookup(path, recsize, strlen):
    """mdlsel.cya/.cmm/.mai (0xC) and .cus (0x16): int16 id + nibble-swapped string."""
    data = open(path, "rb").read()
    recs = {}
    for i in range(0, len(data) - recsize + 1, recsize):
        rid = struct.unpack_from("<h", data, i)[0]
        recs[rid] = nibswap(data[i + 2:i + recsize], strlen)
    left = len(data) % recsize
    return recs, left


def parse_mdlsel_ins(path):
    data = open(path, "rb").read()
    out = []
    for i in range(len(data) // 0x80):
        r = data[i * 0x80:(i + 1) * 0x80]
        out.append({
            "name": nibswap(r[0x00:], 0x13),
            "cya": struct.unpack_from("<h", r, 0x14)[0],
            "mdl": nibswap(r[0x16:], 9),
            "f20": nibswap(r[0x20:], 9),
            "cus": struct.unpack_from("<h", r, 0x2A)[0],
            "ecs": struct.unpack_from("<h", r, 0x2C)[0],
            "mai": struct.unpack_from("<h", r, 0x2E)[0],
            "f30": nibswap(r[0x30:], 0x27),
        })
    return out, len(data) % 0x80


def dump_mdlsel(d, out):
    w = out.write
    cya, l1 = parse_lookup(os.path.join(d, "mdlsel.cya"), 0xC, 9)
    cus, l2 = parse_lookup(os.path.join(d, "mdlsel.cus"), 0x16, 0x13)
    cmm, l3 = parse_lookup(os.path.join(d, "mdlsel.cmm"), 0xC, 9)
    mai, l4 = parse_lookup(os.path.join(d, "mdlsel.mai"), 0xC, 9)
    for nm, tab, left in (("cya (record+0x14)", cya, l1), ("cus (record+0x2a)", cus, l2),
                          ("cmm (record+0x2c, ECS type)", cmm, l3), ("mai (record+0x2e)", mai, l4)):
        w("mdlsel.%s: %s%s\n" % (nm, ", ".join("%d=%s" % kv for kv in sorted(tab.items())),
                                  ("  LEFTOVER %d" % left) if left else ""))
    recs, left = parse_mdlsel_ins(os.path.join(d, "mdlsel.ins"))
    w("\nmdlsel.ins: %d records%s\n" % (len(recs), ("  LEFTOVER %d" % left) if left else ""))
    w("%-4s %-20s %-9s %-9s %-10s %-20s %-6s %-6s %s\n"
      % ("idx", "name", "mdl", "f20", "cya", "cus", "ecs", "mai", "f30"))
    for i, r in enumerate(recs):
        w("%-4d %-20s %-9s %-9s %-10s %-20s %-6s %-6s %s\n"
          % (i, r["name"], r["mdl"], r["f20"], "%d:%s" % (r["cya"], cya.get(r["cya"], "?")),
             "%d:%s" % (r["cus"], cus.get(r["cus"], "?")),
             "%d:%s" % (r["ecs"], cmm.get(r["ecs"], "?")),
             "%d:%s" % (r["mai"], mai.get(r["mai"], "?")), r["f30"]))


# ---------------------------------------------------------------------------

def main(argv):
    out = sys.stdout
    if len(argv) >= 2 and argv[0] == "--mdlsel":
        dump_mdlsel(argv[1], out)
        return 0
    if len(argv) >= 2 and argv[0] == "--check":
        bad = 0
        files = sorted(glob.glob(os.path.join(argv[1], "*.mdl")))
        for f in files:
            try:
                m, warn = parse_mdl(open(f, "rb").read())
            except MdlError as e:
                out.write("%s: ERROR %s\n" % (os.path.basename(f), e))
                bad += 1
                continue
            if warn:
                bad += 1
                for x in warn:
                    out.write("%s: %s\n" % (os.path.basename(f), x))
        out.write("%d files, %d with problems\n" % (len(files), bad))
        return 0
    for f in argv:
        try:
            m, warn = parse_mdl(open(f, "rb").read())
        except MdlError as e:
            out.write("=== %s: ERROR %s\n\n" % (os.path.basename(f), e))
            continue
        dump_mdl(f, m, warn, out)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
