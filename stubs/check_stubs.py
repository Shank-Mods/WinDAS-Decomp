"""Check the 32-bit generator DLL stubs against windas.exe and the original DLLs.

Usage: python -I check_stubs.py <stub build dir> <original windas dir>

1. Every DLL import of windas.exe.bak (and windas.exe) from TRANSDLL/QDMGEN32/VTG32 resolves in the stub
   (same ordinal for by-ordinal imports, same name for by-name imports), and the stub exports nothing else.
2. ABI: each stub export pops the same number of argument bytes (`ret N`) as the original DLL's export.
3. Runs test_stubs.exe (all functions once) with WINDAS_STUB_LOG set and compares the log text.
Only reads the original files (pefile + capstone); never runs them.
"""
import os
import subprocess
import sys
import tempfile

import capstone
import pefile

STUBS = {"TRANSDLL.DLL": "TransDll.dll", "QDMGEN32.DLL": "qdmgen32.dll", "VTG32.DLL": "VTG32.DLL"}


def exports(path):
    pe = pefile.PE(path)
    out = {}
    for s in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        out[s.ordinal] = (s.name.decode() if s.name else None, s.address)
    return pe, out


def ret_bytes(pe, rva):
    """Follow a jmp thunk, then return N of the first `ret N` (0 for plain ret)."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.skipdata = True
    img = pe.get_memory_mapped_image()
    base = pe.OPTIONAL_HEADER.ImageBase
    a = base + rva
    first = next(md.disasm(img[a - base:a - base + 16], a))
    if first.mnemonic == "jmp" and first.op_str.startswith("0x"):
        a = int(first.op_str, 16)
    for x in md.disasm(img[a - base:a - base + 0x2000], a):
        if x.mnemonic == "ret":
            return int(x.op_str, 0) if x.op_str else 0
    return None


def imports(exe):
    pe = pefile.PE(exe)
    out = {}
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        d = e.dll.decode().upper()
        if d in STUBS:
            out.setdefault(d, []).extend((i.ordinal, i.name.decode() if i.name else None) for i in e.imports)
    return out


EXPECTED_LOG = [
    "TransDll VG_SelectTransWay(0) -> 0",
    "TransDll VG_SelectSeriConfig(9600, 7, 0, 0, 1) -> 0",
    "TransDll VG_SelectDevice(1, 3) -> 0",
    "TransDll VG_Open() -> 0",
    "TransDll VG2_SetProgram(0, [" + " ".join(f"{i:02X} 00 00 00" for i in range(118)) + "]) -> 0",
    "TransDll VG_ExeBufRAM() -> 0",
    "TransDll VG2_SetExeProgram([" + " ".join(f"{i:02X} 00 00 00" for i in range(118)) + "]) -> 0",
    "TransDll VG_SetPtnSelect(0, [" + " ".join("01 00 00 00" if i in (13, 14, 15) else "00 00 00 00" for i in range(18)) + "]) -> 0",
    "TransDll VG_SetPtnCrossHatch(0, [40 00 00 00 40 00 00 00]) -> 0",
    "TransDll VG_SetPtnDot(0, [40 00 00 00 40 00 00 00]) -> 0",
    "TransDll VG_SetPtnWindow(0, [00 00 00 00 E8 03 00 00 E8 03 00 00 55 00 00 00 55 00 00 00 55 00 00 00 07 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00]) -> 0",
    "TransDll VG_SetPtnGrayScale(0, [" + " ".join(f"{max(0, i * 0x11 - 0x11) if i else 0:02X} 00 00 00" for i in range(17)) + "]) -> 0",
    "TransDll VG_SetPtnCharacter(0, [01 00 00 00 02 00 00 00 7F 00 00 00 0E 00 00 00 10 00 00 00]) -> 0",
    "TransDll VG_SetPtnColorBar(0, [" + " ".join(["00"] * 48) + "]) -> 0",
    "TransDll VG_SetUserCharacter(224, [" + " ".join("03" if i == 16 else "00" for i in range(0x120)) + "]) -> 0",
    "TransDll VG_SetPtnSignOn([5E 5F 60 51 55 62], 6) -> 0",
    "TransDll VG_Close() -> 0",
    'qdmgen32 port_open("COM2") -> 0',
    'qdmgen32 port_command("FMTG?") -> 0',
    "qdmgen32 port_close() -> 0",
    "VTG32 VTG_OpenCard(1) -> 1",
    'VTG32 VTGFile_tim(1, "C:\\WINDAS\\SG\\DAS_VTG.vtt") -> 0',
    'VTG32 VTGFile_pic(1, "C:\\WINDAS\\SG\\DAS_P1.vtp") -> 0',
    'VTG32 VTGFile_col(1, "C:\\WINDAS\\SG\\DAS_RGB.vtc") -> 0',
    "VTG32 VTG_CloseCard(1) -> 1",
]


def main(build, orig):
    ok = True
    used = {}
    for exe in ("windas.exe.bak", "windas.exe"):
        for d, lst in imports(os.path.join(orig, exe)).items():
            used.setdefault(d, set()).update(lst)
    for dll, stubname in STUBS.items():
        spe, sexp = exports(os.path.join(build, stubname))
        ope, oexp = exports(os.path.join(orig, stubname))
        by_name = {n: o for o, (n, _) in sexp.items()}
        wanted = set()
        for o, n in sorted(used[dll], key=lambda t: (t[0] or 0, t[1] or "")):
            if n is None:          # by ordinal
                if o not in sexp:
                    print(f"FAIL {dll}: ordinal {o} missing"); ok = False; continue
                name = sexp[o][0]
                if oexp[o][0] != name:
                    print(f"FAIL {dll}: ordinal {o} is {name} in stub, {oexp[o][0]} in original"); ok = False
            else:
                if n not in by_name:
                    print(f"FAIL {dll}: name {n} missing"); ok = False; continue
                o, name = by_name[n], n
            wanted.add(o)
            orig_ord = o if n is None else next(k for k, (nm, _) in oexp.items() if nm == n)
            r_stub = ret_bytes(spe, sexp[o][1])
            r_orig = ret_bytes(ope, oexp[orig_ord][1])
            mark = "ok  " if r_stub == r_orig else "FAIL"
            if r_stub != r_orig:
                ok = False
            print(f"{mark} {dll:13s} ord {o:3d} {name:22s} args {r_stub // 4 if r_stub is not None else '?'} "
                  f"(stub ret {r_stub}, original ret {r_orig})")
        extra = set(sexp) - wanted
        if extra:
            print(f"FAIL {dll}: stub exports unused ordinals {sorted(extra)}"); ok = False

    exe = os.path.join(build, "test_stubs.exe")
    with tempfile.TemporaryDirectory() as td:
        log = os.path.join(td, "stub.log")
        env = dict(os.environ, WINDAS_STUB_LOG=log)
        rc = subprocess.run([exe, os.path.abspath(build)], env=env).returncode
        print(f"{'ok  ' if rc == 0 else 'FAIL'} test_stubs.exe exit code {rc}")
        ok &= rc == 0
        got = open(log, "rb").read().decode("latin-1").split("\r\n")
        if got and got[-1] == "":
            got.pop()
        if got != EXPECTED_LOG:
            ok = False
            print("FAIL log text differs:")
            for i in range(max(len(got), len(EXPECTED_LOG))):
                g = got[i] if i < len(got) else "<none>"
                e = EXPECTED_LOG[i] if i < len(EXPECTED_LOG) else "<none>"
                if g != e:
                    print(f"  line {i}: got  {g[:160]}\n          want {e[:160]}")
        else:
            print(f"ok   log: {len(got)} lines as expected")
    print("ALL OK" if ok else "FAILURES")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
