"""Recover MFC42 message maps, vtables, constructors and dialog IDs from windas.exe.

Usage:
  python -I tools/msgmaps.py original/windas/windas.exe.bak [decomp_dir] [mfc42.exports]

decomp_dir defaults to decomp/ (needs functions.csv and raw/*.c for constructor/IDD lookup).
mfc42.exports is Ghidra's ordinal table (Ghidra/Features/Base/data/symbols/win32/mfc42.exports);
without it MFC imports print as ordinals.

Method (all from the binary, nothing guessed by name):
  * AFX_MSGMAP_ENTRY arrays: runs of 24-byte records {nMessage, nCode, nID, nLastID, nSig, pfn}
    in .rdata/.data with pfn in .text and small nSig, closed by an all-zero record.
  * AFX_MSGMAP {pfnGetBaseMap, lpEntries}: a dword pair whose second dword is an entry-array start
    and whose first dword is a .text function.  pfnGetBaseMap is decoded: `mov eax,[IAT]` -> an
    imported ?messageMap@CXxx (base is an MFC class), `mov eax, imm` -> another local map.
  * GetMessageMap virtual: a `.text` function `mov eax, <msgmap>; ret`.
  * vtables: immediates stored with `mov dword ptr [reg], imm32` (C7 /0, mod=00) that point into
    .rdata; the vtable holding the GetMessageMap pointer is the nearest such start below it.
  * Slot 0 of each vtable is GetRuntimeClass: `mov eax, <CRuntimeClass>; ret` gives the class name
    when the class is DECLARE_DYNAMIC/DYNCREATE, or a thunk to the MFC base's GetRuntimeClass.
  * Constructors: functions that store the vtable and call an MFC base constructor; the IDD is the
    literal argument of CDialog::CDialog / CFormView::CFormView in Ghidra's decompiled C.
"""
import csv
import os
import re
import struct
import sys
import xml.etree.ElementTree as ET

import capstone
import pefile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rsrc_dump  # noqa: E402

WM = {0x0001: "WM_CREATE", 0x0002: "WM_DESTROY", 0x0003: "WM_MOVE", 0x0005: "WM_SIZE",
      0x0006: "WM_ACTIVATE", 0x0007: "WM_SETFOCUS", 0x0008: "WM_KILLFOCUS", 0x000F: "WM_PAINT",
      0x0010: "WM_CLOSE", 0x0014: "WM_ERASEBKGND", 0x0018: "WM_SHOWWINDOW", 0x0019: "WM_CTLCOLOR",
      0x0020: "WM_SETCURSOR", 0x002B: "WM_DRAWITEM", 0x002C: "WM_MEASUREITEM", 0x004E: "WM_NOTIFY",
      0x0100: "WM_KEYDOWN", 0x0101: "WM_KEYUP", 0x0102: "WM_CHAR", 0x0110: "WM_INITDIALOG",
      0x0111: "WM_COMMAND", 0x0112: "WM_SYSCOMMAND", 0x0113: "WM_TIMER", 0x0114: "WM_HSCROLL",
      0x0115: "WM_VSCROLL", 0x0200: "WM_MOUSEMOVE", 0x0201: "WM_LBUTTONDOWN", 0x0202: "WM_LBUTTONUP",
      0x0203: "WM_LBUTTONDBLCLK", 0x0204: "WM_RBUTTONDOWN", 0x0205: "WM_RBUTTONUP",
      0x0118: "WM_SYSTIMER?", 0x0016: "WM_ENDSESSION", 0x0053: "WM_HELP", 0x0464: "WM_USER+0x64", 0x0011: "WM_QUERYENDSESSION"}
