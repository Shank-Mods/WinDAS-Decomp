"""Rebuild coverage: how much of windas.exe's own code has a rebuilt counterpart in src/.

"Matched" = a function whose address appears in an `// Original: 0x...` tag anywhere under src/ or stubs/.
Target = every function in decomp/functions.csv except thunks, externals, compiler EH funclets
(Catch@/Unwind@), the addresses listed as library code in docs/names_session5.md and the EXCLUDED dict
below (MFC/CRT inlines and compiler-generated code for MFC classes, each with its reason).

Usage: python -I tools/coverage.py [--remaining] [--by-class] [--excluded]
"""
import csv, glob, re, sys, collections

rows = [r for r in csv.DictReader(open("decomp/functions.csv"))
        if r["thunk"] == "false" and r["external"] == "false"
        and not re.match(r"(Catch|Unwind)", r["name"])]

lib = set()
try:
    t = open("docs/names_session5.md", encoding="utf-8").read()
    i = t.lower().find("library")
    tail = t[i:] if i >= 0 else ""
    # library section: every 0x4xxxxx address after the first "library" heading
    for m in re.finditer(r"^#+ .*[Ll]ibrary.*$", t, re.M):
        tail = t[m.start():]
        break
    lib = set(int(x, 16) for x in re.findall(r"0x(4[0-9a-fA-F]{5})", tail))
except FileNotFoundError:
    pass

