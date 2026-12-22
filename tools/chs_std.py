"""Parser and dumper for WinDAS chassis data: *.chs and *.std files.

Formats recovered from windas.exe.bak (see docs/rebuild_data.md for the field tables):
  .chs  CChsData   ctor 0x404950 (malloc 0x974), defaults 0x4049b0, Load 0x404e68 -> 0x404f1f
        (one CFile::Read of 0x974 bytes; the shipped files are only 0x85c bytes, so the last
        0x118 bytes keep the defaults), Save 0x404f4b -> 0x404ffd (writes 0x974 bytes).
  .std  CStdData   ctor 0x43f9f0 (malloc 0x404c), Load 0x43fc13 -> 0x43fcce (16-byte header
        "====STD=========" read and ignored, then one Read of 0x404c bytes), Save 0x43fabf -> 0x43fb7d.
Users of the fields: 0x43d9a0 (chs table pointers), 0x43d97b (std pointer), 0x40b074, 0x40f344,
0x418c0d, 0x434682, 0x43dab2, 0x43ded7, 0x4264ea, 0x43e540, 0x43e69b, 0x405026 ...

Usage (run with python -I):
  python -I tools/chs_std.py FILE.chs|FILE.std [...]   dump
  python -I tools/chs_std.py --check DATA_DIR          parse every .chs/.std, report problems only
"""
import glob
import os
import struct
import sys

CHS_FILE_SIZE = 0x85C      # size of every shipped .chs
CHS_BUF_SIZE = 0x974       # what the loader asks for
STD_HDR = 0x10
STD_BUF_SIZE = 0x404C


def cstr(b):
    return b.split(b"\0", 1)[0].decode("latin-1")


def h16(b, off, n):
    return list(struct.unpack_from("<%dh" % n, b, off))


def parse_chs(data):
    warn = []
    if len(data) != CHS_FILE_SIZE:
        warn.append("size %d, expected %d" % (len(data), CHS_FILE_SIZE))
    b = data[:CHS_BUF_SIZE]
    c = {}
    c["std"] = cstr(b[0x000:0x010])
    (c["w10"],) = struct.unpack_from("<h", b, 0x010)
    # +0x014: preset-timing table (g 0x460670), 0x118 bytes
    (c["tim_count"],) = struct.unpack_from("<h", b, 0x014)
    c["tim_handles"] = h16(b, 0x016, 30)
    c["tim_w3e"] = h16(b, 0x052, 30)
    c["tim_b7a"] = list(b[0x08E:0x0AC])
    c["tim_w98"] = h16(b, 0x0AC, 30)
    c["preset_regs"] = h16(b, 0x0E8, 5)      # chs+0xe8
    (c["w_f2"],) = struct.unpack_from("<h", b, 0x0F2)
    c["tim_we0"] = h16(b, 0x0F4, 10)
    c["tim_wf4"] = h16(b, 0x108, 10)
    c["tim_d108"] = list(struct.unpack_from("<4i", b, 0x11C))
    c["items"] = h16(b, 0x12C, 70)           # chs+300 well-known register table
    c["menu_flags"] = list(b[0x1B8:0x1EA])   # 5 x 10 bytes
    (c["d1ec"],) = struct.unpack_from("<i", b, 0x1EC)
    c["w1f0"] = h16(b, 0x1F0, 100)
    c["failure"] = []
    for i in range(5):
        o = 0x2B8 + i * 0x82
        (hnd,) = struct.unpack_from("<h", b, o)
        names = [cstr(b[o + 2 + k * 16:o + 2 + (k + 1) * 16]) for k in range(8)]
        c["failure"].append((hnd, names))
    (c["slider_count"],) = struct.unpack_from("<i", b, 0x544)
    c["slider_a"] = h16(b, 0x548, 50)
    c["slider_b"] = h16(b, 0x5AC, 50)
    for key, o in (("enter", 0x610), ("exit", 0x63C)):
        (d,) = struct.unpack_from("<i", b, o)
        c[key] = (d, h16(b, o + 4, 10), h16(b, o + 0x18, 10))
    c["name"] = cstr(b[0x668:0x678])
    (c["sg_wait"],) = struct.unpack_from("<h", b, 0x678)
    c["z67a"] = b[0x67A:0x81C]
    c["thunk_regs"] = h16(b, 0x81C, 30)
    c["maint_flags"] = list(b[0x858:0x85C])
    return c, warn


def parse_std(data):
    warn = []
    if len(data) != STD_HDR + STD_BUF_SIZE:
        warn.append("size %d, expected %d" % (len(data), STD_HDR + STD_BUF_SIZE))
    if data[:16] != b"====STD=========":
        warn.append("header %r (ignored by the loader)" % data[:16])
    b = data[STD_HDR:STD_HDR + STD_BUF_SIZE]
    s = {}
    s["seq_a"] = [struct.unpack_from("<2i", b, i * 8) for i in range(10)]
    s["seq_b"] = [struct.unpack_from("<2i", b, 0x50 + i * 8) for i in range(10)]
    (s["count"],) = struct.unpack_from("<i", b, 0xA0)
    s["blocks"] = []
    for i in range(30):
        o = 0xA4 + i * 0x21C
        r = {"name": cstr(b[o:o + 0x14]), "rows": b[o + 0x14], "n": b[o + 0x15]}
        (r["pre_reg"], r["post_reg"]) = struct.unpack_from("<2h", b, o + 0x16)
        r["block"] = b[o + 0x1A]
        r["idx"] = list(b[o + 0x1B:o + 0x11B])
        r["flag"] = list(struct.unpack_from("<257b", b, o + 0x11B))
        s["blocks"].append(r)
    if not 0 <= s["count"] <= 30:
        warn.append("record count %d outside 0..30" % s["count"])
    s["bus"] = cstr(b[0x3FEC:0x404C])
    return s, warn