# WM_COMMAND notification codes (meaning depends on the control class)
NCODE = {0: "BN_CLICKED/menu", 1: "LBN_SELCHANGE/CBN_SELCHANGE", 2: "LBN_DBLCLK/CBN_DBLCLK",
         5: "BN_DOUBLECLICKED/LBN_KILLFOCUS", 0x300: "EN_CHANGE", 0x100: "EN_SETFOCUS",
         0x200: "EN_KILLFOCUS", 0xFFFFFFFF: "UPDATE_COMMAND_UI"}


CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


# MFC 4.2 AfxSig values seen here; each checked against its message (WM_CTLCOLOR=hDWw, WM_HSCROLL=vwwW,
# WM_HELP=bHELPINFO, ON_UPDATE_COMMAND_UI=cmdui, WM_CREATE=is ...)
SIG = {4: "hDWw", 9: "is", 10: "lwl(ON_MESSAGE)", 12: "vv", 13: "vw", 16: "vwww", 29: "vwwW",
       42: "bHELPINFO", 44: "cmdui"}


class Bin:
    def __init__(self, path, exports=None):
        self.pe = pefile.PE(path)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.secs = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b"\0").decode()
            self.secs[n] = (self.base + s.VirtualAddress, self.base + s.VirtualAddress + s.Misc_VirtualSize,
                            s.get_data())
        self.ordnames = {}
        if exports and os.path.exists(exports):
            for e in ET.parse(exports).getroot().iter("EXPORT"):
                self.ordnames[int(e.get("ORDINAL"))] = e.get("NAME")
        self.iat = {}
        for d in self.pe.DIRECTORY_ENTRY_IMPORT:
            dll = d.dll.decode()
            for imp in d.imports:
                if imp.name:
                    nm = imp.name.decode()
                elif dll.upper() == "MFC42.DLL":
                    nm = self.ordnames.get(imp.ordinal, f"ord_{imp.ordinal}")
                else:
                    nm = f"ord_{imp.ordinal}"
                self.iat[imp.address] = (dll, nm)

    def sec(self, va):
        for n, (lo, hi, _) in self.secs.items():
            if lo <= va < hi:
                return n
        return None

    def read(self, va, n):
        for lo, hi, data in self.secs.values():
            if lo <= va < hi:
                o = va - lo
                return data[o:o + n]
        return b""

    def u32(self, va):
        b = self.read(va, 4)
        return struct.unpack("<I", b)[0] if len(b) == 4 else None

    def in_text(self, va):
        return self.sec(va) == ".text"

    def thunk_target(self, va):
        """If va is `jmp dword ptr [IAT]`, return the import name."""
        b = self.read(va, 6)
        if b[:2] == b"\xff\x25":
            return self.iat.get(struct.unpack("<I", b[2:])[0], (None, None))[1]
        return None

    def ret_imm(self, va):
        """Tiny accessor function (with or without a /Od stack frame):
        `mov eax, imm32 ... ret` -> imm32;  `mov eax, [IAT] ... ret` -> ('iat', import name)."""
        val = None
        for ins in CS.disasm(self.read(va, 32), va):
            if ins.mnemonic == "mov" and ins.op_str.startswith("eax, "):
                src = ins.op_str[5:]
                m = re.fullmatch(r"dword ptr \[(0x[0-9a-f]+)\]", src)
                if m:
                    a = int(m.group(1), 16)
                    val = ("iat", self.iat[a][1]) if a in self.iat else ("mem", a)
                elif re.fullmatch(r"0x[0-9a-f]+", src):
                    val = int(src, 16)
                else:
                    return None
            elif ins.mnemonic == "ret":
                return val
            elif ins.mnemonic in ("push", "pop") or (ins.mnemonic == "mov" and (
                    ins.op_str in ("ebp, esp", "esp, ebp") or ins.op_str.startswith("dword ptr [ebp - "))):
                continue
            else:
                return None
        return None