# MFC / CRT inline or library code instantiated in windas.exe, and compiler-generated code for MFC classes
# (address -> reason). None of it gets a source file or an `// Original:` tag: the MFC/CRT headers produce
# it. Evidence: the decomp/raw body (one wrapper call around a Win32/MFC API or a single member), the
# vtable it sits in (matching/vtables_ordered.md: slot 0 is an MFC42 GetRuntimeClass import) and the
# byte check of the scalar deleting destructors (call ~X; and eax,1; call operator delete; ret 4).
# Sources: docs/rebuild_ui.md "MFC library inlines (no source needed)" (wave 3) and the final sweep in
# docs/rebuild_app.md. The COleFont/CPicture entries fill in the ranges that docs/names_session5.md already
# lists as library code ("0x4190e8..0x4192c2", "0x42a6e0..0x42a782"), which the regex above reads as their
# two end points only.
EXCLUDED = {
    # ---- afxwin1.inl / afxwin2.inl (CWnd, CGdiObject, CFont, controls, CMenu, CDialog) ----
    0x415560: "CFont::CreateFont: Attach(::CreateFontA(14 args)) (afxwin1.inl)",
    0x4153c0: "CFont::CFont: CGdiObject::CGdiObject (afxwin1.inl)",
    0x415540: "CFont::~CFont (afxwin1.inl)",
    0x4153e0: "CGdiObject::CGdiObject: CObject(); m_hObject = NULL (afxwin1.inl)",
    0x4154b0: "CGdiObject::~CGdiObject: DeleteObject() (afxwin1.inl)",
    0x408590: "CGdiObject::GetSafeHandle: this ? m_hObject : NULL (afxwin1.inl)",
    0x4155f0: "CWnd::SetFont: SendMessageA(WM_SETFONT) (afxwin2.inl)",
    0x40ae50: "CWnd::SendMessage: ::SendMessageA(m_hWnd, ...) (afxwin2.inl)",
    0x4388a0: "CWnd::GetWindowRect (afxwin2.inl)",
    0x4388c0: "CWnd::GetClientRect (afxwin2.inl)",
    0x438860: "CWnd::MoveWindow(LPCRECT, BOOL): MoveWindow(l, t, r-l, b-t, bRepaint) (afxwin2.inl)",
    0x4466e0: "CWnd::GetParent: FromHandle(::GetParent) (afxwin2.inl)",
    0x4085c0: "CWnd::GetFocus: FromHandle(::GetFocus) (afxwin2.inl)",
    0x41db60: "CWnd::GetMenu: CMenu::FromHandle(::GetMenu) (afxwin2.inl)",
    0x444c50: "CWnd::UpdateWindow (afxwin2.inl)",
    0x406e40: "CWnd::BeginModalState: ::EnableWindow(m_hWnd, FALSE) (afxwin2.inl)",
    0x406e60: "CWnd::EndModalState: ::EnableWindow(m_hWnd, TRUE) (afxwin2.inl)",
    0x4388e0: "CWnd::OnTimer: Default() (afxwin2.inl)",
    0x41db80: "CWnd::OnKeyDown: Default(), thiscall ret 0xc; called by CMainFrame::OnKeyDown 0x41d656 (afxwin2.inl)",
    0x406e30: "CWnd::DoDataExchange: empty (afxwin2.inl)",
    0x41db00: "CMenu::GetSubMenu (afxwin2.inl)",
    0x41db30: "CMenu::RemoveMenu (afxwin2.inl)",
    0x438900: "CDialog::Create(UINT, CWnd*) (afxwin2.inl)",
    0x406e80: "CComboBox::CComboBox: CWnd::CWnd (afxwin2.inl)",
    0x4085e0: "CStatic::CStatic: CWnd::CWnd (afxwin2.inl)",
    0x408630: "CButton::CButton: CWnd::CWnd (afxwin2.inl)",
    0x4086b0: "CListBox::CListBox: CWnd::CWnd (afxwin2.inl)",
    0x40b7b0: "CProgressCtrl::CProgressCtrl: CWnd::CWnd (afxcmn.inl)",
    0x415620: "CEdit::CEdit: CWnd::CWnd (afxwin2.inl)",
    0x415670: "CScrollBar::CScrollBar: CWnd::CWnd (afxwin2.inl)",
    0x406ed0: "CComboBox::GetCurSel: CB_GETCURSEL (afxwin2.inl)",
    0x406f00: "CComboBox::InsertString: CB_INSERTSTRING (afxwin2.inl)",
    0x406f30: "CComboBox::ResetContent: CB_RESETCONTENT (afxwin2.inl)",
    0x408700: "CListBox::GetCurSel: LB_GETCURSEL (afxwin2.inl)",
    0x408730: "CListBox::SetCurSel: LB_SETCURSEL (afxwin2.inl)",
    0x408790: "CListBox::ResetContent: LB_RESETCONTENT (afxwin2.inl)",
    0x408760: "CListBox::InsertString: SendMessageA(m_hWnd, LB_INSERTSTRING 0x181, i, s) (afxwin2.inl; was LogList_Add)",
    0x408680: "CButton::SetCheck: BM_SETCHECK (afxwin2.inl)",
    0x40b800: "CProgressCtrl::SetRange: PBM_SETRANGE MAKELPARAM(lo, hi) (afxcmn.inl)",
    0x40b840: "CProgressCtrl::SetPos: PBM_SETPOS (afxcmn.inl)",
    0x415710: "CScrollBar::SetScrollRange: ::SetScrollRange(m_hWnd, SB_CTL, ...) (afxwin2.inl)",
    0x4156e0: "CScrollBar::SetScrollPos (afxwin2.inl)",
    0x4156c0: "CScrollBar::GetScrollPos (afxwin2.inl)",
    0x446700: "CAnimateCtrl::CAnimateCtrl: CWnd::CWnd + vtable 0x4527a8 whose slot 0 is the MFC42 import "
              "CAnimateCtrl::GetRuntimeClass (afxcmn.inl; was CViewChildCtrl::CViewChildCtrl)",
    0x41dba0: "CToolBar::LoadToolBar(UINT): LoadToolBar(MAKEINTRESOURCE(id)) (afxext.inl)",
    0x406e20: "AfxGetApp: AfxGetModuleState()->m_pCurrentWinApp (afxwin1.inl)",
    0x445b50: "CDocument::IsModified: return m_bModified (+0x48) (afxwin2.inl)",
    0x445b70: "CDocument::SetModifiedFlag: m_bModified = b (afxwin2.inl)",
    # ---- afx.inl (CObject, CString, CTime, CArchive, CRect) and tchar.h ----
    0x41dac0: "CRect::CRect(int l, int t, int r, int b): four stores, ret 0x10 (afxwin1.inl). "
              "docs/rebuild_ui.md called it CRect() (uninitialised); the bytes show the four-int overload",
    0x4387d0: "CRect::CRect(): return this (afxwin1.inl); called twice in CStepDlg::OnInitDialog 0x42e3e7 "
              "before GetClientRect/GetWindowRect",
    0x406dc0: "CString::Compare: _tcscmp(m_pchData, s) (afx.inl)",
    0x406de0: "_tcscmp: _mbscmp(a, b) (tchar.h inline, _MBCS build)",
    0x406da0: "operator==(const CString&, LPCTSTR): Compare(s) == 0 (afx.inl)",
    0x42a6c0: "operator==(LPCTSTR, const CString&): s2.Compare(s1) == 0 (afx.inl)",
    0x406e00: "operator!=(const CString&, LPCTSTR): Compare(s) != 0 (afx.inl)",
    0x438800: "operator!=(LPCTSTR, const CString&): s2.Compare(s1) != 0 (afx.inl)",
    0x404940: "CString::operator LPCTSTR: return m_pchData (afx.inl)",
    0x4387e0: "CString::GetAt: m_pchData[i] (afx.inl)",
    0x410b20: "CString::GetLength: GetData()->nDataLength (afx.inl)",
    0x410b40: "CString::GetData: m_pchData - 12 (afx.inl)",
    0x43aae0: "CTime::GetYear: GetLocalTm(NULL)->tm_year + 1900 (afx.inl)",
    0x43ab00: "CTime::GetMonth (afx.inl)",
    0x43ab20: "CTime::GetDay (afx.inl)",
    0x43ab40: "CTime::GetHour (afx.inl)",
    0x43ab60: "CTime::GetMinute (afx.inl)",
    0x445b30: "CArchive::IsStoring: (m_nMode & load) == 0 (afx.inl)",
    0x415410: "CObject::CObject: set vtable 0x450c34 (afx.inl)",
    0x415460: "CObject::~CObject: set vtable (afx.inl)",
    0x406d30: "CObject::Serialize: empty (afx.inl)",
    0x406d90: "CObject::Dump: empty in release (afx.inl)",
    0x406d80: "CObject::AssertValid: empty in release (afx.inl)",
    0x406d40: "CObject::operator delete: ::operator delete(p) (afx.inl)",
    0x406d60: "CObject::operator new: ::operator new(n) (afx.inl); every `new` of a CObject class calls it",
    0x422340: "AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK: AfxTryCleanup() (afx.h, the TRY macro's local); "
              "called at the end of the TRY blocks of CMsgFile 0x42179f/0x4219cf/0x421da8 and 0x413962",
    # ---- MFC exception classes (afx.h / afx.inl) ----
    0x419810: "CFileException::CFileException: CException(); m_strFileName = name (afx.inl)",
    0x419910: "CFileException::~CFileException: ~CString(+0x10); ~CException (compiler-generated, afx.h)",
    0x419890: "CException::~CException (compiler-generated, afx.h)",
    # ---- compiler-generated implicit destructors of MFC classes ----
    0x41ca90: "CFileDialog::~CFileDialog: ~CString(m_strFilter); ~CCommonDialog (implicit, afxdlgs.h)",
    0x41cae0: "CCommonDialog::~CCommonDialog: CDialog::~CDialog (implicit, afxdlgs.h)",
    0x4466a0: "CFormView::~CFormView: CScrollView::~CScrollView (implicit, afxext.h); called by ~CWINDASView",
    # ---- compiler-generated scalar deleting destructors of MFC classes (vtable slot 1; byte-checked) ----
    0x406ea0: "CComboBox scalar deleting dtor (vtable 0x44f840): ~CComboBox import; CObject::operator delete",
    0x408600: "CStatic scalar deleting dtor (vtable 0x44fc30)",
    0x408650: "CButton scalar deleting dtor (vtable 0x44fcf0)",
    0x4086d0: "CListBox scalar deleting dtor (vtable 0x44fdb4)",
    0x40b7d0: "CProgressCtrl scalar deleting dtor (vtable 0x4505d8)",
    0x415430: "CObject scalar deleting dtor (vtable 0x450c34): calls 0x415460",
    0x415480: "CGdiObject scalar deleting dtor (vtable 0x450c20): calls 0x4154b0",
    0x415510: "CFont scalar deleting dtor (vtable 0x450c0c): calls 0x415540",
    0x415640: "CEdit scalar deleting dtor (vtable 0x450c48)",
    0x415690: "CScrollBar scalar deleting dtor (vtable 0x450d08)",
    0x4198b0: "CException scalar deleting dtor (vtable 0x451080): calls 0x419890",
    0x4198e0: "CFileException scalar deleting dtor (vtable 0x451064): calls 0x419910",
    0x446720: "CAnimateCtrl scalar deleting dtor (vtable 0x4527a8): ~CAnimateCtrl import 0x449bf0 "
              "(was CViewChildCtrl)",
    # ---- ClassWizard COleDispatchDriver wrappers generated with msflexgrid.cpp; no callers (dead code) ----
    0x419070: "COleFont::GetName: GetProperty(0, VT_BSTR) (font.cpp, ClassWizard; no callers)",
    0x419109: "COleFont::GetSize: GetProperty(2, VT_CY) (font.cpp; no callers)",
    0x419139: "COleFont::SetSize: SetProperty(2, VT_CY) (font.cpp; no callers)",
    0x41915a: "COleFont::GetBold: GetProperty(3, VT_BOOL) (font.cpp; no callers)",
    0x41917a: "COleFont::SetBold (font.cpp; no callers)",
    0x41919b: "COleFont::GetItalic: GetProperty(4, VT_BOOL) (font.cpp; no callers)",
    0x4191bb: "COleFont::SetItalic (font.cpp; no callers)",
    0x4191dc: "COleFont::GetUnderline: GetProperty(5, VT_BOOL) (font.cpp; no callers)",
    0x4191fc: "COleFont::SetUnderline (font.cpp; no callers)",
    0x41921d: "COleFont::GetStrikethrough: GetProperty(6, VT_BOOL) (font.cpp; no callers)",
    0x41923d: "COleFont::SetStrikethrough (font.cpp; no callers)",
    0x41925e: "COleFont::GetWeight: GetProperty(7, VT_I2) (font.cpp; no callers)",
    0x41927f: "COleFont::SetWeight (font.cpp; no callers)",
    0x4192a1: "COleFont::GetCharset: GetProperty(8, VT_I2) (font.cpp; no callers)",
    0x42a700: "CPicture::GetHPal: GetProperty(2, VT_I4) (picture.cpp, ClassWizard; no callers)",
    0x42a720: "CPicture::SetHPal: SetProperty(2, VT_I4) (picture.cpp; no callers)",
    0x42a741: "CPicture::GetType: GetProperty(3, VT_I2) (picture.cpp; no callers)",
    0x42a762: "CPicture::GetWidth: GetProperty(4, VT_I4) (picture.cpp; no callers)",
}
lib |= set(EXCLUDED)