def hx(v):
    return "%04x" % (v & 0xFFFF)


def dump_chs(path, c, warn, w):
    w("=== %s\n" % os.path.basename(path))
    w("std file      : %s     (+0x010 word = %d)\n" % (c["std"], c["w10"]))
    w("chassis name  : %s     (+0x678 SG settle wait = %d x 100 ms)\n" % (c["name"], c["sg_wait"]))
    w("timing table  : count=%d handles=%s\n" % (c["tim_count"],
      " ".join(hx(x) for x in c["tim_handles"][:max(c["tim_count"], 0)])))
    w("  +0x3e words : %s\n" % " ".join(hx(x) for x in c["tim_w3e"][:max(c["tim_count"], 0)]))
    w("  +0x98 words : %s\n" % " ".join(hx(x) for x in c["tim_w98"]))
    w("preset regs (chs+0xe8): %s   (+0xf2=%d)\n" % (" ".join(hx(x) for x in c["preset_regs"]), c["w_f2"]))
    w("  +0xe0 words : %s\n" % " ".join(hx(x) for x in c["tim_we0"]))
    w("item table (chs+0x12c, offset:handle): %s\n"
      % " ".join("%02x:%s" % (i * 2, hx(x)) for i, x in enumerate(c["items"]) if x))
    w("menu flags (chs+0x1b8, 5x10): %s\n" % " ".join("%d" % x for x in c["menu_flags"]))
    for i, (hnd, names) in enumerate(c["failure"]):
        if hnd:
            w("failure[%d] reg=%s bits: %s\n" % (i, hx(hnd), ", ".join(
                "%d=%s" % (k, n) for k, n in enumerate(names) if n)))
    if c["slider_count"]:
        w("slider pairs  : %d  %s\n" % (c["slider_count"], " ".join(
            "%s->%s" % (hx(a), hx(b)) for a, b in list(zip(c["slider_a"], c["slider_b"]))[:c["slider_count"]])))
    for key in ("enter", "exit"):
        d, codes, vals = c[key]
        w("%-5s service : d=%d %s\n" % (key, d, " ".join(
            "%s=%d" % (hx(a), b) for a, b in zip(codes, vals) if a)))
    w("thunk regs (chs+0x81c): %s\n" % " ".join(hx(x) for x in c["thunk_regs"]))
    w("maint flags (chs+0x858): %s\n" % " ".join("%d" % x for x in c["maint_flags"]))
    if any(c["z67a"]):
        w("NOTE: +0x67a..0x81c not all zero\n")
    for x in warn:
        w("WARNING: %s\n" % x)
    w("\n")


def dump_std(path, s, warn, w):
    w("=== %s\n" % os.path.basename(path))
    w("bus file      : %s\n" % s["bus"])
    for key in ("seq_a", "seq_b"):
        w("%s (handle=value): %s\n" % (key, " ".join(
            "%s=%d" % (hx(a), b) for a, b in s[key] if a)))
    w("MPU blocks    : %d\n" % s["count"])
    for i, r in enumerate(s["blocks"][:max(min(s["count"], 30), 0)]):
        regs = []
        for k in range(r["n"]):
            f = r["flag"][k]
            regs.append("%02x%02x%s" % (r["block"], r["idx"][k], "" if f == 0 else "(%d)" % f))
        w("  [%2d] %-20s rows=%d n=%d pre=%s post=%s regs: %s\n"
          % (i, r["name"], r["rows"], r["n"], hx(r["pre_reg"]), hx(r["post_reg"]), " ".join(regs)))
    for x in warn:
        w("WARNING: %s\n" % x)
    w("\n")


def main(argv):
    w = sys.stdout.write
    if len(argv) >= 2 and argv[0] == "--check":
        bad = 0
        files = sorted(glob.glob(os.path.join(argv[1], "*.chs")) + glob.glob(os.path.join(argv[1], "*.std")))
        for f in files:
            data = open(f, "rb").read()
            _, warn = (parse_chs if f.lower().endswith(".chs") else parse_std)(data)
            for x in warn:
                w("%s: %s\n" % (os.path.basename(f), x))
            bad += bool(warn)
        w("%d files, %d with problems\n" % (len(files), bad))
        return 0
    for f in argv:
        data = open(f, "rb").read()
        if f.lower().endswith(".chs"):
            c, warn = parse_chs(data)
            dump_chs(f, c, warn, w)
        else:
            s, warn = parse_std(data)
            dump_std(f, s, warn, w)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
