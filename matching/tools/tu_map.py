"""Track A: translation-unit (TU) map of windas.exe.bak .text, with cross-checks.

python -I matching/tools/tu_map.py            -> writes matching/tu_map.csv, prints cross-check report

Method (see matching/tu_map.md for the reasoning):
  * MSVC6 without /Gy puts each .obj's non-COMDAT code in one .text section (16-byte aligned, functions packed
    back to back).  Inline / compiler-generated functions (CString inlines, scalar deleting dtors, implicit dtors,
    inline control ctors) are COMDATs, 16-byte aligned with 0xCC fill, and follow the body of the first obj that
    used them.  So a TU = aligned body start .. next TU start.
  * TU starts below were chosen from 0xCC padding runs, and checked against: string-literal order in .data,
    vtable / msgmap order in .rdata, the .CRT$XCU static-initializer table, the order of EH handler stubs in
    .text$x (each obj's .text$x is padded separately), and first-use order of import thunks.
"""
import sys, os, re, csv, bisect, collections
sys.path.insert(0, os.path.dirname(__file__))
from tu_common import Img, load_functions, load_names_md, R
import capstone

# (start, tu_name, classes, confidence_of_boundary, confidence_of_name, note)
TUS = [
    (0x401000, 'AstroSg.cpp', '(free functions) Astro Design VG signal-generator driver', 'sure', 'guess', 'strings "ASTRO SG ... ERROR"; calls TRANSDLL VG_*'),
    (0x404330, 'Chassis.cpp', 'CChassisFile? (vt 0x44f6b8) mdlsel.cya reader', 'sure', 'guess', 'hidden boundary: ctor/dtor pair + own EH block; strings "CHASSIS File ..."'),
    (0x404950, 'ChsData.cpp', 'CChsData (vt 0x44f6bc)', 'sure', 'likely', ''),
    (0x4050c0, 'Codec.cpp', 'CNibbleCodec (vt 0x44f6c0, name invented)', 'sure', 'guess', 'no strings/EH; sorts between ChsData and the serial-port file'),
    (0x4052e0, 'Comm.cpp', 'CSerialPort (vt 0x44f6c4)', 'sure', 'guess', ''),
    (0x405530, 'ComType.cpp', 'CComTypeFile? (vt 0x44f6c8) mdlsel.cmm reader', 'sure', 'guess', 'strings "COMTYPE File ..."'),
    (0x405b40, 'ConfigDlg.cpp', 'CConfigDlg', 'sure', 'likely', 'XCU 0x459008..14 (4 static CString tables)'),
    (0x406f60, 'ControlSgDlg.cpp', 'CControlSgDlg', 'sure', 'likely', ''),
    (0x4087c0, 'ContSgPatternDlg.cpp', 'CContSgPatternDlg', 'sure', 'likely', ''),
    (0x40a020, 'Customer.cpp', 'CCustomerFile? (vt 0x450258) mdlsel.cus reader', 'sure', 'guess', 'strings "CUSTOMER File ..."'),
    (0x40a630, 'DcnvPointDlg.cpp', 'CDcnvPointDlg', 'sure', 'likely', ''),
    (0x40ae80, 'DownloadTimingDlg.cpp', 'CDownloadTimingDlg', 'sure', 'likely', ''),
    (0x40b870, 'Ecs.cpp', 'CEcsMonitor (vt 0x450698)', 'sure', 'guess', 'must sort before the CEcsBus file and EcsFormat.cpp'),
    (0x40bea0, 'EcsDevice.cpp', 'CEcsBus (vt 0x45069c)', 'sure', 'guess', ''),
    (0x40d930, 'EcsFormat.cpp', 'CEcsPort (vt 0x4506a0), Ecs log/type globals', 'sure', 'sure', 'string "shortPacetGet in EcsFormat.cpp" in 0x40e673; XCU 0x459018'),
    (0x40eb10, 'EtiDlg.cpp', 'CEtiDlg', 'sure', 'likely', ''),
    (0x40ec80, 'ExpertDlg.cpp', 'CExpertDlg', 'sure', 'likely', ''),
    (0x410b60, 'FactPresetDlg.cpp', 'CFactPresetDlg', 'sure', 'likely', 'XCU 0x45901c (static CFont)'),
    (0x415740, 'FactPresetDlg2.cpp', 'CFactPresetSimpleDlg', 'sure', 'guess', 'name must sort between FactPresetDlg and FailureDlg'),
    (0x4186c0, 'FailureDlg.cpp', 'CFailureDlg', 'sure', 'likely', ''),
    (0x419070, 'font.cpp', 'COleFont (ClassWizard MSFlexGrid wrapper, 16 property get/set)', 'sure', 'likely', ''),
    (0x4192f0, 'Help.cpp', 'CHelpFile? (vt 0x451060) dashlp.txt/catshlp.txt reader', 'sure', 'guess', ''),
    (0x419970, 'LoadDataDlg.cpp', 'CLoadDataDlg', 'sure', 'likely', ''),
    (0x41cb00, 'MainFrm.cpp', 'CMainFrame', 'sure', 'sure', 'CRuntimeClass "CMainFrame"; AppWizard file'),
    (0x41dbc0, 'ManualSgDlg.cpp', 'CManualSgDlg', 'sure', 'likely', 'XCU 0x459020/24'),
    (0x41ea70, 'MdlData.cpp', 'CMdlData', 'sure', 'likely', ''),
    (0x420510, 'MenteDlg.cpp', 'CMaintenanceDlg', 'sure', 'guess', 'sorts after MdlData and before the windas_*.msg file: not "Maintenance..."'),
    (0x4215b0, 'Message.cpp', 'CMsgFile? (vt 0x451798) windas_*.msg tables', 'sure', 'guess', 'XCU 0x459028'),
    (0x422350, 'MiconVer.cpp', 'CMiconVerFile? (vt 0x45179c) mdlsel.mai reader', 'sure', 'guess', 'strings "MiconVer File ..."; 0x422340 is a CString COMDAT of the previous TU'),
    (0x422960, 'ModelSelDlg.cpp', 'CModelSelDlg', 'sure', 'likely', 'XCU 0x45902c/30'),
    (0x424730, 'ModelSelDb.cpp', 'CModelDb? (vt 0x451938) mdlsel.sel/.ins', 'sure', 'guess', ''),
    (0x4258a0, 'ModelSelDisp.cpp', 'CModelDisplayTable (vt 0x45193c)', 'sure', 'guess', ''),
    (0x425f70, 'MpuDlg.cpp', 'CMpuDlg', 'sure', 'likely', ''),
    (0x428250, 'msflexgrid.cpp', 'CMSFlexGrid (ClassWizard ActiveX wrapper)', 'sure', 'likely', 'IMPLEMENT_DYNCREATE CreateObject + ~165 InvokeHelper wrappers'),
    (0x42a140, 'PassKey.cpp', 'CServiceKey (vt 0x451a98) srvkey.key', 'sure', 'guess', 'name must sort between msflexgrid and PasswordDlg'),
    (0x42a4e0, 'PasswordDlg.cpp', 'CPasswordDlg', 'sure', 'likely', ''),
    (0x42a6e0, 'picture.cpp', 'CPicture (ClassWizard MSFlexGrid wrapper, 6 accessors)', 'sure', 'likely', ''),
    (0x42a7b0, 'ProcSelDlg.cpp', 'CProcSelDlg', 'sure', 'likely', 'XCU 0x459034'),
    (0x42d310, 'ProcStepDlg.cpp', 'CStepDlg (procedure runner)', 'sure', 'guess', 'name must sort between ProcSelDlg and the QD file; XCU 0x459038..40'),
    (0x438930, 'QdSg.cpp', '(free functions) Quantum Data 801 SG driver', 'sure', 'guess', 'strings "IMGL", "FMTL", "HRAT" ...'),
    (0x439d50, 'Release.cpp', 'CRelease? (vt 0x451eb4) windas.rls / serv.exp', 'sure', 'guess', ''),
    (0x43ab80, 'SaveDataDlg.cpp', 'CSaveDataDlg', 'sure', 'likely', 'XCU 0x459044'),
    (0x43d7c0, 'Service.cpp', 'CGlobals (vt 0x451ff8) + Monitor* service helpers', 'sure', 'guess', 'XCU 0x459048..58'),
    (0x43eb40, 'SgCtrl.cpp', 'CSgCtrl (vt 0x451ffc)', 'sure', 'guess', ''),
    (0x43f670, 'SgMode.cpp', 'CSgModeGuard (vt 0x45200c), MdlEnter/ExitSgMode', 'sure', 'guess', ''),
    (0x43f9f0, 'StdData.cpp', 'CStdData', 'sure', 'likely', ''),
    (0x43fec0, 'UmtInitDlg.cpp', 'CUmtInitDlg', 'sure', 'likely', ''),
    (0x440480, 'VgVtg.cpp', '(free functions) VTG card pattern driver', 'sure', 'guess', 'name must sort between UmtInitDlg and ViewerDlg'),
    (0x442060, 'ViewerDlg.cpp', 'CViewerDlg', 'sure', 'likely', ''),
    (0x443d30, 'WINDAS.cpp', 'CWINDASApp, CAboutDlg', 'sure', 'sure', 'AppWizard; XCU 0x45905c (theApp)'),
    (0x444c70, 'WINDASDoc.cpp', 'CWINDASDoc', 'sure', 'sure', 'CRuntimeClass "CWINDASDoc"'),
    (0x445b90, 'WINDASView.cpp', 'CWINDASView', 'sure', 'sure', 'CRuntimeClass "CWINDASView"'),
    # --- not user C++ objects ---
    (0x44674b, '[lib] HASP API (Aladdin, non-VC6 objects)', 'hasp()', 'likely', 'likely', 'alignment 1, old-MSVC /Od style (push ebx/esi/edi, leave)'),
    (0x4494ac, '[lib] import thunks + CRT/MFC static objects', '', 'sure', 'sure', ''),
]
# Objects with no .text that are still among the 54 C++ objects (by .dsp alphabetical order):
EMPTY_TUS = [('rowcursor.cpp', 'after Release.cpp, before SaveDataDlg.cpp'), ('StdAfx.cpp', 'after SgMode.cpp, before StdData.cpp')]

