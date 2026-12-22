"""Generate the expected-value files for tests/data from the Python parsers.

  python -I tests/data/gen_expected.py      (run from the repo root)

Writes (tab-separated, one record per line):
  tests/data/expected_mdl.txt      every data/*.mdl, via tools/mdl.py
  tests/data/expected_mdlsel.txt   every mdlsel.ins record, via tools/mdl.py
  tests/data/expected_chs_std.txt  every data/*.chs and *.std, via tools/chs_std.py
"""
import glob
import os
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import mdl      # noqa: E402  (tools/mdl.py)
import chs_std  # noqa: E402  (tools/chs_std.py)

WINDAS = os.path.join(ROOT, "original", "windas")
OUT = os.path.join(ROOT, "tests", "data")


def fbits(x):
    return "%08x" % struct.unpack("<I", struct.pack("<f", x))[0]


def gen_mdl():
    lines = ["# file\tsize\tchs\tnPre\tnAdj\tdefaultPre\tw16\tnMpuData\tnMpuMode\tnPrc\tnTup\tnAvPre\tumtNo"
             "\tpre0name\tpre0fh_bits\tpre0htotal\tpre0vactive\tprc0\tmpuDataSum\tmpuModeSum\tmode0head"]
    for f in sorted(glob.glob(os.path.join(WINDAS, "data", "*.mdl"))):
        m, warn = mdl.parse_mdl(open(f, "rb").read())
        assert not warn, (f, warn)
        p0 = m["pre"][0] if m["pre"] else None
        mds = sum(sum(page) for page in m["mpu_data"])
        mms = sum(sum(sum(r) for r in mm["grid"]) for mm in m["mpu_mode"])
        lines.append("\t".join(str(x) for x in [
            os.path.basename(f), m["_size"], m["chs"], m["n_pre"], m["n_adj"], m["default_pre"],
            m["w16"] & 0xFFFF, m["n_mpu_data"], m["n_mpu_mode"], m["n_prc2"], m["n_tup2"], m["n_avpre"],
            m["umt_no"], p0["name"] if p0 else "-", fbits(p0["fh_khz"]) if p0 else "-",
            p0["h_total"] if p0 else 0, p0["v_active"] if p0 else 0,
            m["prc"][0] if m["prc"][0] else "-", mds, mms,
            m["mpu_mode"][0]["head"] if m["mpu_mode"] else 0]))
    open(os.path.join(OUT, "expected_mdl.txt"), "w", newline="\n").write("\n".join(lines) + "\n")
    return len(lines) - 1


def gen_mdlsel():
    recs, left = mdl.parse_mdlsel_ins(os.path.join(WINDAS, "mdlsel.ins"))
    assert left == 0
    lines = ["# idx\tname\tmdl\tcats\tcya\tcus\tcomType\tmai\tdesc"]
    for i, r in enumerate(recs):
        lines.append("\t".join(str(x) for x in [i, r["name"], r["mdl"], r["f20"], r["cya"], r["cus"],
                                                 r["ecs"], r["mai"], r["f30"] or "-"]))
    open(os.path.join(OUT, "expected_mdlsel.txt"), "w", newline="\n").write("\n".join(lines) + "\n")
    return len(recs)


def gen_chs_std():
    lines = ["# chs: file\tstdFile\tname\tsgWait\ttimCount\tpresetRegs(5, hex)\tfailure0reg(hex)\tnItems",
             "# std: file\tbusFile\tcount\tblock0name\tblock0n\tblock0block"]
    for f in sorted(glob.glob(os.path.join(WINDAS, "data", "*.chs"))):
        c, warn = chs_std.parse_chs(open(f, "rb").read())
        assert not warn, (f, warn)
        lines.append("\t".join(str(x) for x in [
            "chs", os.path.basename(f), c["std"], c["name"], c["sg_wait"], c["tim_count"],
            ",".join("%04x" % (x & 0xFFFF) for x in c["preset_regs"]),
            "%04x" % (c["failure"][0][0] & 0xFFFF), sum(1 for x in c["items"] if x)]))
    for f in sorted(glob.glob(os.path.join(WINDAS, "data", "*.std"))):
        s, warn = chs_std.parse_std(open(f, "rb").read())
        assert not warn, (f, warn)
        b0 = s["blocks"][0]
        lines.append("\t".join(str(x) for x in [
            "std", os.path.basename(f), s["bus"], s["count"], b0["name"] or "-", b0["n"], b0["block"]]))
    open(os.path.join(OUT, "expected_chs_std.txt"), "w", newline="\n").write("\n".join(lines) + "\n")
    return len(lines) - 2


if __name__ == "__main__":
    print("mdl: %d, mdlsel: %d, chs/std: %d" % (gen_mdl(), gen_mdlsel(), gen_chs_std()))
