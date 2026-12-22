"""Batch/replay driver for tools/fake_monitor.py (the Python fake has no batch mode; it is not modified).

Runs a session script (the format SimMonitor records, docs/rebuild_integ.md) through FakeMonitor and
writes its byte log and final memory JSON, so tests/integ can compare them with the C++ SimMonitor.

    python -I tests/integ/run_fake.py CMDFILE --script S.txt --log OUT.log [--memory-out M.json]
                                      [--memory-in M0.json] [--type 1|2]

Script lines (# starts a comment):
    rx HH HH ...                bytes WinDAS wrote (fed to FakeMonitor.feed)
    poke SPACE BLOCK ADDR HH..  FakeMonitor.poke (SPACE: "01.01" for "01 01", "-" for empty)
    cell KEY VALUE              cells[KEY] = VALUE & 0xFF (KEY with "." for spaces)
    clear_cells                 cells = {}
    default N                   default_byte = N
    nak CODE [COUNT]            nak_next
    nakcmd ID CODE              nak[ID] = CODE
    nakcmd_clear ID             del nak[ID]
    drop [COUNT]                drop_next
    unknown_nak CODE|none       unknown_nak
    badsum [COUNT]              (extension, see BenchMonitor) corrupt the next built replies
    values SPACE BLOCK ADDR HH.. (extension) scripted values a cell takes on successive reply reads
Numbers use Python int(x, 0); bytes are hex.
"""
import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "tools"))   # python -I drops the script folder
import fake_monitor as fmod  # noqa: E402  (imported, not modified)


class BenchMonitor(fmod.FakeMonitor):
    """FakeMonitor plus the two test-bench extensions SimMonitor also has (same semantics there)."""

    def __init__(self, *a, **kw):
        super().__init__(*a, **kw)
        self.bad_sum = 0
        self.scripted = {}   # key -> list of values

    def build_reply(self, c, a, b, data):
        out = super().build_reply(c, a, b, data)
        if self.bad_sum > 0:
            self.bad_sum -= 1
            out = out[:-1] + bytes([out[-1] ^ 0x01])
        return out

    def peek(self, space, addr, n, block=0):
        for i in range(n):
            key = f"{space}:{block}:{addr + i}"
            q = self.scripted.get(key)
            if q:
                self.cells[key] = q.pop(0) & 0xFF
        return super().peek(space, addr, n, block)


def space_from(tok):
    return "" if tok == "-" else tok.replace(".", " ")


def run_script(fm, text):
    for no, line in enumerate(text.splitlines(), 1):
        w = line.split()
        if not w or w[0].startswith("#"):
            continue
        op, args = w[0], w[1:]
        if op == "rx":
            fm.feed(bytes(int(x, 16) for x in args))
        elif op in ("poke", "values"):
            space, block, addr = space_from(args[0]), int(args[1], 0), int(args[2], 0)
            vals = [int(x, 16) for x in args[3:]]
            if op == "poke":
                fm.poke(space, addr, vals, block)
            else:
                fm.scripted.setdefault(f"{space}:{block}:{addr}", []).extend(vals)
        elif op == "cell":
            fm.cells[space_from(args[0])] = int(args[1], 0) & 0xFF
        elif op == "clear_cells":
            fm.cells = {}
        elif op == "default":
            fm.default_byte = int(args[0], 0)
        elif op == "nak":
            fm.nak_next(int(args[0], 0), int(args[1], 0) if len(args) > 1 else 1)
        elif op == "nakcmd":
            fm.nak[int(args[0], 0)] = int(args[1], 0)
        elif op == "nakcmd_clear":
            fm.nak.pop(int(args[0], 0), None)
        elif op == "drop":
            fm.drop_next(int(args[0], 0) if args else 1)
        elif op == "unknown_nak":
            fm.unknown_nak = None if args[0] == "none" else int(args[0], 0)
        elif op == "badsum":
            fm.bad_sum += int(args[0], 0) if args else 1
        else:
            raise SystemExit(f"script line {no}: unknown command: {line}")


def main(argv=None):
    ap = argparse.ArgumentParser(description="Run a SimMonitor session script through fake_monitor.py")
    ap.add_argument("cmdfile")
    ap.add_argument("--script", required=True)
    ap.add_argument("--log", required=True)
    ap.add_argument("--memory-in")
    ap.add_argument("--memory-out")
    ap.add_argument("--type", type=int, choices=(1, 2))
    args = ap.parse_args(argv)
    fm = BenchMonitor(args.cmdfile, memory_path=None, log_path=args.log, etype=args.type)
    if args.memory_in:
        fm.load_memory(args.memory_in)
    with open(args.script) as f:
        run_script(fm, f.read())
    fm.close()
    if args.memory_out:
        fm.save_memory(args.memory_out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
