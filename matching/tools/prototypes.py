"""Track B: recover calling convention, parameters and return type of every non-library function.

Usage: python -I matching/tools/prototypes.py [ghidra_aux_dir]
  ghidra_aux_dir (optional): <Work>\\ghaux from run_export_frames.ps1, for Ghidra's parameter type hints.
Needs matching/frames/frames_summary.csv (prologue facts) and, for vtable classes, data_map.py (imported).
Writes matching/prototypes.csv and matching/prototypes.h.

Evidence, all from the original bytes with capstone (Ghidra's guess is only recorded for comparison):
  * callee cleanup: the imm16 of every `ret n` (n > 0 means __stdcall or __thiscall, n bytes of stack args)
  * `this` in ECX: ECX read before any write on some path from the entry (push ecx in the prologue, which
    allocates a local slot, and xor/sub ecx,ecx do not count); EDX likewise for __fastcall
  * caller cleanup: `add esp, n` right after each direct call (the build is unoptimized, so cleanup is
    never deferred or merged); callers that load ECX just before the call
  * stack arguments actually read: [ebp+8+...] operands, their sizes and movsx/movzx signedness, x87 sizes
  * return value: callee side (EAX / ST0 written right before the epilogue) and caller side (EAX / EDX read,
    or ST0 consumed, right after the call)
"""
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tb_common  # noqa: E402
from capstone import x86  # noqa: E402

R = tb_common.R
OUT_CSV = os.path.join(R, "matching", "prototypes.csv")
OUT_H = os.path.join(R, "matching", "prototypes.h")

HASP_LO, HASP_HI = 0x44674B, 0x4494AB     # Aladdin HASP SDK object code (HaspSeed .. last helper), dropped in rebuild

REG_FAMILY = {}
for fam, regs in {"eax": ("eax", "ax", "al", "ah"), "ecx": ("ecx", "cx", "cl", "ch"),
                  "edx": ("edx", "dx", "dl", "dh")}.items():
    for r in regs:
        REG_FAMILY[r] = fam