names = {}
for line in open("ghidra/names.tsv", encoding="utf-8"):
    if line.strip():
        a, n, *_ = line.rstrip("\n").split("\t")
        names[int(a, 16)] = n

orig = set()
for f in glob.glob("src/**/*.*", recursive=True) + glob.glob("stubs/**/*.*", recursive=True):
    if f.endswith((".h", ".hpp", ".c", ".cpp", ".inl")):
        txt = open(f, encoding="utf-8", errors="ignore").read()
        orig |= set(int(x, 16) for x in re.findall(r"Original:\s*0x([0-9a-fA-F]+)", txt))

# User code ends at 0x44674a (matching/tu_map.md, track A): after it come the Aladdin HASP
# library (0x44674b-0x4494ab, older compiler), import thunks and static CRT/MFC objects.
USER_END = 0x44674a
target = [(int(r["address"], 16), int(r["size"]), r["name"]) for r in rows
          if int(r["address"], 16) not in lib and int(r["address"], 16) <= USER_END]
T = sum(s for _, s, _ in target)
done = [(a, s, n) for a, s, n in target if a in orig]
D = sum(s for _, s, _ in done)
named = [(a, s, n) for a, s, n in target if a in names]
print(f"target: {len(target)} functions, {T} bytes (user code 0x401000-0x44674a only; library/HASP/EH excluded: {len(lib)} listed library addrs, {len(EXCLUDED)} of them in EXCLUDED)")
print(f"named:   {len(named):5d} ({100*len(named)/len(target):5.1f}%)  {100*sum(s for _,s,_ in named)/T:5.1f}% of bytes")
print(f"rebuilt: {len(done):5d} ({100*len(done)/len(target):5.1f}%)  {100*D/T:5.1f}% of bytes")

def cls(a, n):
    nm = names.get(a, n)
    return nm.split("::")[0] if "::" in nm else "(free functions)"

if "--by-class" in sys.argv:
    tot = collections.Counter(); got = collections.Counter()
    for a, s, n in target:
        tot[cls(a, n)] += s
        if a in orig: got[cls(a, n)] += s
    print("\nclass                              rebuilt/total bytes")
    for c, s in tot.most_common():
        print(f"  {c:34s} {got[c]:7d}/{s:7d}  {100*got[c]/s:5.1f}%")
if "--excluded" in sys.argv:
    print("\nexcluded (MFC/CRT inline or library, not rebuilt):")
    for a in sorted(EXCLUDED):
        print(f"  {a:#x} {EXCLUDED[a]}")
if "--remaining" in sys.argv:
    print("\nremaining (largest first):")
    for a, s, n in sorted([x for x in target if x[0] not in orig], key=lambda x: -x[1]):
        print(f"  {a:#x} {s:6d} {names.get(a, n)}")
