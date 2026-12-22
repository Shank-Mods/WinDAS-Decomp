"""Track B: map every byte of .rdata and .data (incl. its .bss tail) of windas.exe.bak.

Usage: python -I matching/tools/data_map.py [ghidra_aux_dir]
  ghidra_aux_dir: output of run_export_frames.ps1 (<Work>\\ghaux) with ghidra_data.tsv / ghidra_refs.tsv.
  Optional: without it, Ghidra-typed items (EH tables, TypeDescriptors) fall back to our own parsers only.
Writes matching/data_map.csv and matching/data_map.md.

Layers, highest priority first (an item is placed only on bytes no earlier layer took):
  1 import directory, IAT, INT, hint/name entries, DLL names       (PE import directory)
  2 C++ EH tables: FuncInfo, unwind maps, try maps, handler arrays   (from each function's EH prologue)
    SEH scope tables, RTTI TypeDescriptors used by catch blocks
  3 CRT initializer tables (__xi_a.. / __xc_a..)                      (the _initterm calls in entry)
  4 MFC: AFX_MSGMAP + AFX_MSGMAP_ENTRY arrays, CRuntimeClass          (structure-checked)
  5 vtables                                                           (imm32 stored through [reg] in ctors/dtors)
  6 float/double constants                                            (x87 memory operands)
  7 strings (referenced)                                              (imm32 / mem operand refs)
  8 globals and arrays (referenced)                                   (mem operand refs, sized by access)
  9 Ghidra-typed leftovers, pointer tables, unreferenced strings, padding, unexplained
"""
import collections
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tb_common  # noqa: E402
from capstone import x86  # noqa: E402

R = tb_common.R
OUT_CSV = os.path.join(R, "matching", "data_map.csv")
OUT_MD = os.path.join(R, "matching", "data_map.md")

FP_MNEM = {"fld", "fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr", "fcom", "fcomp", "fst", "fstp"}
FI_MNEM = {"fild", "fiadd", "fisub", "fimul", "fidiv", "ficom", "ficomp", "fist", "fistp"}


# ----------------------------------------------------------------------------- helpers
def is_sjis_lead(c):
    return 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC


def is_sjis_trail(c):
    return 0x40 <= c <= 0x7E or 0x80 <= c <= 0xFC


def scan_cstr(im, a, limit):
    """Return (length_without_nul, ok, has_sjis) for a NUL-terminated string at a, or None."""
    n = 0
    sj = False
    data = im.b(a, max(0, limit - a))
    i = 0
    while i < len(data):
        c = data[i]
        if c == 0:
            return i, True, sj
        if c in (9, 10, 13) or 0x20 <= c <= 0x7E or 0xA1 <= c <= 0xDF:
            i += 1
            continue
        if is_sjis_lead(c) and i + 1 < len(data) and is_sjis_trail(data[i + 1]):
            sj = True
            i += 2
            continue
        return i, False, sj
    return None


def decode(bs):
    s = bs.decode("cp932", errors="backslashreplace")
    return s.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t").replace('"', '\\"')


def ext80_hex(v):
    """VC6 names x87 constants __real@<n>@<80-bit extended hex>."""
    import math
    if v == 0:
        return "0" * 20 if math.copysign(1, v) > 0 else "8" + "0" * 19
    if math.isinf(v) or math.isnan(v):
        return None
    sign = 1 if v < 0 else 0
    m, e = math.frexp(abs(v))          # v = m * 2**e, 0.5 <= m < 1
    exp = e - 1 + 16383
    mant = int(m * 2 ** 64)            # explicit integer bit at bit 63
    if mant >= 2 ** 64:
        mant >>= 1
        exp += 1
    return "%04x%016x" % ((sign << 15) | exp, mant)


def sanitize(s, n=28):
    t = re.sub(r"[^A-Za-z0-9]+", "_", s).strip("_")
    return t[:n]


class Item:
    __slots__ = ("addr", "size", "kind", "type", "name", "value", "conf", "note", "layer")

    def __init__(self, addr, size, kind, typ="", name="", value="", conf="sure", note="", layer=0):
        self.addr, self.size, self.kind, self.type = addr, size, kind, typ
        self.name, self.value, self.conf, self.note, self.layer = name, value, conf, note, layer


