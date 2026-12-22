"""Shared loader for the Track B matching-prep tools (prototypes.py, data_map.py).

Reads only: original/windas/windas.exe.bak (never modified), decomp/functions.csv, ghidra/names.tsv.
Disassembles every .text function with capstone by recursive descent, bounded by the next function start.
"""
import bisect
import csv
import os
import struct

import capstone
from capstone import x86
import pefile

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.join(R, "original", "windas", "windas.exe.bak")

# CRT/MFC static-library code starts here (onexit/atexit, eh vector iterators, WinMainCRTStartup, ...);
# everything below, except import thunks and EH funclets, is application code.
LIB_START = 0x449C74


class Func:
    __slots__ = ("addr", "name", "full", "size", "thunk", "insns", "kind", "end", "conf")

    def __init__(self, addr, name, size, thunk):
        self.addr, self.name, self.size, self.thunk = addr, name, size, thunk
        self.full = name
        self.insns = []
        self.kind = "app"
        self.end = addr
        self.conf = ""


class Image:
    def __init__(self):
        self.pe = pefile.PE(EXE, fast_load=False)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.img = self.pe.get_memory_mapped_image()
        self.secs = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b"\0").decode()
            va = self.base + s.VirtualAddress
            self.secs[n] = (va, va + s.Misc_VirtualSize, va + min(s.SizeOfRawData, s.Misc_VirtualSize))
        self.cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.cs.detail = True
        self._load_imports()

    # ---- bytes
    def sec_of(self, a):
        for n, (lo, hi, _) in self.secs.items():
            if lo <= a < hi:
                return n
        return None

    def raw_end(self, sec):
        return self.secs[sec][2]

    def b(self, a, n):
        off = a - self.base
        d = self.img[off:off + n]
        return d + b"\0" * (n - len(d))

    def u32(self, a):
        return struct.unpack("<I", self.b(a, 4))[0]

    def u16(self, a):
        return struct.unpack("<H", self.b(a, 2))[0]

    def in_text(self, a):
        lo, hi, _ = self.secs[".text"]
        return lo <= a < hi

    def in_data(self, a):
        return self.sec_of(a) in (".rdata", ".data")

    # ---- imports
    def _load_imports(self):
        import xml.etree.ElementTree as ET
        ordnames = {}
        exp = os.path.join(os.path.expanduser("~") + r"\tools\ghidra_12.2_PUBLIC", "Ghidra", "Features", "Base", "data",
                           "symbols", "win32", "mfc42.exports")
        if os.path.exists(exp):
            for e in ET.parse(exp).getroot().iter("EXPORT"):
                ordnames[int(e.get("ORDINAL"))] = e.get("NAME")
        self.iat = {}       # IAT slot address -> (dll, name)
        self.import_desc = []
        for d in self.pe.DIRECTORY_ENTRY_IMPORT:
            dll = d.dll.decode()
            self.import_desc.append(d)
            for imp in d.imports:
                if imp.name:
                    nm = imp.name.decode()
                elif dll.upper() == "MFC42.DLL" and imp.ordinal in ordnames:
                    nm = ordnames[imp.ordinal]
                else:
                    nm = "ord_%d" % imp.ordinal
                self.iat[imp.address] = (dll, nm, imp)

    # ---- functions
    def load_functions(self):
        names = {}
        p = os.path.join(R, "ghidra", "names.tsv")
        for line in open(p, encoding="utf-8"):
            parts = line.rstrip("\n").split("\t")
            if len(parts) >= 2 and parts[0]:
                names[int(parts[0], 16)] = (parts[1], parts[2] if len(parts) > 2 else "")
        self.names = names
        funcs = []
        for row in csv.DictReader(open(os.path.join(R, "decomp", "functions.csv"))):
            if row["block"] != ".text" or row["external"] == "true":
                continue
            f = Func(int(row["address"], 16), row["name"], int(row["size"]), row["thunk"] == "true")
            if f.addr in names:
                f.full, f.conf = names[f.addr]
            if f.thunk:
                f.kind = "thunk"
            elif "Unwind@" in f.name or "Catch@" in f.name:
                f.kind = "funclet"
            elif f.addr >= LIB_START:
                f.kind = "lib"
            funcs.append(f)
        funcs.sort(key=lambda f: f.addr)
        self.funcs = funcs
        self.fmap = {f.addr: f for f in funcs}
        self.starts = [f.addr for f in funcs]
        text_end = self.secs[".text"][1]
        for i, f in enumerate(funcs):
            limit = funcs[i + 1].addr if i + 1 < len(funcs) else text_end
            f.end = limit
            f.insns = self._disasm(f.addr, limit)
        return funcs

    def func_containing(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        if i < 0:
            return None
        f = self.funcs[i]
        return f if a < f.end else None

    def _disasm(self, start, limit):
        seen = {}
        work = [start]
        while work:
            a = work.pop()
            while start <= a < limit and a not in seen:
                code = self.b(a, 16)
                ins = next(self.cs.disasm(code, a, 1), None)
                if ins is None:
                    break
                seen[a] = ins
                m = ins.mnemonic
                if m in ("ret", "retf", "int3", "hlt"):
                    break
                if m == "jmp" or m.startswith("j") or m in ("loop", "loope", "loopne", "jecxz"):
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM:
                        tgt = op.imm & 0xFFFFFFFF
                        if m == "jmp":
                            a = tgt
                            continue
                        work.append(tgt)
                    elif m == "jmp":
                        # switch: jmp [reg*4 + table] ; table entries are code addresses
                        if op.type == x86.X86_OP_MEM and op.mem.index != 0 and op.mem.scale == 4:
                            t = op.mem.disp & 0xFFFFFFFF
                            k = 0
                            while k < 512:
                                v = self.u32(t + 4 * k)
                                if not (start <= v < limit):
                                    break
                                work.append(v)
                                k += 1
                        break
                if m == "call" and ins.operands[0].type == x86.X86_OP_MEM:
                    tgt = ins.operands[0].mem.disp & 0xFFFFFFFF
                    if tgt in self.iat and self.iat[tgt][1] in ("_CxxThrowException", "exit", "_exit", "abort"):
                        break
                a += ins.size
        return [seen[k] for k in sorted(seen)]


def regname(cs, r):
    return cs.reg_name(r) if r else ""
