"""Parse a WinDAS "Save Data to File" backup (.dat), as written by CSaveDataDlg::SaveFromMonitor 0x43c6db
and read back by CLoadDataDlg::LoadToMonitor 0x41b858. Read-only: never writes the input file.

Usage:
  python -I tools/backup_file.py FILE.dat [--data DIR] [--std NAME.std] [--values] [--json]

The file has no block table of its own: its layout comes from the model's .std file (the block list in
CStdData) that was loaded when it was saved. This tool takes the .std named in the header (field 3)
from DIR (default original/windas/data), and the .bus/.ec2 named in the .std for register names.

Format (all text is ASCII, no line breaks):
  0x00  16  model name    "%-15s" (cut to 15) + NUL
  0x10  16  .mdl file     "%-15s" + NUL
  0x20  16  .std file     "%-15s" + NUL     (the chassis' std, e.g. "CR1.std")
  then for each std block k = 0 .. count-1:
    name starts "SP"/"sp": special block, type = 3rd character (1..4), see SP_COUNTS below;
        if the block has n > 0 registers: 16-byte label "=%-14s" then the values, else nothing.
    otherwise:
        16-byte label "=%-14s" of the block name (Load checks only the '=')
        rows == 0: n values
        rows  > 0: for each row r: 16-byte header "=Mode = %-5d" (13 chars, NUL, 2 stale bytes left
                   from the label; Load checks only the first 4 chars "=Mod"), then n values
  value: 5 bytes "%5d" of the register value as a signed 16-bit number (only 5 bytes are written,
         so -32768..-10000 lose their last digit), or "=err=" for a failed read; then 2 bytes "  ".
  Registers flagged -1 in the std are written as 0, -99 as 1 (single-page blocks only).
  A failed read inside a row block writes nothing (the file is then shorter and misaligned).
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import chs_std    # noqa: E402  (our own parser of .std)
import ecs_cmds   # noqa: E402  (our own parser of .bus/.ec2)

HDR = 48
LABEL = 16
VAL = 7


def field15(s):
    f = ("%-15s" % s)[:15]
    return f.encode("latin-1") + b"\0"


def label_bytes(name):
    s = ("=%-14s" % name).encode("latin-1")
    return (s + b"\0")[:16].ljust(16, b"\0")


def sp_type(name):
    t = name[:3][-1:] if name[:3] else ""
    return int(t) if t.isdigit() else 0


def sp_layout(b, n):
    """Return a list of (row_label, [k...]) for a special block, in file order (SaveBlockType1..4)."""
    f0, f1 = b["flag"][0], b["flag"][1]
    t = sp_type(b["name"])
    out = []
    if t == 1:
        for i in range(0, f0 + 1):
            for j in range(0, f1 + 1):
                out.append(("sel %d/%d" % (i, j), list(range(2, n))))
    elif t == 2:
        out.append(("sel %d" % f0, list(range(1, n))))
    elif t == 3:
        for m in range(1, b["rows"] + 1):
            out.append(("row %d" % m, list(range(2, n))))
    elif t == 4:
        for m in range(0, b["rows"]):
            out.append(("row %d" % m, list(range(1, n))))
    return t, out


class RegNames:
    def __init__(self, path):
        self.ok = False
        self.names = {}
        if not path or not os.path.exists(path):
            return
        out, _notes, _off = ecs_cmds.parse(open(path, "rb").read())
        start = 0
        starts = []
        for r in out.get("R_B", []):
            starts.append(start)
            start += r[0]
        regs = out.get("REG", [])
        for blk, st in enumerate(starts):
            for idx in range(256):
                i = st + idx
                if i < len(regs):
                    self.names[(blk << 8) | idx] = regs[i][:16].split(b"\0")[0].decode("latin-1")
        self.ok = True

    def get(self, h):
        return self.names.get(h, "?")


def parse(data, std, names):
    """Walk the file like LoadToMonitor. Returns (result dict, problems list)."""
    res = {"header": {}, "blocks": [], "size": len(data)}
    probs = []
    if len(data) < HDR:
        probs.append("file shorter than the 48-byte header")
        return res, probs
    for i, key in enumerate(("model", "mdl", "std")):
        raw = data[i * 16:(i + 1) * 16]
        res["header"][key] = raw.split(b"\0")[0].decode("latin-1").rstrip()
        if raw[15:16] != b"\0":
            probs.append("header field %s has no NUL at byte 15" % key)
    pos = HDR

    def take(n, what):
        nonlocal pos
        chunk = data[pos:pos + n]
        if len(chunk) < n:
            raise EOFError("file ends inside %s at offset 0x%x" % (what, pos))
        pos += n
        return chunk

    def value(what, h, flag, single_page=False):
        raw = take(VAL, what)
        txt = raw[:5].decode("latin-1")
        sep = raw[5:7]
        ent = {"handle": h, "name": names.get(h), "text": txt, "flag": flag}
        if sep != b"  ":
            probs.append("%s: separator %r is not two spaces (offset 0x%x)" % (what, sep, pos - 2))
        if txt == "=err=":
            ent["value"] = None
            ent["err"] = True
        else:
            try:
                ent["value"] = int(txt.strip())
            except ValueError:
                ent["value"] = None
                probs.append("%s: value %r is not a number (offset 0x%x)" % (what, txt, pos - VAL))
            # A 16-bit value -32768..-10000 prints as 6 characters and is cut to 5 ("-1234"), so any
            # 5-character value -3276..-1000 may be a cut-off longer one.
            if ent["value"] is not None and -3276 <= ent["value"] <= -1000:
                ent["maybe_truncated"] = True
        # Save writes registers the std flags -1 as 0 (both block kinds) and -99 as 1 (single page only).
        if flag == -1 and txt != "    0":
            probs.append("%s: register flagged -1 should hold 0, holds %r" % (what, txt))
        if single_page and flag == -99 and txt != "    1":
            probs.append("%s: register flagged -99 should hold 1, holds %r" % (what, txt))
        return ent

    try:
        for k in range(std["count"]):
            b = std["blocks"][k]
            name, n, rows = b["name"], b["n"], b["rows"]
            blk = {"index": k, "name": name, "n": n, "rows": rows, "offset": pos, "rowsdata": []}
            res["blocks"].append(blk)
            hnd = [(b["block"] << 8) | b["idx"][i] for i in range(n)]
            if name[:2] in ("SP", "sp"):
                t, layout = sp_layout(b, n)
                blk["special"] = t
                if n <= 0 or t not in (1, 2, 3, 4):
                    continue   # nothing written
                lab = take(LABEL, "label of %s" % name)
                blk["label"] = lab.split(b"\0")[0].decode("latin-1")
                if lab[:1] != b"=":
                    probs.append("block %s: label %r does not start with '=' (Load stops)" % (name, lab))
                elif lab != label_bytes(name):
                    probs.append("block %s: label %r differs from the expected %r" % (name, lab, label_bytes(name)))
                for rl, ks in layout:
                    vals = [value("%s %s k=%d" % (name, rl, kk), hnd[kk], None) for kk in ks]
                    blk["rowsdata"].append({"row": rl, "values": vals})
                continue
            lab = take(LABEL, "label of %s" % name)
            blk["label"] = lab.split(b"\0")[0].decode("latin-1")
            if lab[:1] != b"=":
                probs.append("block %s: label %r does not start with '=' (Load stops: 'Label data different')"
                             % (name, lab))
            elif lab != label_bytes(name):
                probs.append("block %s: label %r differs from the expected %r (Load does not compare it)"
                             % (name, lab, label_bytes(name)))
            if rows == 0:
                vals = [value("%s k=%d" % (name, i), hnd[i], b["flag"][i], True) for i in range(n)]
                blk["rowsdata"].append({"row": None, "values": vals})
            else:
                for r in range(rows):
                    hdr = take(LABEL, "row header %d of %s" % (r, name))
                    want = ("=Mode = %-5d" % r).encode("latin-1")
                    if hdr[:4] != b"=Mod":
                        probs.append("block %s row %d: header %r does not start with '=Mod' (Load stops: "
                                     "'Mode data different')" % (name, r, hdr))
                    elif hdr[:len(want)] != want or hdr[len(want):len(want) + 1] != b"\0":
                        probs.append("block %s row %d: header %r differs from %r" % (name, r, hdr, want))
                    vals = [value("%s row %d k=%d" % (name, r, i), hnd[i], b["flag"][i]) for i in range(n)]
                    blk["rowsdata"].append({"row": r, "values": vals})
    except EOFError as e:
        probs.append(str(e))
    res["consumed"] = pos
    if pos != len(data):
        probs.append("%d bytes left over after the last block (file 0x%x, parsed 0x%x)"
                     % (len(data) - pos, len(data), pos))
    return res, probs


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("file")
    ap.add_argument("--data", default=os.path.join(HERE, "..", "original", "windas", "data"))
    ap.add_argument("--std", help="std file name to use instead of the one in the header")
    ap.add_argument("--values", action="store_true", help="print every value")
    ap.add_argument("--json", action="store_true", help="print the parse result as JSON")
    a = ap.parse_args(argv)

    data = open(a.file, "rb").read()   # read-only
    stdname = a.std or data[32:48].split(b"\0")[0].decode("latin-1").strip()
    stdpath = os.path.join(a.data, stdname)
    if not os.path.exists(stdpath):
        print("std file %s not found" % stdpath)
        return 2
    std, warn = chs_std.parse_std(open(stdpath, "rb").read())
    names = RegNames(os.path.join(a.data, std["bus"]))
    res, probs = parse(data, std, names)
    if a.json:
        print(json.dumps({"result": res, "problems": probs}, indent=1))
        return 0 if not probs else 1
    h = res["header"]
    print("file      : %s (%d bytes)" % (a.file, len(data)))
    print("model     : %r   mdl: %r   std: %r" % (h.get("model"), h.get("mdl"), h.get("std")))
    print("std used  : %s (%d blocks, bus %s%s)" % (stdpath, std["count"], std["bus"],
                                                   "" if names.ok else ", names unavailable"))
    nvals = nerr = ntrunc = 0
    for blk in res["blocks"]:
        cnt = sum(len(r["values"]) for r in blk["rowsdata"])
        errs = sum(1 for r in blk["rowsdata"] for v in r["values"] if v.get("err"))
        tr = sum(1 for r in blk["rowsdata"] for v in r["values"] if v.get("maybe_truncated"))
        nvals += cnt
        nerr += errs
        ntrunc += tr
        sp = " special type %d" % blk["special"] if "special" in blk else ""
        print("  [%2d] @0x%04x %-16s rows=%-3d n=%-3d values=%-5d%s%s%s" % (
            blk["index"], blk["offset"], blk["name"], blk["rows"], blk["n"], cnt, sp,
            ("  =err= x%d" % errs) if errs else "", ("  maybe-truncated x%d" % tr) if tr else ""))
        if a.values:
            for r in blk["rowsdata"]:
                pre = "" if r["row"] is None else "row %s: " % r["row"]
                print("       " + pre + " ".join("%04x=%s" % (v["handle"], v["text"].strip()) for v in r["values"]))
    print("values    : %d, =err= entries: %d, possibly truncated negatives: %d" % (nvals, nerr, ntrunc))
    print("parsed    : 0x%x of 0x%x bytes" % (res["consumed"], len(data)))
    if probs:
        print("PROBLEMS:")
        for p in probs:
            print("  - " + p)
        return 1
    print("OK: the file parses exactly as a CSaveDataDlg backup for this std")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