def demangle_simple(n):
    """?messageMap@CView@@1UAFX_MSGMAP@@B -> CView::messageMap ; ?Foo@CBar@@... -> CBar::Foo."""
    if not n or not n.startswith("?"):
        return n
    m = re.match(r"\?(\?[0-9A-Z_]|[^@]+)@([^@]+)@@", n)
    if not m:
        return n
    fn, cls = m.groups()
    fn = {"?0": cls, "?1": "~" + cls}.get(fn, fn)
    return f"{cls}::{fn}"


def find_entry_arrays(b):
    arrays = {}
    for sname in (".rdata", ".data"):
        lo, hi, data = b.secs[sname]
        o = 0
        while o + 24 <= len(data):
            start = o
            ents = []
            while o + 24 <= len(data):
                rec = struct.unpack_from("<6I", data, o)
                if rec == (0,) * 6:
                    break
                msg, code, nid, last, sig, pfn = rec
                if not (b.in_text(pfn) and sig < 0x80 and msg <= 0xFFFF and nid <= 0xFFFF and last <= 0xFFFF):
                    ents = None
                    break
                ents.append(rec)
                o += 24
            if ents:
                arrays[lo + start] = ents
                o += 24
            else:
                o = start + 4
    return arrays


def find_msgmaps(b, arrays):
    maps = {}
    for sname in (".rdata", ".data"):
        lo, hi, data = b.secs[sname]
        for o in range(0, len(data) - 8, 4):
            f, e = struct.unpack_from("<II", data, o)
            if e in arrays and b.in_text(f):
                base = b.ret_imm(f)
                maps[lo + o] = {"getbase": f, "entries": e, "base": base}
    return maps


def find_ret_imm_funcs(b, targets, funcs):
    """Accessor functions returning one of targets (`mov eax, imm; ret`) -> {imm: [func]}."""
    lo, hi, data = b.secs[".text"]
    out = {}
    for m in re.finditer(rb"\xb8(....)", data, re.S):
        imm = struct.unpack("<I", m.group(1))[0]
        if imm in targets:
            f = func_of(funcs, lo + m.start())
            if f is not None and b.ret_imm(f) == imm and f not in out.get(imm, []):
                out.setdefault(imm, []).append(f)
    return out


def find_vtable_stores(b):
    """mov dword ptr [reg], imm32 with imm in .rdata -> {vtable: [store address]}."""
    lo, hi, data = b.secs[".text"]
    out = {}
    for m in re.finditer(rb"\xc7([\x00-\x03\x06\x07])(....)", data, re.S):
        imm = struct.unpack("<I", m.group(2))[0]
        if b.sec(imm) == ".rdata":
            # the vtable's first slot must be code
            s0 = b.u32(imm)
            if s0 and b.in_text(s0):
                out.setdefault(imm, []).append(lo + m.start())
    return out


def load_functions(decomp):
    funcs = []
    p = os.path.join(decomp, "functions.csv")
    if not os.path.exists(p):
        return funcs
    with open(p, newline="") as f:
        for r in csv.DictReader(f):
            funcs.append((int(r["address"], 16), int(r["size"]), r["name"]))
    funcs.sort()
    return funcs


def func_of(funcs, va):
    import bisect
    i = bisect.bisect_right(funcs, (va, 1 << 40, "")) - 1
    if i >= 0 and funcs[i][0] <= va < funcs[i][0] + max(funcs[i][1], 1):
        return funcs[i][0]
    return None


def decomp_text(decomp, fva):
    d = os.path.join(decomp, "raw")
    if not os.path.isdir(d):
        return ""
    pre = f"{fva:08x}_"
    for n in os.listdir(d):
        if n.startswith(pre):
            with open(os.path.join(d, n), encoding="utf-8", errors="replace") as f:
                return f.read()
    return ""


BASE_CTOR_RE = re.compile(
    r"(CDialog|CFormView|CFrameWnd|CWinApp|CDocument|CView|CPropertyPage|CWnd|CScrollView)::\1\(\s*[^,)]*(?:,\s*([^,)]*))?")