LIB_DETAIL = [  # finer split of the tail (start, name)
    (0x4494ac, 'import thunks (TRANSDLL, QDMGEN32, MFC42, MSVCRT ...) interleaved with CRT objs'),
    (0x449c74, 'msvcrt.lib atonexit.obj (_onexit/atexit)'),
    (0x449cb2, 'msvcrt.lib ehvecctr.obj (eh vector ctor iterator)'),
    (0x449db0, 'msvcrt.lib chkstk.obj (_chkstk, MASM)'),
    (0x449ddf, 'msvcrt.lib ehvccctr.obj (eh vector copy-ctor/ctor iterator)'),
    (0x449e6e, 'msvcrt.lib crtexe.obj (WinMainCRTStartup)'),
    (0x449ff0, 'msvcrt.lib fp10.obj (_setdefaultprecision) / merr / dummy stubs'),
    (0x44a020, 'mfcs42.lib appmodul.obj (_WinMain@16, AfxInitialize init)'),
    (0x44a080, '.text$x: EH unwind funclets + __ehhandler stubs (per TU, link order)'),
]

def main():
    im = Img()
    fs = load_functions()
    nm = load_names_md()
    starts = [t[0] for t in TUS]
    text_end = im.secs['.text'][1]
    def tu_of(a):
        return bisect.bisect_right(starts, a) - 1

    # gaps / padding
    gap_after = {}
    for p, f in zip(fs, fs[1:]):
        end = p['addr'] + p['size']
        g = f['addr'] - end
        gap_after[p['addr']] = g if g > 0 and set(im.b(end, g)) == {0xcc} else 0

    # .text$x: assign funclets/handlers to TU of the next handler's owner
    owner = {}
    for f in fs:
        a = f['addr']
        if a < 0x44a080 and f['size'] >= 12:
            b = bytes(im.b(a, 12))
            if b[:5] == bytes.fromhex('558bec6aff') and b[5] == 0x68:
                owner[int.from_bytes(b[6:10], 'little')] = a
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    xa = 0x44a080
    xins = list(md.disasm(bytes(im.b(xa, text_end - xa)), xa))
    handlers = []
    for i, j in zip(xins, xins[1:]):
        if i.mnemonic == 'mov' and i.op_str.startswith('eax, 0x') and j.mnemonic == 'jmp':
            handlers.append((i.address, owner.get(i.address)))
    hs = [h for h, _ in handlers]

    def xtu(a):
        k = bisect.bisect_left(hs, a)
        if k < len(handlers) and handlers[k][1]:
            return tu_of(handlers[k][1])
        return None

    rows = []
    by_tu = collections.defaultdict(list)
    for f in fs:
        a = f['addr']
        if im.sec(a) != '.text':
            continue
        if a >= 0x44a080:
            t = xtu(a)
            kind = 'eh_funclet'
        else:
            t = tu_of(a)
            kind = 'body'
        by_tu[t].append(f)
        rows.append([a, f, t, kind])

    # COMDAT heuristic: trailing run of 16-aligned functions, each followed by 0xCC fill or ending aligned
    for t, lst in by_tu.items():
        if t is None or t >= len(TUS) - 2:
            continue
        lst = [f for f in lst if f['addr'] < 0x44a080]
        com = set()
        for f in reversed(lst[1:]):
            end = f['addr'] + f['size']
            if f['addr'] % 16 == 0 and (gap_after.get(f['addr'], 0) > 0 or end % 16 == 0 or f is lst[-1]):
                com.add(f['addr'])
            else:
                break
        for r in rows:
            if r[0] in com:
                r[3] = 'comdat'
    for r in rows:
        a, f, t = r[0], r[1], r[2]
        if f['name'].startswith('Catch_'):
            r[3] = 'catch_funclet'
        if t is not None and t >= len(TUS) - 2 and a < 0x44a080:
            r[3] = 'lib'
            if a >= 0x4494ac:
                r.append([n for s, n in LIB_DETAIL if a >= s][-1])
        if f['thunk'] or (f['size'] == 6 and bytes(im.b(a, 2)) == b'\xff\x25'):
            r[3] = 'import_thunk'

    out = os.path.join(R, 'matching', 'tu_map.csv')
    with open(out, 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['function_addr', 'size', 'name', 'tu_name', 'tu_index', 'confidence', 'kind'])
        for r in rows:
            a, f, t, kind = r[:4]
            name = nm.get(a, (f['name'],))[0]
            if t is None:
                tn, ti, conf = '?', '', 'unknown'
            else:
                tn = TUS[t][1] if len(r) < 5 else '[lib] ' + r[4]
                ti = t + 1 if t < len(TUS) - 2 else ''
                conf = TUS[t][3]
                if kind == 'import_thunk':
                    tn, ti = '[lib] import thunk (jmp [IAT])', ''
                if kind == 'comdat':
                    conf = 'likely'  # COMDATs follow the first user TU; placement is right, ownership is "first user"
            w.writerow([f'0x{a:06x}', f['size'], name, tn, ti, conf, kind])
    print('wrote', out, len(rows), 'rows')

    # ---------- cross-checks ----------
    print('\n== per-TU summary (index, start, end, nfunc, ncomdat, .data string range, max .rdata ref)')
    feats = {}
    for f in fs:
        a = f['addr']
        if a >= 0x44a080 or f['size'] <= 0:
            continue
        drefs = []
        for i in md.disasm(bytes(im.b(a, f['size'])), a):
            for m in re.finditer(r'0x4[0-9a-f]{5}\b', i.op_str):
                drefs.append(int(m.group(), 16))
        feats[a] = drefs
    def isstr(v):
        s = im.cstr(v, 120)
        return s is not None and len(s) >= 2 and all(32 <= c < 127 or c >= 0x80 or c in (9, 10, 13) for c in s)
    last_hi = 0
    for t, T in enumerate(TUS[:-2]):
        lst = [r for r in rows if r[2] == t and r[0] < 0x44a080]
        e = TUS[t + 1][0]
        ss, vt = [], []
        for r in lst:
            for v in feats.get(r[0], []):
                if im.sec(v) == '.data' and isstr(v) and v < 0x460000:
                    ss.append(v)
                if im.sec(v) == '.rdata' and v >= 0x44f6b0:
                    vt.append(v)
        ok = ''
        if ss:
            ok = 'OK' if min(ss) > last_hi else 'OVERLAP'
            last_hi = max(ss)
        nc = sum(1 for r in lst if r[3] == 'comdat')
        print(f"{t+1:2} {T[0]:06x}-{e:06x} n={len(lst):3} comdat={nc:2} str=[{min(ss):x}-{max(ss):x}] {ok}" if ss else
              f"{t+1:2} {T[0]:06x}-{e:06x} n={len(lst):3} comdat={nc:2} str=-", f"rdata_max={max(vt):x}" if vt else '', T[1])

    print('\n== .CRT$XCU static initializers (0x459004..)')
    va = 0x459004
    while im.u32(va):
        p = im.u32(va)
        t = tu_of(p)
        print(f"  {va:x} -> {p:x} {TUS[t][1]}")
        va += 4

    print('\n== EH handler order in .text$x (monotonic TU index?)')
    seq = [tu_of(o) for h, o in handlers if o]
    bad = [(i, a, b) for i, (a, b) in enumerate(zip(seq, seq[1:])) if b < a]
    print('  handlers', len(handlers), 'owners found', len(seq), 'TUs with EH', len(set(seq)), 'order violations', len(bad))

    print('\n== MFC42 import-thunk first-use order (thunks are emitted in symbol-resolution order)')
    iat = {}
    for e in im.pe.DIRECTORY_ENTRY_IMPORT:
        for imp in e.imports:
            iat[imp.address] = e.dll.decode()
    # references = direct calls from code plus pointers stored in .rdata (vtables, msgmaps)
    users = collections.defaultdict(set)
    for f in fs:
        a = f['addr']
        if a >= 0x44674b or f['size'] <= 0:
            continue
        for i in md.disasm(bytes(im.b(a, f['size'])), a):
            if i.mnemonic == 'call' and i.op_str.startswith('0x'):
                v = int(i.op_str, 16)
                if 0x4494ac <= v < 0x44a080:
                    users[v].add(tu_of(a))
    mfc = [v for v in sorted(users) if iat.get(im.u32(v + 2)) == 'MFC42.DLL']
    seqf = [min(users[v]) for v in mfc]
    tails = []  # longest non-decreasing subsequence of first-caller TU index
    for x in seqf:
        k = bisect.bisect_right(tails, x)
        if k == len(tails):
            tails.append(x)
        else:
            tails[k] = x
    print(f'  MFC42 thunks called from app code: {len(mfc)}; {len(tails)} of them ({100*len(tails)//len(mfc)}%) are in')
    print('  non-decreasing first-caller-TU order. The rest were first pulled in by a non-call reference')
    print('  (vtable slots such as CDialog::DoModal/OnOK, msgmap entries) or by a COMDAT, so this is supporting evidence only.')

if __name__ == '__main__':
    main()