class Analyzer:
    def __init__(self, aux=None):
        self.im = im = tb_common.Image()
        self.funcs = im.load_functions()
        self.fr = {}
        p = os.path.join(R, "matching", "frames", "frames_summary.csv")
        for row in csv.DictReader(open(p, encoding="utf-8")):
            self.fr[int(row["addr"], 16)] = row
        self.ghidra = {}
        if aux and os.path.exists(os.path.join(aux, "ghidra_protos.tsv")):
            for line in list(open(os.path.join(aux, "ghidra_protos.tsv"), encoding="utf-8"))[1:]:
                p = line.rstrip("\n").split("\t")
                self.ghidra[int(p[0], 16)] = p
        self.callsites = collections.defaultdict(list)
        self.thunk_name = {}
        for f in self.funcs:
            if f.kind == "thunk" and f.insns and f.insns[0].operands:
                op = f.insns[0].operands[0]
                if op.type == x86.X86_OP_MEM and (op.mem.disp & 0xFFFFFFFF) in im.iat:
                    self.thunk_name[f.addr] = im.iat[op.mem.disp & 0xFFFFFFFF][1]

    # ------------------------------------------------------------------ classification
    def classify(self):
        for i, f in enumerate(self.funcs):
            if f.kind != "app":
                continue
            if HASP_LO <= f.addr < HASP_HI:
                f.kind = "lib_hasp"
                continue
            row = self.fr.get(f.addr, {})
            if row.get("frame_kind") != "ebp" and f.insns:
                # a continuation chunk (code after a catch block, a loop body split off by analysis):
                # it uses EBP-relative locals without setting up EBP
                uses_ebp = any("ebp" in ins.op_str for ins in f.insns[:6])
                if uses_ebp:
                    f.kind = "fragment"

    # ------------------------------------------------------------------ helpers
    @staticmethod
    def regs_rw(ins):
        try:
            rd, wr = ins.regs_access()
        except Exception:
            return set(), set()
        cs = ins._cs
        return {REG_FAMILY.get(cs.reg_name(r), "") for r in rd} - {""}, \
               {REG_FAMILY.get(cs.reg_name(r), "") for r in wr} - {""}

    def succ_map(self, f):
        idx = {ins.address: k for k, ins in enumerate(f.insns)}
        succ = {}
        for k, ins in enumerate(f.insns):
            s = []
            m = ins.mnemonic
            nxt = ins.address + ins.size
            if m in ("ret", "int3", "hlt"):
                pass
            elif m == "jmp":
                op = ins.operands[0]
                if op.type == x86.X86_OP_IMM and (op.imm & 0xFFFFFFFF) in idx:
                    s.append(op.imm & 0xFFFFFFFF)
            elif m.startswith("j") or m.startswith("loop"):
                op = ins.operands[0]
                if op.type == x86.X86_OP_IMM and (op.imm & 0xFFFFFFFF) in idx:
                    s.append(op.imm & 0xFFFFFFFF)
                if nxt in idx:
                    s.append(nxt)
            else:
                if nxt in idx:
                    s.append(nxt)
            succ[ins.address] = s
        return idx, succ

    def reg_live_in(self, f, fam):
        """True if register family `fam` is read before written on some path from the entry."""
        if not f.insns:
            return False
        idx, succ = self.succ_map(f)
        seen = set()
        work = [f.insns[0].address]
        prologue = True
        first = f.insns[0].address
        while work:
            a = work.pop()
            while a is not None and a not in seen:
                seen.add(a)
                ins = f.insns[idx[a]]
                m = ins.mnemonic
                if m == "call":
                    break                      # calls clobber eax/ecx/edx
                if m in ("xor", "sub") and ins.op_str in ("%s, %s" % (fam, fam),):
                    break
                rd, wr = self.regs_rw(ins)
                if m == "push" and ins.op_str == fam and fam == "ecx" and \
                        a - first <= 12 and all(i.mnemonic in ("push", "mov") for i in f.insns[:idx[a]]):
                    # push ecx directly in the prologue reserves a 4-byte local slot
                    rd = rd - {"ecx"}
                if fam in rd:
                    return True
                if fam in wr:
                    break
                s = succ.get(a, [])
                if not s:
                    break
                for x in s[1:]:
                    work.append(x)
                a = s[0]
        return False

    def stack_args(self, f, kind):
        """{offset_from_first_arg: (size, signed, fp, lea)} for [ebp+8+..] accesses (ebp frames only)."""
        acc = {}
        if kind != "ebp":
            return acc
        for ins in f.insns:
            for op in ins.operands:
                if op.type != x86.X86_OP_MEM or op.mem.base != x86.X86_REG_EBP or op.mem.index:
                    continue
                d = op.mem.disp
                if d < 8:
                    continue
                o = d - 8
                m = ins.mnemonic
                sz = op.size
                fp = m.startswith("f") and not m.startswith("fi") and m not in ("fnstsw", "fstsw", "fnstcw", "fldcw")
                signed = None
                if m.startswith("movsx"):
                    signed = True
                elif m.startswith("movzx"):
                    signed = False
                lea = m == "lea"
                prev = acc.get(o)
                if prev is None or (not lea and (prev[3] or sz < prev[0])):
                    acc[o] = (sz if not lea else 4, signed if prev is None or signed is not None else prev[1], fp, lea)
                elif signed is not None and prev[1] is None:
                    acc[o] = (prev[0], signed, prev[2] or fp, prev[3])
                elif fp and not prev[2]:
                    acc[o] = (prev[0], prev[1], True, prev[3])
        return acc

    def scan_callsites(self):
        for f in self.funcs:
            ins = f.insns
            for k, x in enumerate(ins):
                if x.mnemonic != "call" or x.operands[0].type != x86.X86_OP_IMM:
                    continue
                tgt = x.operands[0].imm & 0xFFFFFFFF
                if tgt not in self.im.fmap:
                    continue
                # cleanup
                clean = 0
                if k + 1 < len(ins) and ins[k + 1].mnemonic == "add" and ins[k + 1].op_str.startswith("esp, "):
                    clean = ins[k + 1].operands[1].imm
                elif k + 1 < len(ins) and ins[k + 1].mnemonic == "pop" and ins[k + 1].op_str == "ecx":
                    clean = 4
                    if k + 2 < len(ins) and ins[k + 2].mnemonic == "pop" and ins[k + 2].op_str == "ecx":
                        clean = 8
                # ecx loaded right before the call, after the argument pushes
                ecx_set = False
                pushes = 0
                j = k - 1
                while j >= 0 and k - j <= 40:
                    y = ins[j]
                    if y.mnemonic in ("call", "ret", "jmp") or y.mnemonic.startswith("j"):
                        break
                    rd, wr = self.regs_rw(y)
                    if "ecx" in wr and y.mnemonic in ("mov", "lea") and y.op_str.startswith("ecx,") and pushes == 0:
                        ecx_set = True
                    if y.mnemonic == "push":
                        pushes += 1
                    j -= 1
                # return value use
                eax_used = edx_used = st0 = False
                j = k + 1
                if clean:
                    j += 1 if ins[k + 1].mnemonic == "add" else (2 if clean == 8 else 1)
                eax_def = edx_def = False
                steps = 0
                while j < len(ins) and steps < 10:
                    y = ins[j]
                    m = y.mnemonic
                    if m.startswith("f"):
                        if not st0 and not (m.startswith("fld") or m.startswith("fild") or m in ("fnstsw", "fstsw")):
                            st0 = True
                        break
                    if m in ("call", "ret", "jmp") or m.startswith("j"):
                        break
                    rd, wr = self.regs_rw(y)
                    if m in ("xor", "sub") and y.op_str in ("eax, eax", "edx, edx"):
                        rd = rd - {y.op_str[:3]}
                    if "eax" in rd and not eax_def:
                        eax_used = True
                    if "edx" in rd and not edx_def and eax_used:
                        edx_used = True
                    if "eax" in wr:
                        eax_def = True
                    if "edx" in wr:
                        edx_def = True
                    if eax_def and edx_def:
                        break
                    j += 1
                    steps += 1
                self.callsites[tgt].append(dict(caller=f, at=x.address, clean=clean, ecx=ecx_set, pushes=pushes,
                                                eax=eax_used, edx=edx_used, st0=st0))

    def callee_return(self, f):
        """('eax'|'st0'|'none'|'call'|'?', detail): what is written right before the epilogue."""
        idx, succ = self.succ_map(f)
        preds = collections.defaultdict(list)
        for a, s in succ.items():
            for t in s:
                preds[t].append(a)
        epi_ops = ("pop", "leave", "ret")
        results = set()
        detail = ""
        for k, ins in enumerate(f.insns):
            if ins.mnemonic != "ret":
                continue
            # walk back over the epilogue; e = index of its first instruction
            e = k
            while e - 1 >= 0:
                y = f.insns[e - 1]
                if y.mnemonic in epi_ops or (y.mnemonic == "mov" and (y.op_str in ("esp, ebp",) or
                                                                       y.op_str.startswith("dword ptr fs:") or
                                                                       re.match(r"ecx, dword ptr \[ebp - (0xc|12)\]$", y.op_str))):
                    e -= 1
                    # a jump target is the start of the shared epilogue
                    if e > 0 and any(p != f.insns[e - 1].address for p in preds.get(y.address, [])):
                        break
                    continue
                break
            cands = []
            for p in preds.get(f.insns[e].address, []):
                pi = idx[p]
                y = f.insns[pi]
                if y.mnemonic == "jmp" and pi > 0:
                    cands.append(f.insns[pi - 1])
                elif y.mnemonic.startswith("j") or y.mnemonic.startswith("loop"):
                    continue   # conditional branch straight to the epilogue: says nothing about eax
                else:
                    cands.append(y)
            if not cands and e > 0:
                cands = [f.insns[e - 1]]
            for y in cands:
                if y.mnemonic == "add" and y.op_str.startswith("esp, ") and idx[y.address] > 0:
                    y = f.insns[idx[y.address] - 1]     # caller cleanup after a call: look at the call
                m = y.mnemonic
                rd, wr = self.regs_rw(y)
                if m.startswith("fld") or m.startswith("fild") or (m.startswith("f") and m not in ("fstp", "fst", "fistp", "fist")
                                                                   and not m.startswith("fn")):
                    results.add("st0")
                    detail = "%s %s" % (m, y.op_str)
                elif m == "call":
                    results.add("call")
                elif "eax" in wr:
                    results.add("eax")
                    detail = detail or "%s %s" % (m, y.op_str)
                    if re.match(r"eax, dword ptr \[ebp \+ 8\]$", y.op_str):
                        results.add("sret?")
                else:
                    results.add("none")
        return results, detail

    def fp_load_size(self, f):
        for ins in reversed(f.insns):
            if ins.mnemonic.startswith("fld") and ins.operands and ins.operands[0].type == x86.X86_OP_MEM:
                return ins.operands[0].size
        return 8

    # ------------------------------------------------------------------ main analysis
    def analyze(self):
        self.classify()
        # a continuation fragment belongs to the preceding function: analyze returns over both
        prev = None
        self.frag_of = {}
        for f in self.funcs:
            if f.kind == "fragment" and prev is not None:
                body = {i.address: i for i in self.im._disasm(prev.addr, f.end)}
                body.update({i.address: i for i in f.insns})
                prev.insns = [body[k] for k in sorted(body)]      # parent + fragment as one body
                self.frag_of[f.addr] = prev.addr
            elif f.kind in ("app", "lib_hasp"):
                prev = f
        # bodies with catch blocks continue after the Catch@ funclets: re-disassemble each function up to the
        # next real function (funclets and fragments are skipped over)
        real = [f for f in self.funcs if f.kind not in ("funclet", "fragment")]
        for k, f in enumerate(real):
            if f.kind not in ("app", "lib_hasp"):
                continue
            lim = real[k + 1].addr if k + 1 < len(real) else self.im.secs[".text"][1]
            if lim != f.end:
                body = {i.address: i for i in self.im._disasm(f.addr, lim)}
                body.update({i.address: i for i in f.insns})
                f.insns = [body[a] for a in sorted(body)]
        self.scan_callsites()
        out = []
        for f in self.funcs:
            if f.kind in ("thunk", "funclet", "lib"):
                continue
            out.append(self.analyze_one(f))
        self.rows = out
        return out

    def analyze_one(self, f):
        row = self.fr.get(f.addr, {})
        fk = row.get("frame_kind", "?")
        rets = sorted({(i.operands[0].imm if i.operands else 0) for i in f.insns if i.mnemonic == "ret"})
        purge = max(rets) if rets else None
        ecx_in = self.reg_live_in(f, "ecx")
        edx_in = self.reg_live_in(f, "edx")
        cs = self.callsites.get(f.addr, [])
        cleans = collections.Counter(c["clean"] for c in cs)
        ecx_callers = sum(1 for c in cs if c["ecx"])
        acc = self.stack_args(f, fk)
        max_acc = max((o + a[0] for o, a in acc.items()), default=0)
        max_acc = (max_acc + 3) & ~3
        ev = []
        conf = "high"
        if f.kind == "fragment":
            return dict(f=f, conv="fragment", nbytes=0, params=[], ret="", rettype="", conf="", ev="continuation chunk of"
                        " %08x (no prologue; uses its EBP frame; code after a catch block)" % self.frag_of.get(f.addr, 0),
                        cls="", ctor="")
        if rets:
            ev.append("ret " + "/".join(str(r) for r in rets))
        else:
            ev.append("no ret (tail jump/noreturn)")
            conf = "low"
        if len(rets) > 1:
            conf = "low"
            ev.append("CONFLICT: several ret sizes")
        if purge:
            conv = "__thiscall" if (ecx_in or ecx_callers) else "__stdcall"
            nbytes = purge
            if ecx_in:
                ev.append("ecx live-in")
            if ecx_callers:
                ev.append("%d/%d callers load ecx" % (ecx_callers, len(cs)))
            if not ecx_in and ecx_callers and ecx_callers < len(cs):
                conf = "medium"
            if conv == "__stdcall" and edx_in:
                ev.append("edx live-in?")
                conf = "medium"
        else:
            if ecx_in and edx_in:
                conv = "__fastcall"
                ev.append("ecx+edx live-in")
                conf = "medium"
            elif ecx_in:
                conv = "__thiscall"
                ev.append("ecx live-in")
            else:
                conv = "__cdecl"
            if conv == "__thiscall" and cleans and any(k > 0 for k in cleans):
                # thiscall with caller cleanup = variadic member (this pushed?) or a misread
                ev.append("callers clean %s" % dict(cleans))
                conf = "low"
            if conv in ("__cdecl", "__fastcall"):
                if cs:
                    vals = [k for k in cleans]
                    nb = cleans.most_common(1)[0][0]
                    if len(vals) > 1:
                        ev.append("caller cleanups %s" % dict(cleans))
                        # variadic if accesses beyond the smallest cleanup are via a va_list (lea)
                        lea_va = any(a[3] for a in acc.values())
                        nb = min(vals)
                        if lea_va:
                            ev.append("variadic (lea of an argument)")
                        conf = "medium"
                    else:
                        ev.append("caller cleanup %d x%d" % (nb, len(cs)))
                    nbytes = nb
                else:
                    nbytes = max_acc
                    ev.append("no direct callers: args from accesses")
                    conf = "medium" if fk == "ebp" else "low"
            else:
                nbytes = 0
        if max_acc > nbytes and conv != "fragment":
            if not any(a[3] for o, a in acc.items() if o >= nbytes):
                ev.append("CONFLICT: reads arg bytes up to %d > %d" % (max_acc, nbytes))
                conf = "low"
            else:
                ev.append("varargs beyond %d" % nbytes)
        if fk != "ebp" and conv == "__cdecl" and not cs:
            conf = "low"
        # parameters
        params = self.build_params(f, conv, nbytes, acc)
        # return
        cr, detail = self.callee_return(f)
        uses = sum(1 for c in cs if c["eax"])
        edx_uses = sum(1 for c in cs if c["edx"])
        st0_uses = sum(1 for c in cs if c["st0"])
        name = f.full
        cls = name.split("::")[0] if "::" in name else ""
        meth = name.split("::")[-1]
        ctor = ""
        if cls and meth == cls:
            ctor = "ctor"
        elif cls and meth == "~" + cls:
            ctor = "dtor"
        if "st0" in cr or st0_uses:
            sz = self.fp_load_size(f)
            ret, rettype = "st0", "f64" if sz == 8 else ("f32" if sz == 4 else "long double")
        elif "eax" in cr and "none" not in cr:
            if edx_uses and edx_uses * 2 < max(uses, 1):
                ev.append("%d caller(s) read edx (ignored: minority)" % edx_uses)
                edx_uses = 0
            ret, rettype = ("8", "wd_u64") if edx_uses else ("4", "s32")
            dst = detail.split(" ", 1)[1].split(",")[0] if " " in detail else ""
            if dst == "ax" and not edx_uses:
                rettype = "s16"
                ev.append("returns ax")
            elif dst == "al" and not edx_uses:
                rettype = "u8"
                ev.append("returns al")
            if "sret?" in cr:
                rettype = "sret"
                ev.append("returns [ebp+8] (hidden result pointer?)")
        elif "eax" in cr and "none" in cr:
            ret, rettype = "4", "s32"
            ev.append("eax set on some return paths only")
            conf = "low" if conf == "high" else conf
        elif "call" in cr and "eax" not in cr and "none" not in cr:
            ret, rettype = ("4", "s32") if uses else ("0", "void")
            ev.append("ends with a call: return from callers' use (%d/%d)" % (uses, len(cs)))
            if not cs:
                ret, rettype = "0", "void"
                ev.append("assumed void (no direct callers)")
                conf = "medium" if conf == "high" else conf
        else:
            ret, rettype = "0", "void"
        if uses and ret == "0":
            ev.append("CONFLICT: %d caller(s) read eax after the call" % uses)
            conf = "low" if conf != "low" else conf
        if ctor:
            ev.append("%s (returns this in eax)" % ctor if ret == "4" and ctor == "ctor" else ctor)
            if ctor == "ctor":
                rettype, ret = "void", "4(this)"
        ev.append("%d direct callers" % len(cs))
        gh = self.ghidra.get(f.addr)
        if gh:
            ev.append("ghidra %s purge %s" % (gh[2], gh[3]))
        if not cls and conv == "__thiscall":
            cls = self.vt_class.get(f.addr, "")
            if cls:
                ev.append("class from vtable")
        return dict(f=f, conv=conv, nbytes=nbytes, params=params, ret=ret, rettype=rettype, conf=conf,
                    ev="; ".join(ev), cls=cls, ctor=ctor)

    def ghidra_param_types(self, f):
        """stack offset (from first arg) -> ghidra type name."""
        out = {}
        gh = self.ghidra.get(f.addr)
        if not gh or len(gh) < 8 or not gh[7]:
            return out
        for p in gh[7].split("; "):
            parts = p.split(":")
            if len(parts) < 5:
                continue
            m = re.search(r"Stack\[0x([0-9a-f]+)\]", ":".join(parts[4:]))
            if m:
                out[int(m.group(1), 16) - 4] = parts[2]
        return out

    def build_params(self, f, conv, nbytes, acc):
        gt = self.ghidra_param_types(f)
        params = []
        o = 0
        while o < nbytes:
            a = acc.get(o)
            g = gt.get(o, "")
            if a and a[2] and a[0] == 8 and o + 8 <= nbytes:
                params.append((o, 8, "f64", g))
                o += 8
                continue
            if a and a[2] and a[0] == 4:
                params.append((o, 4, "f32", g))
            elif a and a[0] == 1:
                params.append((o, 4, "s8" if a[1] else "u8", g))
            elif a and a[0] == 2:
                params.append((o, 4, "s16" if a[1] is not False else "u16", g))
            elif self.cstring_byval(f, o):
                params.append((o, 4, "L_CString", "CString (by value)"))
            elif "*" in g or g.startswith("LP") or g.startswith("P"):
                params.append((o, 4, "ptr", g))
            elif a is None:
                params.append((o, 4, "u32", "unused"))
            else:
                params.append((o, 4, "s32", g))
            o += 4
        return params

    def cstring_byval(self, f, o):
        """`lea ecx, [ebp+8+o]` followed by a call to CString::~CString: a CString passed by value."""
        want = "ecx, [ebp + %s]" % (("0x%x" % (8 + o)) if 8 + o > 9 else str(8 + o))
        for k, ins in enumerate(f.insns[:-1]):
            if ins.mnemonic == "lea" and ins.op_str == want:
                nx = f.insns[k + 1]
                if nx.mnemonic == "call" and nx.operands[0].type == x86.X86_OP_IMM:
                    n = self.thunk_name.get(nx.operands[0].imm & 0xFFFFFFFF, "")
                    if n == "??1CString@@QAE@XZ" or "~CString" in n:
                        return True
        return False

    # ------------------------------------------------------------------ vtable classes
    def load_vtables(self, aux):
        self.vt_class = {}
        self.vt_slots = collections.defaultdict(list)
        try:
            import data_map
            dm = data_map.DataMap(aux)
            dm.im, dm.funcs = self.im, self.funcs
            dm.load_names()
            dm.load_ghidra()
            dm.scan_code()
            dm.layer_imports()
            dm.layer_eh()
            dm.layer_mfc()
            dm.layer_vtables()
            for s, (cls, slots, how) in dm.vtables.items():
                for k, p in enumerate(slots):
                    self.vt_slots[p].append((s, k, cls))
                    if cls and p not in self.vt_class:
                        f = self.im.fmap.get(p)
                        if f and "::" not in f.full:
                            self.vt_class[p] = cls
        except Exception as e:  # vtable classes are optional evidence
            print("vtable load failed:", e)

    # ------------------------------------------------------------------ output
    def ident(self, name, addr, used):
        n = name
        if "::" in n:
            cls, meth = n.rsplit("::", 1)
            if meth == cls.split("::")[-1]:
                meth = "ctor"
            elif meth == "~" + cls.split("::")[-1]:
                meth = "dtor"
            n = cls.replace("::", "_") + "__" + meth
        n = re.sub(r"[^A-Za-z0-9_]", "_", n)
        if n[0].isdigit() or n in ("operator", "new", "delete", "this", "class", "default"):
            n = "fn_" + n
        if n in used:
            n = "%s_%06x" % (n, addr & 0xFFFFFF)
        used.add(n)
        return n

    def ctype(self, t):
        return {"ptr": "void*", "L_CString": "L_CString"}.get(t, t)

    def write(self):
        with open(OUT_CSV, "w", newline="", encoding="utf-8") as fh:
            w = csv.writer(fh)
            w.writerow(["addr", "name", "kind", "class", "convention", "params", "param_bytes", "ret_bytes", "ret_type",
                        "confidence", "evidence", "frame_kind", "eh", "sub_esp"])
            for r in self.rows:
                f = r["f"]
                fr = self.fr.get(f.addr, {})
                ps = []
                if r["conv"] in ("__thiscall",):
                    ps.append("this@ecx")
                for o, sz, t, g in r["params"]:
                    ps.append("%s@+%x%s" % (t, o + 8, ("(" + g + ")") if g and g != "unused" else ("(unused)" if g else "")))
                w.writerow(["%08x" % f.addr, f.full, f.kind, r["cls"], r["conv"], "; ".join(ps), r["nbytes"],
                            r["ret"], r["rettype"], r["conf"], r["ev"], fr.get("frame_kind", ""), fr.get("eh", ""),
                            fr.get("sub_esp", "")])
        self.write_h()

    def write_h(self):
        used = set()
        classes = set()
        lines = []
        groups = (("app", "Application code"), ("lib_hasp", "Aladdin HASP SDK object code (0x44674b-0x4494ab), dropped in the rebuild"))
        for kind, title in groups:
            lines.append("")
            lines.append("// " + "=" * 100)
            lines.append("// " + title)
            lines.append("// " + "=" * 100)
            for r in self.rows:
                f = r["f"]
                if f.kind != kind:
                    continue
                cls = r["cls"]
                conv = r["conv"]
                args = []
                if conv == "__thiscall":
                    if cls:
                        sname = "L_" + re.sub(r"\W", "_", cls)
                        classes.add(sname)
                        args.append("%s* self" % sname)
                    else:
                        args.append("void* self")
                for k, (o, sz, t, g) in enumerate(r["params"]):
                    ct = self.ctype(t)
                    if ct == "L_CString":
                        classes.add("L_CString")
                    args.append("%s a%d" % (ct, k + 1))
                if not args:
                    args = ["void"]
                rt = {"s32": "s32", "s16": "s16", "u8": "u8", "wd_u64": "wd_u64", "f64": "f64", "f32": "f32", "void": "void", "sret": "void*",
                      "long double": "long double"}.get(r["rettype"], "s32")
                macro = {"__thiscall": "WD_THISCALL", "__stdcall": "WD_STDCALL", "__cdecl": "WD_CDECL",
                         "__fastcall": "WD_FASTCALL"}[conv]
                nm = self.ident(f.full, f.addr, used)
                variadic = "variadic" in r["ev"]
                argstr = ", ".join(args) + (", ..." if variadic and args != ["void"] else "")
                lines.append("%s %s %s(%s);  // %08x %s [%s] returns %s; %s" % (
                    rt, macro, nm, argstr, f.addr, f.full, r["conf"], r["ret"], r["ev"][:160]))
        hdr = [
            "// Prototypes of windas.exe.bak's own functions (Track B, generated by matching/tools/prototypes.py).",
            "// One declaration per function, in address order. Calling convention, stack-argument bytes and return",
            "// kind come from the original bytes (ret imm16, ECX/EDX live-in, callers' add esp / ECX loads, EAX/ST0 use;",
            "// see prototypes.csv for the evidence per function). Parameter TYPES are only as good as their access",
            "// size: s8/u8/s16/u16 = read with movsx/movzx of that width, f32/f64 = x87 operand size, void* = Ghidra",
            "// typed it as a pointer, u32 = never read, s32 = read as a 4-byte value. Names: Class__Method / Class__ctor.",
            "// __thiscall functions are written as free functions with an explicit `self` (in the VC6 rebuild they",
            "// become members of the class). [high|medium|low] = confidence. EH funclets, import thunks, CRT/MFC",
            "// static-library code (>= 0x449c74) and continuation fragments are not declared (see prototypes.csv).",
            "#pragma once",
            '#include "../layouts/layout_common.h"',
            "",
            "typedef std::uint64_t wd_u64;  // __int64 in VC6",
            "",
            "#if defined(_MSC_VER) && _MSC_VER >= 1400",
            "#define WD_THISCALL __thiscall",
            "#define WD_STDCALL __stdcall",
            "#define WD_CDECL __cdecl",
            "#define WD_FASTCALL __fastcall",
            "#elif defined(_MSC_VER)",
            "#define WD_THISCALL  /* VC6: declare as a member function instead */",
            "#define WD_STDCALL __stdcall",
            "#define WD_CDECL __cdecl",
            "#define WD_FASTCALL __fastcall",
            "#elif defined(__GNUC__) && defined(__i386__)",
            "#define WD_THISCALL __attribute__((thiscall))",
            "#define WD_STDCALL __attribute__((stdcall))",
            "#define WD_CDECL __attribute__((cdecl))",
            "#define WD_FASTCALL __attribute__((fastcall))",
            "#else  /* 64-bit host: syntax check only */",
            "#define WD_THISCALL",
            "#define WD_STDCALL",
            "#define WD_CDECL",
            "#define WD_FASTCALL",
            "#endif",
            "",
            "// Opaque class types (layouts/*.h define some of them with their exact layout).",
        ]
        for c in sorted(classes):
            hdr.append("struct %s;" % c)
        hdr.append("")
        hdr.append("namespace windas_orig {")
        lines.append("")
        lines.append("}  // namespace windas_orig")
        open(OUT_H, "w", encoding="utf-8").write("\n".join(hdr + lines) + "\n")


def main():
    aux = sys.argv[1] if len(sys.argv) > 1 else None
    a = Analyzer(aux)
    a.vt_class = {}
    a.load_vtables(aux)
    a.analyze()
    a.write()
    c = collections.Counter((r["f"].kind, r["conv"]) for r in a.rows)
    print(sorted(c.items()))
    print(collections.Counter((r["f"].kind, r["conf"]) for r in a.rows))


if __name__ == "__main__":
    main()