def runtime_class_name(b, rc):
    nameptr = b.u32(rc)
    if nameptr is None:
        return None
    s = b.read(nameptr, 64).split(b"\0")[0]
    try:
        s = s.decode("ascii")
    except UnicodeDecodeError:
        return None
    return s if re.fullmatch(r"C[A-Za-z0-9_]+", s) else None


def analyse(path, decomp, exports):
    b = Bin(path, exports)
    arrays = find_entry_arrays(b)
    maps = find_msgmaps(b, arrays)
    funcs = load_functions(decomp)
    getmm = find_ret_imm_funcs(b, set(maps), funcs)
    vstores = find_vtable_stores(b)
    vtables = sorted(vstores)
    res = rsrc_dump.load(path)

    # pointer locations of each GetMessageMap function in .rdata
    rlo, rhi, rdata = b.secs[".rdata"]
    ptrloc = {}
    for o in range(0, len(rdata) - 3, 4):
        v = struct.unpack_from("<I", rdata, o)[0]
        ptrloc.setdefault(v, []).append(rlo + o)

    import bisect
    classes = []
    for mm, info in sorted(maps.items()):
        c = {"msgmap": mm, **info, "getmm": getmm.get(mm, []), "vtables": []}
        for g in c["getmm"]:
            for loc in ptrloc.get(g, []):
                i = bisect.bisect_right(vtables, loc) - 1
                if i >= 0:
                    vt = vtables[i]
                    c["vtables"].append((vt, (loc - vt) // 4))
        # base class
        base = info["base"]
        if isinstance(base, tuple) and base[0] == "iat":
            c["base_name"] = demangle_simple(base[1]).replace("::messageMap", "")
        elif isinstance(base, int):
            c["base_name"] = f"local map {base:#x}"
        else:
            c["base_name"] = "?"
        # runtime class, ctor, IDD
        c["rtc"] = None
        c["ctors"] = []
        for vt, slot in c["vtables"]:
            s0 = b.u32(vt)
            r = b.ret_imm(s0)
            if isinstance(r, int):
                c["rtc"] = runtime_class_name(b, r) or f"rtc@{r:#x}"
            else:
                t = b.thunk_target(s0)
                if t:
                    c["rtc"] = "(inherits " + demangle_simple(t) + ")"
            for st in vstores.get(vt, []):
                f = func_of(funcs, st)
                if f is None:
                    continue
                txt = decomp_text(decomp, f)
                m = BASE_CTOR_RE.search(txt)
                c["ctors"].append((f, m.group(1) if m else None, m.group(2) if m else None))
        c["idd"] = None
        for f, basecls, arg in c["ctors"]:
            if basecls in ("CDialog", "CFormView") and arg:
                arg = arg.strip()
                try:
                    c["idd"] = int(arg, 0)
                except ValueError:
                    pass
        classes.append(c)
    return b, arrays, maps, classes, res


def find_dialog_ctors(decomp):
    """(func, IDD, vtable) for every decompiled function calling CDialog::CDialog(this, IDD, ...)."""
    out = []
    d = os.path.join(decomp, "raw")
    if not os.path.isdir(d):
        return out
    for n in sorted(os.listdir(d)):
        with open(os.path.join(d, n), encoding="utf-8", errors="replace") as f:
            txt = f.read()
        m = re.search(r"CDialog::CDialog\(\s*\w+\s*,\s*(0x[0-9a-f]+|\d+)", txt)
        if not m:
            continue
        v = re.search(r"\*\(undefined \*\*\*\)\w+ = &PTR_\w*?_([0-9a-f]{8});", txt)
        out.append((int(n.split("_")[0], 16), int(m.group(1), 0), "0x" + v.group(1) if v else "?"))
    return out


def describe_id(res, idx, idd, nid):
    if idd is not None and idd in res["dialogs"]:
        for ctl in res["dialogs"][idd]["controls"]:
            if ctl["id"] == nid:
                return f"{ctl['kind']} \"{rsrc_dump.esc(ctl['text'])}\""
        if nid == 1:
            return "IDOK"
        if nid == 2:
            return "IDCANCEL"
    hits = [h for h in idx.get(nid, []) if h.startswith("menu")]
    if hits:
        return "; ".join(hits)
    if nid in res["strings"]:
        return "string: " + repr(res["strings"][nid].split("\n")[-1])
    return "(no control or menu item with this ID)"


def main():
    path = sys.argv[1]
    decomp = sys.argv[2] if len(sys.argv) > 2 else "decomp"
    exports = sys.argv[3] if len(sys.argv) > 3 else os.path.expanduser(
        "~/tools/ghidra_12.2_PUBLIC/Ghidra/Features/Base/data/symbols/win32/mfc42.exports")
    b, arrays, maps, classes, res = analyse(path, decomp, exports)
    idx = rsrc_dump.id_text_index(res)
    w = sys.stdout.write
    w(f"# message maps in {os.path.basename(path)} (tools/msgmaps.py)\n")
    w(f"# {len(arrays)} entry arrays, {len(maps)} AFX_MSGMAP structs\n\n")
    orphans = set(arrays) - {m["entries"] for m in maps.values()}
    for c in classes:
        vts = ", ".join(f"{vt:#x}(slot {s})" for vt, s in c["vtables"]) or "?"
        gm = ", ".join(f"{g:#x}" for g in c["getmm"]) or "?"
        ctors = ", ".join(f"{f:#x}[{bc}({a})]" if bc else f"{f:#x}" for f, bc, a in c["ctors"]) or "?"
        idd = c["idd"]
        cap = ""
        if idd is not None and idd in res["dialogs"]:
            cap = f" \"{res['dialogs'][idd]['caption']}\""
        w(f"== msgmap {c['msgmap']:#x}  entries {c['entries']:#x}  base {c['base_name']}  "
          f"GetMessageMap {gm}\n")
        w(f"   vtable {vts}  rtc {c['rtc']}  store-sites(ctor/dtor) {ctors}  "
          f"IDD {idd if idd is None else hex(idd)}{cap}\n")
        for msg, code, nid, last, sig, pfn in arrays[c["entries"]]:
            t = b.thunk_target(pfn)
            if t:
                desc_pfn = f" [MFC {demangle_simple(t)}]"
            else:
                desc_pfn = ""
            mname = WM.get(msg, f"msg {msg:#x}")
            if msg == 0x111:
                cn = NCODE.get(code, f"code {code:#x}")
                rng = f"{nid}" if nid == last else f"{nid}..{last}"
                desc = describe_id(res, idx, idd, nid)
                w(f"   WM_COMMAND {cn:28} id {rng:12} sig {SIG.get(sig, sig):6} -> {pfn:#x}{desc_pfn}   {desc}\n")
            elif msg == 0x4E:
                w(f"   WM_NOTIFY  code {code:#x} id {nid}..{last} sig {sig:2} -> {pfn:#x}   "
                  f"{describe_id(res, idx, idd, nid)}\n")
            else:
                w(f"   {mname:39} id {nid:<12} sig {SIG.get(sig, sig):6} -> {pfn:#x}{desc_pfn}\n")
        w("\n")
    # dialog classes that have no message map of their own (they use CDialog's)
    have = {c["idd"] for c in classes}
    w("== CDialog subclasses without their own message map\n")
    for fva, idd, vt in find_dialog_ctors(decomp):
        if idd in have:
            continue
        d = res["dialogs"].get(idd, {})
        w(f"   ctor {fva:#x}  IDD {idd:#x} \"{d.get('caption', '?')}\"  vtable {vt}\n")
    w("\n")
    for o in sorted(orphans):
        w(f"== entry array {o:#x} with no AFX_MSGMAP pointing at it ({len(arrays[o])} entries)\n")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