class DataMap:
    def __init__(self, aux=None):
        self.im = im = tb_common.Image()
        self.funcs = im.load_functions()
        self.lo = im.secs[".rdata"][0]
        self.hi = im.secs[".data"][1]
        self.owner = {}            # byte address -> Item
        self.items = []
        self.aux = aux
        self.code_refs = collections.defaultdict(list)   # target -> [(func, insn_addr, kind, size, mnem)]
        self.data_ptrs = collections.defaultdict(list)   # target -> [from data addr]
        self.names = {}
        self.ghidra_items = []
        self.vtable_class = {}
        self.msgmap_class = {}
        self.class_of_vtable = {}
        self.stats = collections.Counter()

    # ------------------------------------------------------------------ inputs
    def fname(self, f):
        return f.full if f else "?"

    def load_names(self):
        # names.tsv labels (non-functions), layouts/globals.h, layouts vtable/message-map comments
        for a, (n, c) in self.im.names.items():
            if self.lo <= a < self.hi:
                self.names[a] = (n, c, "NAMES.md")
        g = os.path.join(R, "layouts", "globals.h")
        if os.path.exists(g):
            for m in re.finditer(r'\{(0x[0-9a-fA-F]+),\s*(0x[0-9a-fA-F]+|\d+),\s*"([^"]*)",\s*"([^"]*)",\s*"([^"]*)"',
                                 open(g, encoding="utf-8").read()):
                a = int(m.group(1), 16)
                self.names.setdefault(a, (m.group(4), m.group(5), "globals.h"))
                self.globals_h = getattr(self, "globals_h", {})
                self.globals_h[a] = (int(m.group(2), 0), m.group(3), m.group(4), m.group(5))
        ld = os.path.join(R, "layouts")
        for fn in os.listdir(ld):
            if not fn.endswith(".h"):
                continue
            for line in open(os.path.join(ld, fn), encoding="utf-8"):
                m = re.match(r"\s*//\s*(C\w+)\b(.*)", line)
                if not m:
                    continue
                cls, rest = m.group(1), m.group(2)
                v = re.search(r"vtable (0x[0-9a-fA-F]+)", rest)
                if v:
                    self.vtable_class.setdefault(int(v.group(1), 16), cls)
                mm = re.search(r"message map (0x[0-9a-fA-F]+)", rest)
                if mm:
                    self.msgmap_class.setdefault(int(mm.group(1), 16), cls)
        # layouts/app.h notes that 0x451eb4 is CReleaseFile's, not CGlobals'
        if self.vtable_class.get(0x451eb4) == "CGlobals":
            self.vtable_class[0x451eb4] = "CReleaseFile"

    def load_ghidra(self):
        if not self.aux:
            return
        p = os.path.join(self.aux, "ghidra_data.tsv")
        if os.path.exists(p):
            for line in list(open(p, encoding="utf-8"))[1:]:
                a, ln, t, lab, v = (line.rstrip("\n").split("\t") + [""] * 5)[:5]
                self.ghidra_items.append((int(a, 16), int(ln), t, lab, v))
        p = os.path.join(self.aux, "ghidra_refs.tsv")
        if os.path.exists(p):
            for line in list(open(p, encoding="utf-8"))[1:]:
                to, frm, ff, typ = (line.rstrip("\n").split("\t") + [""] * 4)[:4]
                try:
                    fa = int(frm, 16)
                except ValueError:
                    continue
                if self.lo <= fa < self.hi:
                    self.data_ptrs[int(to, 16)].append(fa)

    def scan_code(self):
        im = self.im
        for f in self.funcs:
            for ins in f.insns:
                mn = ins.mnemonic
                for op in ins.operands:
                    if op.type == x86.X86_OP_IMM:
                        v = op.imm & 0xFFFFFFFF
                        if self.lo <= v < self.hi:
                            self.code_refs[v].append((f, ins.address, "imm", 0, mn))
                    elif op.type == x86.X86_OP_MEM:
                        v = op.mem.disp & 0xFFFFFFFF
                        if not (self.lo <= v < self.hi):
                            continue
                        if op.mem.base == 0 and op.mem.index == 0:
                            k = "abs"
                        elif op.mem.index != 0 and op.mem.base == 0:
                            k = "idx"
                        else:
                            k = "base"
                        if mn == "lea":
                            k = "lea"
                        if mn == "jmp" and k == "idx":
                            k = "jumptable"
                        self.code_refs[v].append((f, ins.address, k, op.size, mn))
        # data -> data/code pointers (aligned dwords)
        for sec in (".rdata", ".data"):
            lo, hi, rawhi = im.secs[sec]
            for a in range(lo, rawhi - 3, 4):
                v = im.u32(a)
                if self.lo <= v < self.hi and a not in self.data_ptrs.get(v, []):
                    self.data_ptrs[v].append(a)

    # ------------------------------------------------------------------ placement
    def free(self, a, n):
        return all((a + i) not in self.owner for i in range(n))

    def place(self, it, force=False):
        if it.size <= 0:
            return False
        if not force and not self.free(it.addr, it.size):
            return False
        for i in range(it.size):
            self.owner[it.addr + i] = it
        self.items.append(it)
        return True

    def next_owned(self, a, limit):
        while a < limit and a not in self.owner:
            a += 1
        return a

    def sec_limit(self, a):
        s = self.im.sec_of(a)
        return self.im.secs[s][1] if s else a

    # ------------------------------------------------------------------ layer 1: imports
    def layer_imports(self):
        im = self.im
        pe = im.pe
        base = im.base
        dd = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1]
        n_desc = len(im.import_desc) + 1
        self.place(Item(base + dd.VirtualAddress, n_desc * 20, "import_dir", "IMAGE_IMPORT_DESCRIPTOR[%d]" % n_desc,
                        "__IMPORT_DESCRIPTORS", "%d DLLs + null" % (n_desc - 1), layer=1))
        for d in im.import_desc:
            dll = d.dll.decode()
            # IAT
            ft = base + d.struct.FirstThunk
            for k, imp in enumerate(d.imports):
                nm = im.iat[imp.address][1]
                self.place(Item(imp.address, 4, "iat", "void* (import)", "__imp_" + nm, "%s!%s" % (dll, nm), layer=1))
            end = ft + 4 * len(d.imports)
            self.place(Item(end, 4, "iat", "null", "", "%s IAT terminator" % dll, layer=1))
            # INT
            oft = base + d.struct.OriginalFirstThunk
            self.place(Item(oft, 4 * (len(d.imports) + 1), "import_int", "IMAGE_THUNK_DATA[%d]" % (len(d.imports) + 1),
                            "", "%s import name table" % dll, layer=1))
            for imp in d.imports:
                if imp.name:
                    ha = base + imp.hint_name_table_rva
                    ln = 2 + len(imp.name) + 1
                    ln += ln & 1
                    self.place(Item(ha, ln, "import_name", "IMAGE_IMPORT_BY_NAME", "",
                                    "hint %d %s" % (imp.hint, imp.name.decode()), layer=1))
            na = base + d.struct.Name
            ln = len(d.dll) + 1
            self.place(Item(na, ln, "import_dllname", "char[%d]" % ln, "", dll, layer=1))
        self.stats["imports"] = len(im.iat)

    # ------------------------------------------------------------------ layer 2: EH
    def layer_eh(self):
        im = self.im
        funcinfos = {}
        scopetables = {}
        fr = os.path.join(R, "matching", "frames", "frames_summary.csv")
        for row in csv.DictReader(open(fr, encoding="utf-8")):
            if row["eh"] == "cxx" and row["eh_data"]:
                funcinfos[int(row["eh_data"], 16)] = (int(row["addr"], 16), row["name"])
            elif row["eh"] == "seh" and row["eh_data"]:
                scopetables[int(row["eh_data"], 16)] = (int(row["addr"], 16), row["name"])
        # catch funclets & handler stubs may also reference FuncInfo (mov eax, FuncInfo)
        for t, refs in self.code_refs.items():
            if self.lo <= t < self.hi and im.u32(t) == 0x19930520 and t not in funcinfos:
                f = refs[0][0]
                funcinfos[t] = (f.addr, f.full)
        typedescs = set()
        for fi, (fa, fn) in sorted(funcinfos.items()):
            magic, maxst, punw, ntry, ptry = struct.unpack("<5I", im.b(fi, 20))
            if magic != 0x19930520:
                continue
            nip, pip = struct.unpack("<2I", im.b(fi + 20, 8))
            self.place(Item(fi, 0x1C, "eh_funcinfo", "FuncInfo", "$T_FuncInfo_%08x" % fa,
                            "maxState %d, unwind %08x, tries %d @%08x" % (maxst, punw, ntry, ptry),
                            note="function %08x %s" % (fa, fn), layer=2))
            self.stats["eh_funcinfo"] += 1
            if punw and maxst:
                acts = []
                for k in range(maxst):
                    st, act = struct.unpack("<iI", im.b(punw + 8 * k, 8))
                    acts.append("%d:%s" % (st, ("%08x" % act) if act else "0"))
                self.place(Item(punw, 8 * maxst, "eh_unwindmap", "UnwindMapEntry[%d]" % maxst,
                                "$T_UnwindMap_%08x" % fa, " ".join(acts)[:300],
                                note="function %08x %s" % (fa, fn), layer=2))
            if ptry and ntry:
                self.place(Item(ptry, 0x14 * ntry, "eh_trymap", "TryBlockMapEntry[%d]" % ntry,
                                "$T_TryMap_%08x" % fa, "", note="function %08x %s" % (fa, fn), layer=2))
                for k in range(ntry):
                    lo_, hi_, ch, ncatch, phand = struct.unpack("<iiiiI", im.b(ptry + 0x14 * k, 20))
                    if phand and 0 < ncatch < 32:
                        hs = []
                        for j in range(ncatch):
                            adj, ptype, disp, hnd = struct.unpack("<IIiI", im.b(phand + 16 * j, 16))
                            hs.append("type %08x handler %08x" % (ptype, hnd))
                            if ptype:
                                typedescs.add(ptype)
                        self.place(Item(phand, 16 * ncatch, "eh_handlers", "HandlerType[%d]" % ncatch,
                                        "$T_Handlers_%08x_%d" % (fa, k), "; ".join(hs),
                                        note="function %08x %s, try %d (states %d..%d)" % (fa, fn, k, lo_, hi_), layer=2))
            if pip and nip:
                self.place(Item(pip, 8 * nip, "eh_ipmap", "IptoStateMapEntry[%d]" % nip, "", "", layer=2))
        for td in sorted(typedescs):
            # TypeDescriptor {pVFTable, spare, char name[]}
            r = scan_cstr(im, td + 8, td + 8 + 256)
            ln = r[0] if r else 0
            nm = im.b(td + 8, ln).decode("latin-1")
            size = 8 + ln + 1
            size = (size + 3) & ~3
            self.place(Item(td, size, "rtti_typedesc", "TypeDescriptor", nm, nm, note="catch type", layer=2))
            self.stats["rtti_typedesc"] += 1
        for st, (fa, fn) in sorted(scopetables.items()):
            n = 0
            while n < 64:
                prev, filt, hnd = struct.unpack("<iII", im.b(st + 12 * n, 12))
                if not (im.in_text(hnd) and (filt == 0 or im.in_text(filt)) and -1 <= prev < n):
                    break
                n += 1
            if n:
                self.place(Item(st, 12 * n, "seh_scopetable", "_SCOPETABLE_ENTRY[%d]" % n, "", "",
                                note="function %08x %s" % (fa, fn), layer=2))

    # ------------------------------------------------------------------ layer 3: CRT init tables
    def layer_crt(self):
        im = self.im
        entry = im.base + im.pe.OPTIONAL_HEADER.AddressOfEntryPoint
        f = im.fmap.get(entry)
        if not f:
            return
        ins = f.insns
        for i, x in enumerate(ins):
            if x.mnemonic != "call" or i < 2:
                continue
            a, b = ins[i - 2], ins[i - 1]
            if a.mnemonic == "push" and b.mnemonic == "push" and a.operands[0].type == x86.X86_OP_IMM \
                    and b.operands[0].type == x86.X86_OP_IMM:
                hi_, lo_ = a.operands[0].imm & 0xFFFFFFFF, b.operands[0].imm & 0xFFFFFFFF
                if self.lo <= lo_ < hi_ < self.hi and hi_ - lo_ < 0x400:
                    n = (hi_ - lo_) // 4
                    ptrs = [im.u32(lo_ + 4 * k) for k in range(n)]
                    nm = "__xi" if not any(im.fmap.get(p) and "StaticCtor" in im.fmap[p].full for p in ptrs) else "__xc"
                    vals = " ".join(("%08x" % p + ("(" + im.fmap[p].full + ")" if p in im.fmap else "")) if p else "0"
                                    for p in ptrs)
                    self.place(Item(lo_, hi_ - lo_, "crt_init_table", "_PVFV[%d]" % n,
                                    "%s_a..%s_z" % (nm, nm), vals[:600],
                                    note="_initterm(%08x, %08x) in entry; static-initializer order = link order" % (lo_, hi_),
                                    layer=3))
                    self.place(Item(hi_, 4, "crt_init_table", "_PVFV", "%s_z" % nm, "%08x" % im.u32(hi_), layer=3))
                    self.stats["crt_tables"] += 1

    # ------------------------------------------------------------------ layer 4: MFC
    def returns_const(self, f):
        """mov eax, imm32 ; ret  (optionally inside push ebp/mov ebp,esp ... pop ebp)."""
        core = [i for i in f.insns if i.mnemonic not in ("push", "pop", "ret") and
                not (i.mnemonic == "mov" and (i.op_str in ("ebp, esp", "esp, ebp") or
                                              re.fullmatch(r"dword ptr \[ebp - (0x[0-9a-f]+|\d+)\], ecx", i.op_str)))]
        if len(core) == 1 and core[0].mnemonic == "mov" and core[0].op_str.startswith("eax, "):
            op = core[0].operands[1]
            if op.type == x86.X86_OP_IMM:
                return ("imm", op.imm & 0xFFFFFFFF)
            if op.type == x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
                return ("mem", op.mem.disp & 0xFFFFFFFF)
        return None

    def layer_mfc(self):
        im = self.im
        self.const_funcs = {}
        for f in self.funcs:
            if f.kind in ("app", "lib") and len(f.insns) <= 8:
                r = self.returns_const(f)
                if r:
                    self.const_funcs[f.addr] = r
        # CRuntimeClass: {name, size, schema, pfnCreate, pfnGetBase, pNext}
        self.rtc = {}
        for fa, (k, v) in self.const_funcs.items():
            if k != "imm" or not (self.lo <= v < self.hi):
                continue
            pn, sz, sch, pcr, pgb, pnx = struct.unpack("<6I", im.b(v, 24))
            if self.lo <= pn < self.hi and 0 < sz < 0x100000 and (sch == 0xFFFF or sch < 16) \
                    and (pcr == 0 or im.in_text(pcr)) and im.in_text(pgb) and pnx == 0:
                r = scan_cstr(im, pn, pn + 64)
                cname = im.b(pn, r[0]).decode("latin-1") if r and r[1] else "?"
                self.rtc[v] = cname
                self.place(Item(v, 24, "mfc_runtimeclass", "CRuntimeClass", "%s::class%s" % (cname, cname),
                                "\"%s\" size 0x%x schema 0x%x create %08x getbase %08x" % (cname, sz, sch, pcr, pgb),
                                note="GetRuntimeClass %08x" % fa, layer=4))
                self.stats["runtimeclass"] += 1
        # message maps
        self.msgmaps = {}
        for fa, (k, v) in self.const_funcs.items():
            if k != "imm" or not (self.lo <= v < self.hi):
                continue
            pbase, pent = struct.unpack("<2I", im.b(v, 8))
            if not (im.in_text(pbase) and self.lo <= pent < self.hi):
                continue
            ents = []
            a = pent
            ok = True
            while len(ents) < 400:
                rec = struct.unpack("<6I", im.b(a, 24))
                if rec == (0, 0, 0, 0, 0, 0):
                    break
                if not (im.in_text(rec[5]) and rec[4] < 80):
                    ok = False
                    break
                ents.append(rec)
                a += 24
            if not ok:
                continue
            cls = self.msgmap_class.get(v, "") or self.cls_from_func(fa)
            self.msgmaps[v] = (pent, len(ents), fa)
            self.place(Item(v, 8, "mfc_msgmap", "AFX_MSGMAP", (cls + "::messageMap") if cls else "messageMap_%08x" % v,
                            "base %08x entries %08x (%d)" % (pbase, pent, len(ents)), note="GetMessageMap %08x" % fa,
                            layer=4))
            self.place(Item(pent, 24 * (len(ents) + 1), "mfc_msgmap_entries", "AFX_MSGMAP_ENTRY[%d]" % (len(ents) + 1),
                            (cls + "::_messageEntries") if cls else "_messageEntries_%08x" % pent,
                            "; ".join("msg %x code %x id %d-%d sig %d -> %08x" % e for e in ents)[:800],
                            note="%d entries + terminator" % len(ents), layer=4))
            self.stats["msgmaps"] += 1
        self.layer_eventsinks()
        self.layer_guids()
        self.layer_rtti()

    def cls_from_func(self, fa):
        f = self.im.fmap.get(fa)
        return f.full.split("::")[0] if f and "::" in f.full else ""

    def layer_eventsinks(self):
        """AFX_EVENTSINKMAP {pfnGetBaseMap, lpEntries, lpEntryCount} + AFX_EVENTSINKMAP_ENTRY[] (40 bytes:
        AFX_DISPMAP_ENTRY {lpszName, lDispID, lpszParams, WORD vt (+pad), pfn, pfnSet, nPropOffset, flags}
        + nCtrlIDFirst, nCtrlIDLast). Terminator: name 0, dispid -1, vt VT_EMPTY... (END_EVENTSINK_MAP)."""
        im = self.im
        self.eventsinks = {}
        for fa, (k, v) in self.const_funcs.items():
            if k != "imm" or im.sec_of(v) != ".rdata":
                continue
            pbase, pent, pcnt = struct.unpack("<3I", im.b(v, 12))
            if not (im.in_text(pbase) and im.sec_of(pent) == ".rdata" and im.sec_of(pcnt) == ".data"):
                continue
            ents = []
            a = pent
            while len(ents) < 100:
                e = struct.unpack("<iiiHHIIiIii", im.b(a, 40))
                name, dispid, params, vt, _pad, pfn, pfnset, propoff, flags, first, last = e
                if name == 0 and pfn == 0:
                    break
                if not im.in_text(pfn):
                    ents = None
                    break
                ents.append(e)
                a += 40
            if ents is None:
                continue
            cls = self.cls_from_func(fa)
            self.eventsinks[v] = (pent, len(ents), cls)
            self.place(Item(v, 12, "mfc_eventsinkmap", "AFX_EVENTSINKMAP", (cls or "c%08x" % v) + "::eventsinkMap",
                            "base %08x entries %08x count %08x" % (pbase, pent, pcnt), note="GetEventSinkMap %08x" % fa,
                            layer=4))
            desc = []
            for e in ents:
                name, dispid, params, vt, _pad, pfn, pfnset, propoff, flags, first, last = e
                nm = ""
                r = scan_cstr(im, name, name + 64) if name else None
                if r:
                    nm = im.b(name, r[0]).decode("latin-1")
                desc.append("ctrl %d dispid %d '%s' params %08x vt %d -> %08x" % (first, dispid, nm, params, vt, pfn))
                if params and im.sec_of(params) == ".data":
                    z = im.b(params, 64).find(b"\0")
                    self.place(Item(params, z + 1, "mfc_vts_params", "char[%d] (VTS_ codes)" % (z + 1), "",
                                    im.b(params, z).hex(), note="event parameter types (VTS_*) for %s" % cls, layer=4))
            self.place(Item(pent, 40 * (len(ents) + 1), "mfc_eventsink_entries",
                            "AFX_EVENTSINKMAP_ENTRY[%d]" % (len(ents) + 1), (cls or "c%08x" % v) + "::_eventsinkEntries",
                            "; ".join(desc)[:800], note="%d entries + terminator" % len(ents), layer=4))
            self.place(Item(pcnt, 4, "mfc_eventsink_count", "UINT", (cls or "c%08x" % v) + "::_eventsinkEntryCount",
                            "0x%x" % im.u32(pcnt), note="lazily computed entry count, initial (UINT)-1", layer=4))
            self.stats["eventsinks"] += 1

    def layer_guids(self):
        im = self.im
        for t, refs in self.code_refs.items():
            if im.sec_of(t) != ".rdata":
                continue
            if any("clsid" in f.full.lower() or "iid" in f.full.lower().split("::")[-1][:4] for f, _, _, _, _ in refs):
                d1, d2, d3 = struct.unpack("<IHH", im.b(t, 8))
                d4 = im.b(t + 8, 8)
                g = "{%08X-%04X-%04X-%s-%s}" % (d1, d2, d3, d4[:2].hex().upper(), d4[2:].hex().upper())
                cls = self.cls_from_func(refs[0][0].addr)
                self.place(Item(t, 16, "guid", "GUID", "CLSID_" + (cls or "%08x" % t), g, layer=4))
                self.stats["guids"] += 1

    def layer_rtti(self):
        """MSVC RTTI for classes with a COL before the vftable (here only the CRT's type_info)."""
        im = self.im
        tds = set()
        for a, ln, t, lab, v in self.ghidra_items:
            if t == "TypeDescriptor":
                tds.add(a)
        for a, (n, c, src) in list(self.names.items()):
            if "RTTI_Type_Descriptor" in n:
                tds.add(a)
        for td in sorted(tds):
            r = scan_cstr(im, td + 8, td + 8 + 256)
            ln = r[0] if r else 0
            nm = im.b(td + 8, ln).decode("latin-1")
            self.place(Item(td, (8 + ln + 1 + 3) & ~3, "rtti_typedesc", "TypeDescriptor", nm, nm, layer=2))
        # COL: {sig 0, offset, cdOffset, pTypeDescriptor, pClassHierarchyDescriptor}; vftable follows its pointer
        for a in range(im.secs[".rdata"][0], im.secs[".rdata"][1] - 20, 4):
            sig, off, cdo, ptd, pchd = struct.unpack("<5I", im.b(a, 20))
            if sig != 0 or ptd not in tds or im.sec_of(pchd) != ".rdata":
                continue
            tdname = self.names.get(ptd, ("",))[0] or im.b(ptd + 8, 32).split(b"\0")[0].decode("latin-1")
            self.place(Item(a, 20, "rtti_col", "RTTICompleteObjectLocator", tdname + "::`RTTI Complete Object Locator'",
                            "td %08x chd %08x" % (ptd, pchd), layer=2))
            s2, attr, nb, pbca = struct.unpack("<4I", im.b(pchd, 16))
            self.place(Item(pchd, 16, "rtti_chd", "RTTIClassHierarchyDescriptor", "", "bases %d array %08x" % (nb, pbca),
                            layer=2))
            if 0 < nb < 16:
                self.place(Item(pbca, 4 * nb, "rtti_bca", "RTTIBaseClassDescriptor*[%d]" % nb, "",
                                " ".join("%08x" % im.u32(pbca + 4 * k) for k in range(nb)), layer=2))
                for k in range(nb):
                    bcd = im.u32(pbca + 4 * k)
                    self.place(Item(bcd, 24, "rtti_bcd", "RTTIBaseClassDescriptor", "", "td %08x" % im.u32(bcd),
                                    layer=2))
            # the vftable whose slot -1 points at this COL
            for p in self.data_ptrs.get(a, []):
                if im.sec_of(p) == ".rdata" and im.in_text(im.u32(p + 4)):
                    self.place(Item(p, 4, "rtti_col_ptr", "RTTICompleteObjectLocator*", "", "%08x" % a,
                                    note="vftable[-1]", layer=2))
                    n = 0
                    while im.in_text(im.u32(p + 4 + 4 * n)) and (p + 4 + 4 * n) not in self.owner:
                        n += 1
                    cls = tdname.replace("::RTTI_Type_Descriptor", "")
                    self.place(Item(p + 4, 4 * n, "vtable", "void*[%d]" % n, cls + "::`vftable'",
                                    " ".join("%d:%08x" % (k, im.u32(p + 4 + 4 * k)) for k in range(n)),
                                    note="class from RTTI", layer=2))

    # ------------------------------------------------------------------ layer 5: vtables
    def find_vtables(self):
        im = self.im
        starts = set()
        for t, refs in self.code_refs.items():
            if im.sec_of(t) != ".rdata":
                continue
            for f, ia, k, sz, mn in refs:
                if k != "imm" or mn != "mov":
                    continue
                ins = next(i for i in f.insns if i.address == ia)
                op0 = ins.operands[0]
                if op0.type == x86.X86_OP_MEM and op0.mem.base != 0 and op0.mem.base != x86.X86_REG_EBP \
                        and op0.mem.base != x86.X86_REG_ESP and im.in_text(im.u32(t)):
                    starts.add(t)
        starts |= {a for a in self.vtable_class if im.sec_of(a) == ".rdata"}
        vt = {}
        ss = sorted(starts)
        for i, s in enumerate(ss):
            lim = ss[i + 1] if i + 1 < len(ss) else im.secs[".rdata"][1]
            slots = []
            a = s
            while a < lim and im.in_text(im.u32(a)):
                if (a in self.owner and a != s) or (a != s and a in self.rtc):
                    break
                slots.append(im.u32(a))
                a += 4
            if slots:
                vt[s] = slots
        return vt

    def class_for_vtable(self, s, slots):
        if s in self.vtable_class:
            return self.vtable_class[s], "layouts"
        r = self.const_funcs.get(slots[0])
        if r and r[0] == "imm" and r[1] in self.rtc:
            return self.rtc[r[1]], "GetRuntimeClass"
        for sl in slots[:16]:
            r = self.const_funcs.get(sl)
            if r and r[0] == "imm" and r[1] in self.msgmaps and r[1] in self.msgmap_class:
                return self.msgmap_class[r[1]], "GetMessageMap"
        # class from a named method in the vtable (Class::Method in names.tsv)
        cn = collections.Counter()
        for sl in slots:
            f = self.im.fmap.get(sl)
            if f and "::" in f.full and f.kind == "app":
                cn[f.full.split("::")[0]] += 1
        if cn:
            return cn.most_common(1)[0][0], "method names (guess)"
        return "", ""

    def layer_vtables(self):
        self.vtables = {}
        for s, slots in sorted(self.find_vtables().items()):
            cls, how = self.class_for_vtable(s, slots)
            self.vtables[s] = (cls, slots, how)
            desc = " ".join("%d:%08x" % (k, p) for k, p in enumerate(slots))
            nm = (cls + "::`vftable'") if cls else "vftable_%08x" % s
            self.place(Item(s, 4 * len(slots), "vtable", "void*[%d]" % len(slots), nm, desc[:900],
                            conf="sure" if how in ("layouts", "GetRuntimeClass", "GetMessageMap") else "likely",
                            note="class from %s" % how if cls else "class unknown", layer=5))
            self.stats["vtables"] += 1

    # ------------------------------------------------------------------ layer 6: floats
    def layer_floats(self):
        im = self.im
        for t, refs in sorted(self.code_refs.items()):
            kinds = set()
            for f, ia, k, sz, mn in refs:
                if k in ("abs", "idx") and mn in FP_MNEM and sz in (4, 8, 10):
                    kinds.add(("f", sz))
                elif k in ("abs", "idx") and mn in FI_MNEM and sz in (2, 4, 8):
                    kinds.add(("i", sz))
            if len(kinds) != 1:
                continue
            (fk, sz), = kinds
            if fk == "i":
                continue   # integer globals loaded with fild: handled as globals
            raw = im.b(t, sz)
            if sz == 4:
                v = struct.unpack("<f", raw)[0]
                ty = "float"
            elif sz == 8:
                v = struct.unpack("<d", raw)[0]
                ty = "double"
            else:
                ty, v = "long double", None
            if im.sec_of(t) != ".rdata":
                continue   # FP data in .data are variables / struct members: globals layer
            h = ext80_hex(v) if v is not None else None
            nm = "__real@%d@%s" % (sz, h) if h and im.sec_of(t) == ".rdata" else ""
            if t in self.names:
                nm = self.names[t][0]
            self.place(Item(t, sz, "float_const", ty, nm, repr(v) if v is not None else raw.hex(), layer=6))
            self.stats["floats"] += 1

    # ------------------------------------------------------------------ manual annotations
    MANUAL = [
        # addr, size, kind, type, name, note
        (0x45a514, 8, "global", "int[2]", "g_haspPasswords",
         "HASP_PASS1, HASP_PASS2: the HASP passwords that CMainFrame::CMainFrame 0x41cb9b, CConfigDlg::OnInitDialog 0x406327 and"
         " MonitorEnterService 0x43dab2 pass to HaspSeed as immediates; this copy has no code reference (guess: an"
         " unused/const global in the MainFrm TU, just before its indicators[])"),
        (0x45a51c, 16, "global", "UINT[4]", "indicators",
         "MFC AppWizard status-bar table {ID_SEPARATOR, ID_INDICATOR_CAPS 0xE701, _NUM 0xE702, _SCRL 0xE703} of"
         " MainFrm.cpp; no code reference left (likely: OnCreate's SetIndicators call was removed)"),
    ]

    def layer_manual(self):
        for a, n, kind, ty, nm, note in self.MANUAL:
            self.place(Item(a, n, kind, ty, nm, self.im.b(a, n).hex(), conf="likely", note=note, layer=3))

    # ------------------------------------------------------------------ layer 7: strings
    def add_string(self, a, layer, referenced, conf="sure"):
        im = self.im
        lim = self.next_owned(a, self.sec_limit(a))
        lim = min(lim, im.raw_end(im.sec_of(a)))
        r = scan_cstr(im, a, lim)
        if r is None:
            return False
        ln, ok, sj = r
        if not ok and not referenced:
            return False
        if im.sec_of(a) == ".rdata" and (ln < 4 or not ok):
            return False   # .rdata has no short literals here; short "strings" there are pointers
        if a % 4 == 0 and ln <= 3 and not referenced and (self.lo <= im.u32(a) < self.hi or im.in_text(im.u32(a))):
            return False
        if not ok:
            # referenced but contains odd bytes: still a C string (binary escapes kept)
            data = im.b(a, lim - a)
            z = data.find(b"\0")
            if z < 0:
                return False
            ln = z
        raw = im.b(a, ln)
        val = decode(raw)
        kind = "string_sjis" if sj else "string"
        nm = self.names.get(a, ("",))[0] or ("s_" + sanitize(raw.decode("cp932", errors="replace")) if ln else "s_empty")
        return self.place(Item(a, ln + 1, kind, "char[%d]" % (ln + 1), nm, val,
                               conf=conf if ok else "likely",
                               note=("" if referenced else "unreferenced") + ("" if ok else " non-text bytes"),
                               layer=layer))

    def ins_at(self, f, ia):
        for i in f.insns:
            if i.address == ia:
                return i
        return None

    def object_ref(self, refs):
        """True if some reference uses the address as an object (this pointer / static ctor / store)."""
        for f, ia, k, sz, mn in refs:
            if mn == "push":
                continue   # passed as an argument: no evidence either way
            if "StaticCtor" in f.full or "StaticDtor" in f.full:
                return True
            ins = self.ins_at(f, ia)
            if ins is not None and mn in ("mov", "lea") and ins.op_str.startswith(("ecx,", "ecx, ")):
                return True
            if k in ("abs", "idx", "base") and mn != "push":
                return True
        return False

    def layer_known_globals(self):
        """globals.h entries with a known size are placed before the string scan (CString arrays etc.)."""
        im = self.im
        for t, (size, ty, nm, conf) in sorted(getattr(self, "globals_h", {}).items()):
            if size and im.sec_of(t) == ".data":
                size = min(size, self.next_owned(t, t + size) - t)
                bss = t >= im.raw_end(".data")
                val = "(bss, zero)" if bss else im.b(t, min(size, 16)).hex() + ("..." if size > 16 else "")
                if ty.startswith("char[]") and not bss:
                    continue   # a literal: let the string layer size it
                self.place(Item(t, size, "global_bss" if bss else "global", ty, nm, val, conf=conf,
                                note="layouts/globals.h", layer=6))

    def thunk_targets(self):
        im = self.im
        tt = {}
        for f in self.funcs:
            if f.kind == "thunk" and f.insns:
                op = f.insns[0].operands[0] if f.insns[0].operands else None
                if f.insns[0].mnemonic == "jmp" and op is not None and op.type == x86.X86_OP_MEM:
                    d = op.mem.disp & 0xFFFFFFFF
                    if d in im.iat:
                        tt[f.addr] = im.iat[d][1]
        return tt

    def layer_vts(self):
        """static BYTE parms[] = VTS_...; pushed to COleDispatchDriver::InvokeHelper / SetProperty."""
        im = self.im
        tt = self.thunk_targets()
        dispf = set()
        for f in self.funcs:
            for i in f.insns:
                if i.mnemonic == "call" and i.operands[0].type == x86.X86_OP_IMM:
                    n = tt.get(i.operands[0].imm & 0xFFFFFFFF, "")
                    if "InvokeHelper" in n or "SetProperty" in n or "GetProperty" in n:
                        dispf.add(f.addr)
        for t, refs in sorted(self.code_refs.items()):
            if t in self.owner or im.sec_of(t) != ".data":
                continue
            if not all(mn == "push" and f.addr in dispf for f, _, _, _, mn in refs):
                continue
            z = im.b(t, 32).find(b"\0")
            if z < 1 or not all(c < 0x60 for c in im.b(t, z)):
                continue
            fn = refs[0][0].full
            self.place(Item(t, z + 1, "mfc_vts_params", "BYTE[%d] (VTS_ codes)" % (z + 1), "",
                            im.b(t, z).hex(), note="static BYTE parms[] for InvokeHelper in %s" % fn, layer=7))
            self.stats["vts_params"] += 1

    def layer_strings(self):
        self.layer_vts()
        for t, refs in sorted(self.code_refs.items()):
            if t in self.owner:
                continue
            if any(k in ("imm", "lea") or (k == "abs" and mn == "push") for _, _, k, _, mn in refs):
                if self.im.u32(t) == 0 and not any(k in ("imm", "lea") for _, _, k, _, _ in refs):
                    continue
                # an imm reference that is clearly a global's address (mov reg, imm then [reg]) still gets a
                # string only if the bytes look like text
                r = scan_cstr(self.im, t, t + 4096)
                if r and r[1] and (r[0] >= 1 or self.im.sec_of(t) == ".data"):
                    if self.im.b(t, 1) == b"\0":
                        # empty string candidate: only when every reference pushes it as an argument
                        if self.object_ref(refs) or not all(mn == "push" for _, _, _, _, mn in refs):
                            continue
                    elif r[0] < 4 and self.object_ref(refs):
                        continue
                    if self.add_string(t, 7, True):
                        self.stats["strings_ref"] += 1
        # strings referenced only from data (pointer tables)
        for t, frm in sorted(self.data_ptrs.items()):
            if t in self.owner or not (self.lo <= t < self.hi) or t >= self.im.raw_end(self.im.sec_of(t)):
                continue
            r = scan_cstr(self.im, t, t + 1024)
            if r and r[1] and r[0] >= 2:
                if self.add_string(t, 7, True, conf="likely"):
                    self.stats["strings_dataref"] += 1

    # ------------------------------------------------------------------ layer 8: globals
    def layer_globals(self):
        im = self.im
        gh = getattr(self, "globals_h", {})
        targets = sorted(set(t for t in self.code_refs if im.sec_of(t) == ".data") | set(gh))
        # static object arrays: consecutive targets all referenced by the same _StaticCtor_<name>
        grouped = {}
        i = 0
        while i < len(targets):
            t = targets[i]
            ctors = {f.full for f, _, _, _, _ in self.code_refs.get(t, []) if "_StaticCtor_" in f.full}
            if t in self.owner or not ctors:
                i += 1
                continue
            ctor = sorted(ctors)[0]
            j = i + 1
            while j < len(targets) and targets[j] not in self.owner and \
                    any(f.full == ctor for f, _, _, _, _ in self.code_refs.get(targets[j], [])) and \
                    self.next_owned(t, targets[j]) == targets[j]:
                j += 1
            if j - i >= 2:
                end = self.next_owned(targets[j - 1], self.sec_limit(t))
                nxt = targets[j] if j < len(targets) else end
                end = min(end, nxt)
                grouped[t] = (end - t, ctor.split("_StaticCtor_")[-1], ctor, j - i)
            i = j
        for t, (size, nm, ctor, n) in grouped.items():
            bss = t >= im.raw_end(".data")
            nm = self.names.get(t, (nm,))[0]
            self.place(Item(t, size, "global_bss" if bss else "global", "object array (<= %d bytes, %d refs)" % (size, n),
                            nm, "(bss, zero)" if bss else im.b(t, min(size, 16)).hex() + "...", conf="likely",
                            note="static array constructed element by element in %s" % ctor, layer=8))
            self.stats["globals"] += 1
        for t in targets:
            if t in self.owner:
                continue
            refs = self.code_refs.get(t, [])
            sizes = [sz for _, _, k, sz, mn in refs if k in ("abs", "idx") and sz]
            idx = any(k in ("idx", "base", "lea") for _, _, k, _, _ in refs) or \
                any(k == "imm" and mn in ("mov", "push") for _, _, k, _, mn in refs)
            lim = self.next_owned(t, self.sec_limit(t))
            nxt = min([x for x in targets if x > t] + [lim])
            gap = nxt - t
            if t in gh:
                size, ty, nm, conf = gh[t]
                size = size or gap
                size = min(size, self.next_owned(t, t + size) - t)
                note = "layouts/globals.h"
            else:
                sz = max(sizes) if sizes else 0
                if idx or not sz:
                    size = gap
                    ty = "array/struct (<= %d bytes)" % gap if idx else "unknown (<= %d bytes)" % gap
                    conf = "guess"
                else:
                    size = sz
                    ty = {1: "u8", 2: "u16", 4: "u32", 8: "u64"}.get(sz, "u8[%d]" % sz)
                    fpk = [mn for _, _, k, s, mn in refs if mn in FP_MNEM or mn in FI_MNEM]
                    if fpk and sz == 8:
                        ty = "double"
                    elif fpk and sz == 4 and all(m in FP_MNEM for m in fpk):
                        ty = "float"
                    conf = "likely"
                nm = self.names.get(t, ("",))[0]
                note = ""
                ct = [f.full for f, _, _, _, _ in refs if "_StaticCtor_" in f.full]
                if not nm and ct:
                    nm = ct[0].split("_StaticCtor_")[-1]
                    note = "named after its static constructor"
            if size <= 0:
                continue
            bss = t >= im.raw_end(".data")
            if not nm:
                nm = ("g_bss_%08x" if bss else "g_%08x") % t
            if bss:
                val = "(bss, zero)"
            else:
                raw = im.b(t, min(size, 16))
                val = ("0x%x" % struct.unpack("<I", raw[:4])[0]) if size == 4 else raw.hex() + ("..." if size > 16 else "")
            self.place(Item(t, size, "global_bss" if bss else "global", ty, nm, val, conf=conf, note=note, layer=8))
            self.stats["globals"] += 1

    # ------------------------------------------------------------------ layer 9: leftovers
    def layer_ghidra(self):
        for a, ln, t, lab, v in self.ghidra_items:
            if not (self.lo <= a < self.hi) or not self.free(a, ln):
                continue
            if t in ("undefined *", "pointer", "dword", "undefined4", "undefined2", "undefined1", "word"):
                continue
            kind = "ghidra_" + re.sub(r"\W+", "_", t.split("[")[0]).strip("_").lower()
            if t in ("string", "TerminatedCString", "char"):
                if self.add_string(a, 9, False):
                    continue
                kind = "string"
            self.place(Item(a, ln, kind, t, lab, v[:200], conf="likely", note="typed by Ghidra", layer=9))

    def layer_fill(self):
        im = self.im
        self.unexplained = []
        for sec in (".rdata", ".data"):
            lo, hi, rawhi = im.secs[sec]
            a = lo
            while a < hi:
                if a in self.owner:
                    a = self.owner[a].addr + self.owner[a].size
                    continue
                b = self.next_owned(a, hi)
                self.fill_gap(a, b, rawhi)
                a = b

    def fill_gap(self, a, b, rawhi):
        im = self.im
        while a < b:
            if a >= rawhi:
                self.place(Item(a, b - a, "bss_unref", "u8[%d]" % (b - a), "", "(bss, zero)",
                                conf="", note="no direct code reference (struct member / array tail?)", layer=9))
                return
            e = min(b, rawhi)
            data = im.b(a, e - a)
            if data[0] == 0:
                z = len(data) - len(data.lstrip(b"\0"))
                nxt = a + z
                # alignment padding: up to the next 4/8/16 boundary of whatever follows
                if z < 4 or (z < 16 and nxt % 4 == 0 and nxt == e):
                    self.place(Item(a, z, "pad", "u8[%d]" % z, "", "", conf="sure", layer=9))
                else:
                    self.place(Item(a, z, "zero", "u8[%d]" % z, "", "zero bytes",
                                    conf="", note="unreferenced zero-initialized data", layer=9))
                a = nxt
                continue
            # pointer table?
            if a % 4 == 0:
                n = 0
                while a + 4 * n + 4 <= e:
                    v = im.u32(a + 4 * n)
                    if not (im.in_text(v) or self.lo <= v < self.hi):
                        break
                    n += 1
                if n >= 2:
                    tgts = [im.u32(a + 4 * k) for k in range(n)]
                    desc = " ".join("%08x" % v for v in tgts)
                    self.place(Item(a, 4 * n, "ptr_table", "void*[%d]" % n, "", desc[:600], conf="likely",
                                    note="unreferenced pointer table" if not self.code_refs.get(a) else "", layer=9))
                    a += 4 * n
                    continue
            r = scan_cstr(im, a, e)
            if r and r[1] and r[0] >= 3:
                if self.add_string(a, 9, False, conf="likely"):
                    a += r[0] + 1
                    continue
            # unexplained run until next zero dword boundary or gap end
            j = a + 1
            while j < e and not (j % 4 == 0 and im.b(j, 4) == b"\0\0\0\0"):
                j += 1
            raw = im.b(a, j - a)
            self.place(Item(a, j - a, "unknown", "u8[%d]" % (j - a), "", raw[:32].hex() + ("..." if j - a > 32 else ""),
                            conf="", note="UNEXPLAINED", layer=9))
            self.unexplained.append((a, j - a))
            a = j

    # ------------------------------------------------------------------ output
    def refs_of(self, it):
        fs = collections.OrderedDict()
        for a in range(it.addr, it.addr + it.size):
            for f, ia, k, sz, mn in self.code_refs.get(a, []):
                key = "%08x %s" % (f.addr, f.full)
                fs.setdefault(key, None)
        dfrom = set()
        for a in range(it.addr, min(it.addr + it.size, it.addr + 64)):
            for fa in self.data_ptrs.get(a, []):
                o = self.owner.get(fa)
                if o is not it:
                    dfrom.add("%08x" % fa)
        return list(fs), sorted(dfrom)

    def write(self):
        im = self.im
        self.items.sort(key=lambda x: x.addr)
        with open(OUT_CSV, "w", newline="", encoding="utf-8") as fh:
            w = csv.writer(fh)
            w.writerow(["addr", "section", "size", "kind", "type", "name", "value", "n_code_refs",
                        "ref_functions", "data_refs_from", "confidence", "note"])
            for it in self.items:
                if it.kind == "ptr_table":
                    tg = [self.owner.get(im.u32(it.addr + 4 * k)) for k in range(it.size // 4)]
                    if tg and all(x is not None and x.kind.startswith("string") for x in tg):
                        it.type = "char*[%d]" % len(tg)
                        it.value = " | ".join('"%s"' % x.value for x in tg)[:600]
                fs, df = self.refs_of(it)
                sec = im.sec_of(it.addr)
                if sec == ".data" and it.addr >= im.raw_end(".data"):
                    sec = ".bss"
                w.writerow(["%08x" % it.addr, sec, it.size, it.kind, it.type, it.name, it.value, len(fs),
                            " | ".join(fs[:12]) + (" | ...+%d" % (len(fs) - 12) if len(fs) > 12 else ""),
                            " ".join(df[:8]) + (" ..." if len(df) > 8 else ""), it.conf, it.note.strip()])
        self.write_md()

    def write_md(self):
        im = self.im
        by = collections.defaultdict(lambda: collections.Counter())
        for it in self.items:
            sec = im.sec_of(it.addr)
            if sec == ".data" and it.addr >= im.raw_end(".data"):
                sec = ".bss"
            by[sec][(it.kind, "n")] += 1
            by[sec][(it.kind, "b")] += it.size
        L = ["# Data map of windas.exe.bak (.rdata, .data, .bss)", "",
             "Generated by `matching/tools/data_map.py` (Track B). One row per item in `data_map.csv`, in address",
             "order (string-literal order matters for TU grouping: VC6 emits each TU's literals together, in first-use",
             "order, so runs of strings whose `ref_functions` fall in one function range mark a TU).", "",
             "Columns: addr, section, size, kind, type, name, value (strings decoded from cp932/SJIS, escaped),",
             "n_code_refs / ref_functions (functions whose instructions reference the item), data_refs_from (data",
             "addresses holding a pointer to it), confidence, note.", ""]
        for sec in (".rdata", ".data", ".bss"):
            lo, hi, rawhi = im.secs[".rdata" if sec == ".rdata" else ".data"]
            if sec == ".data":
                hi = rawhi
            elif sec == ".bss":
                lo = rawhi
            total = hi - lo
            L.append("## %s  0x%08x-0x%08x (%d bytes)" % (sec, lo, hi, total))
            L.append("")
            L.append("| kind | items | bytes | % |")
            L.append("|---|---:|---:|---:|")
            kinds = sorted({k for (k, t) in by[sec]}, key=lambda k: -by[sec][(k, "b")])
            for k in kinds:
                L.append("| %s | %d | %d | %.1f |" % (k, by[sec][(k, "n")], by[sec][(k, "b")],
                                                     100.0 * by[sec][(k, "b")] / total))
            L.append("")
        unk = sum(n for _, n in self.unexplained)
        L.append("## Coverage")
        L.append("")
        total = sum(im.secs[s][1] - im.secs[s][0] for s in (".rdata", ".data"))
        zero = sum(it.size for it in self.items if it.kind in ("zero", "bss_unref"))
        L.append("- Bytes mapped: %d of %d (every byte has a row)." % (sum(i.size for i in self.items), total))
        L.append("- **Unexplained non-zero bytes: %d** in %d runs (kind `unknown`)." % (unk, len(self.unexplained)))
        L.append("- Unreferenced zero bytes (kinds `zero`, `bss_unref`): %d. These are most likely tails of globals or"
                 " arrays that code reaches only through a base address plus offset; sizes of the globals before them"
                 " are therefore upper bounds." % zero)
        L.append("")
        if self.unexplained:
            L.append("### Unexplained runs")
            L.append("")
            L.append("| addr | size | first bytes | nearest item before |")
            L.append("|---|---:|---|---|")
            for a, n in self.unexplained:
                prev = max((it for it in self.items if it.addr < a and it.kind != "unknown"),
                           key=lambda x: x.addr, default=None)
                L.append("| %08x | %d | %s | %s |" % (a, n, im.b(a, min(n, 16)).hex(),
                                                     ("%08x %s %s" % (prev.addr, prev.kind, prev.name)) if prev else ""))
            L.append("")
        L.extend(self.md_notes())
        open(OUT_MD, "w", encoding="utf-8").write("\n".join(L) + "\n")

    def md_notes(self):
        im = self.im
        L = ["## Notes", ""]
        jt = sum(1 for t, refs in self.code_refs.items() for r in refs if r[2] == "jumptable")
        text_jt = 0
        for f in self.funcs:
            for ins in f.insns:
                if ins.mnemonic == "jmp" and ins.operands[0].type == x86.X86_OP_MEM and ins.operands[0].mem.index:
                    if im.in_text(ins.operands[0].mem.disp & 0xFFFFFFFF):
                        text_jt += 1
        L.append("- Switch jump tables: %d in .rdata/.data; %d in .text (VC6 places them right after the function's"
                 " code, so they belong to the function bytes, not to this map)." % (jt, text_jt))
        L.append("- String literals live in **.data** (VC6 without /GF puts literals in writable .data); .rdata holds"
                 " vtables, message maps, CRuntimeClass objects, EH tables, float constants and the import tables.")
        L.append("- Vtables: %d; with class name: %d. Message maps: %d. CRuntimeClass objects: %d. EH FuncInfo: %d."
                 % (len(self.vtables), sum(1 for v in self.vtables.values() if v[0]), len(self.msgmaps), len(self.rtc),
                    self.stats["eh_funcinfo"]))
        L.append("- Float constants are named `__real@<size>@<80-bit extended hex>` like VC6's COMDAT symbols"
                 " (UNSURE: VC6 writes the hex in this form; check against a real VC6 .obj).")
        L.append("- Globals sized only by the gap to the next referenced address carry type `array/struct (<= n)` or"
                 " `unknown (<= n)` and confidence guess.")
        counts = collections.Counter(it.kind for it in self.items)
        L.append("- Item counts by kind: " + ", ".join("%s %d" % kv for kv in sorted(counts.items())))
        L.append("")
        # string runs by referencing function (TU hint)
        L.append("## String-literal runs (TU hint)")
        L.append("")
        L.append("Consecutive .data strings grouped by the address range of the functions that reference them.")
        L.append("A new run starts when the referencing function jumps backwards or far forwards (> 0x300 bytes of code with no literal use).")
        L.append("")
        L.append("| first string | last string | strings | referencing functions |")
        L.append("|---|---|---:|---|")
        runs = []
        cur = None
        for it in self.items:
            if not it.kind.startswith("string") or im.sec_of(it.addr) != ".data":
                continue
            fs = [f.addr for a in range(it.addr, it.addr + it.size) for f, _, _, _, _ in self.code_refs.get(a, [])]
            if not fs:
                if cur:
                    cur[2] += 1
                    cur[1] = it.addr
                continue
            lo_, hi_ = min(fs), max(fs)
            if cur and lo_ >= cur[5] - 0x100 and lo_ <= cur[5] + 0x300:
                cur[1] = it.addr
                cur[2] += 1
                cur[4] = max(cur[4], hi_)
                cur[3] = min(cur[3], lo_)
                cur[5] = hi_
            else:
                cur = [it.addr, it.addr, 1, lo_, hi_, hi_]
                runs.append(cur)
        for r in runs:
            L.append("| %08x | %08x | %d | %08x-%08x |" % tuple(r[:5]))
        L.append("")
        return L

    def run(self):
        self.load_names()
        self.load_ghidra()
        self.scan_code()
        self.layer_imports()
        self.layer_eh()
        self.layer_crt()
        self.layer_mfc()
        self.layer_vtables()
        self.layer_floats()
        self.layer_manual()
        self.layer_known_globals()
        self.layer_strings()
        self.layer_globals()
        self.layer_ghidra()
        self.layer_fill()
        self.write()
        return self


def main():
    aux = sys.argv[1] if len(sys.argv) > 1 else None
    dm = DataMap(aux).run()
    print("items", len(dm.items), dict(dm.stats))
    print("unexplained bytes", sum(n for _, n in dm.unexplained), "runs", len(dm.unexplained))


if __name__ == "__main__":
    main()
