// Original layouts of the MFC shell classes (ui area): CWINDASApp, CMainFrame, CWINDASView, CProcSelDlg,
// CStepDlg. CWINDASDoc is in app.h.
//
// CWINDASApp and CStepDlg were already recorded by other areas (app.h: L_CWINDASApp, prc.h: L_CStepDlg,
// the interpreter's view of the dialog). They are included here, not repeated, and this file adds the
// ui-side facts (vtable slot lists, object sizes, control members) as comments and offset checks.
//
// MFC base sizes (MFC 4.2 = mfc42.dll of VC6, imported by ordinal):
//   CWnd        0x40  [sure]  operator new(0x40) for every CButton/CEdit/CStatic/CScrollBar the CStepDlg ctor
//                             0x42d584 allocates; embedded controls are spaced 0x40 apart in all classes below.
//   CDialog     0x60  [sure]  first own member at +0x60 (CProcSelDlg DDX 0x42ab76, CAboutDlg ctor 0x444009).
//   CFrameWnd   0xc0  [sure]  CRuntimeClass classCMainFrame (0x4511e0) m_nObjectSize = 0x1ec and the members
//                             +0xc0..+0x1eb fill it exactly (see L_CMainFrame); CMainFrame ctor 0x41cb9b writes
//                             +0xc0 first.
//   CStatusBar  0x80  [sure]  +0xcc..+0x14b in CMainFrame (ctor 0x41cb9b constructs +0xcc then +0x14c).
//   CToolBar    0xa0  [sure]  +0x14c..+0x1eb (object size 0x1ec).
//   CFormView   0x80  [sure]  classCWINDASView (0x4525b8) m_nObjectSize = 0x1c4; first own member +0x80
//                             (CAnimateCtrl, DDX 0x445d82) and the members fill 0x80..0x1c3.
//   CWinApp     0xc4  [likely] theApp at 0x4606e0; next global g_aboutSwitchBits at 0x4607a4 -> <= 0xc4; the
//                             class adds no members (ctor 0x443d4a only calls CWinApp::CWinApp(NULL) and stores
//                             the vtable). See app.h.
#pragma once
#include "layout_common.h"
#include "app.h"   // L_CWINDASApp
#include "prc.h"   // L_CStepDlg

// ============================================================================================
// CWINDASApp — see app.h (L_CWINDASApp). theApp 0x4606e0, ctor 0x443d4a (static init 0x443d7a), dtor 0x444c00
// (atexit 0x443d9b), no CRuntimeClass of its own (GetRuntimeClass = CWinApp's, slot 0 thunk).
// vtable 0x452328, 41 slots (0..40; slot 41 = 0x4523cc is CAboutDlg's vtable) [sure]:
//    1 (0x004) 0x444bd0 scalar deleting dtor (-> 0x444c00)
//    2 (0x008) 0x406d30, 3 (0x00c) 0x406d80, 4 (0x010) 0x406d90  shared small helpers (NAMES.md: CObject
//              Serialize/AssertValid/Dump) [likely]
//   12 (0x030) 0x443d3a GetMessageMap (message map 0x452258)
//   22 (0x058) 0x443daa InitInstance
//   mfc42 ordinal thunks (slot:ord): 0:3738 5:4424 6:4622 7:4080 8:3079 9:3825 10:3831 11:3830 13:2976
//     14:3081 15:2985 16:3262 17:3136 18:4465 19:3259 20:3147 21:2982 23:5714 24:5289 25:5307 26:4698 27:4079
//     28:2725 29:5302 30:5300 31:3346 32:2396 33:5199 34:1089 35:3922 36:5731 37:2512 38:2554 39:4486 40:6375
LAYOUT_SIZE(L_CWINDASApp, 0xC4);

// ============================================================================================
// CMainFrame — CFrameWnd; DECLARE_DYNCREATE: CRuntimeClass classCMainFrame at 0x4511e0 {name "CMainFrame",
// m_nObjectSize 0x1ec, schema 0xffff, CreateObject 0x41cb00, base 0x41cb67} [sure]. operator new(0x1ec) is in
// CreateObject 0x41cb00. ctor 0x41cb9b, dtor 0x41cd18. Message map 0x4511f8.
// vtable 0x451440, 63 slots (0..62; slot 63 is 0) [sure]:
//    0 (0x000) 0x41cb71 GetRuntimeClass (returns 0x4511e0)
//    1 (0x004) 0x41da30 scalar deleting dtor (-> 0x41cd18)
//    2..4      0x406d30 / 0x406d80 / 0x406d90 shared helpers
//   12 (0x030) 0x41cb8b GetMessageMap
//   25 (0x064) 0x41ce7a PreCreateWindow (x=y=0, 800x600)
//   35 (0x08c) 0x406e30 DoDataExchange (shared empty CWnd one)
//   mfc42 ordinal thunks (slot:ord): 5:4427 6:4627 7:4080 8:3079 9:3825 10:3831 11:3830 13:2976 14:3081
//     15:2985 16:3262 17:3136 18:4465 19:3259 20:3147 21:2982 22:5277 23:2124 24:2446 26:1727 27:5065 28:3749
//     29:6376 30:2055 31:2648 32:4436 33:4837 34:3798 36:1665 37:2649 38:5282 39:4353 40:6374 41:5163 42:2385
//     43:5237 44:4407 45:1776 46:4077 47:6055 48:4151 49:2878 50:2879 51:3403 52:5472 53:975 54:5012 55:3350
//     56:4303 57:4467 58:5103 59:5100 60:3059 61:2390 62:2723
struct L_CMainFrame {
    /*0x000*/ u8    base_CFrameWnd[0xc0];  // [sure] MFC 4.2 CFrameWnd (see top)
    /*0x0c0*/ ptr32 helpRecs;              // [sure] calloc(count, 0x96) dashlp.txt records (ctor 0x41cb9b; freed in
                                           //        dtor 0x41cd18; read by OnFactPreset 0x41cf98)
    /*0x0c4*/ ptr32 helpFile_vtbl;         // [sure] CHelpTextFile member: vtable-only object (ctor 0x4192f0
                                           //        called with this+0xc4; dtor 0x419307)
    /*0x0c8*/ s16   helpCount;             // [sure] HelpText_GetCount(1) result (ctor; OnFactPreset loop bound)
    /*0x0ca*/ u8    unk_0ca[2];            // [likely] padding before the CStatusBar
    /*0x0cc*/ u8    m_wndStatusBar[0x80];  // [sure] CStatusBar, constructed in the ctor; never Create'd
    /*0x14c*/ u8    m_wndToolBar[0xa0];    // [sure] CToolBar: CreateEx/LoadToolBar(0x80) in OnCreate 0x41cdb2
};
LAYOUT_SIZE(L_CMainFrame, 0x1ec);
LAYOUT_OFFSET(L_CMainFrame, helpRecs, 0xc0);
LAYOUT_OFFSET(L_CMainFrame, helpCount, 0xc8);
LAYOUT_OFFSET(L_CMainFrame, m_wndStatusBar, 0xcc);
LAYOUT_OFFSET(L_CMainFrame, m_wndToolBar, 0x14c);

// ============================================================================================
// CWINDASView — CFormView(IDD 0x65); DECLARE_DYNCREATE: classCWINDASView at 0x4525b8 {"CWINDASView",
// m_nObjectSize 0x1c4, schema 0xffff, CreateObject 0x445b90, base 0x445bf7} [sure]. ctor 0x445c2b,
// dtor 0x445ce3. Message map 0x4525d0. Global DAT_004607c0 = this (ctor).
// vtable 0x452698, 68 slots (0..67) [likely: slot 68 = 0x4527a8 starts the next object's vtable, whose
// slot 1 0x446720 is another class's deleting dtor]:
//    0 (0x000) 0x445c01 GetRuntimeClass (returns 0x4525b8)
//    1 (0x004) 0x446670 scalar deleting dtor (-> 0x445ce3)
//    2..4      0x406d30 / 0x406d80 / 0x406d90 shared helpers
//   12 (0x030) 0x445c1b GetMessageMap
//   25 (0x064) 0x445e11 PreCreateWindow (-> CFormView::PreCreateWindow)
//   35 (0x08c) 0x445d82 DoDataExchange
//   36 (0x090) 0x406e40, 37 (0x094) 0x406e60 shared helpers
//   38 (0x098) 0x44631e PreTranslateMessage (F2/F3/F5/F6)
//   58 (0x0e8) 0x445e2a OnInitialUpdate
//   61 (0x0f4) 0x4461c8 OnUpdate (model name / file name texts)
//   62 (0x0f8) 0x4462b9 empty (`ret 4`) [unknown which CView virtual]
//   63 (0x0fc) 0x446101 OnPreparePrinting (DoPreparePrinting)
//   64 (0x100) 0x44611a OnBeginPrinting (empty), 65 (0x104) 0x446134 OnPrint? (empty),
//   66 (0x108) 0x446127 OnEndPrinting (empty)   [likely: AppWizard order; 64..66 all `ret 8`]
//   mfc42 ordinal thunks (slot:ord): 5:4432 6:4627 7:4080 8:3079 9:3825 10:3831 11:3830 13:2976 14:3081
//     15:2985 16:3262 17:3136 18:4465 19:3259 20:3147 21:2982 22:5277 23:2091 24:2446 26:1725 27:5065 28:3748
//     29:6376 30:2055 31:2648 32:4441 33:4837 34:3798 39:4353 40:6374 41:5163 42:2385 43:5240 44:4407 45:1776
//     46:4078 47:6054 48:4108 49:4960 50:4963 51:4524 52:4529 53:4526 54:4543 55:4545 56:4531 57:4889 59:4347
//     60:4340 67:4589
struct L_CWINDASView {
    /*0x000*/ u8    base_CFormView[0x80];  // [sure] MFC 4.2 CFormView (see top)
    /*0x080*/ u8    m_animate[0x40];       // [sure] CAnimateCtrl, DDX 1100 (0x445d82)
    /*0x0c0*/ u8    m_stFileName[0x40];    // [sure] CStatic, DDX 1055; OnUpdate 0x4461c8 writes g_strMdlFile
    /*0x100*/ u8    m_stFileLabel[0x40];   // [sure] CStatic, DDX 1054; "File Name    :" (OnUpdate)
    /*0x140*/ u8    m_stBackground[0x40];  // [sure] CStatic, DDX 1056 (no other use found)
    /*0x180*/ u8    m_stModelName[0x40];   // [sure] CStatic, DDX 1053; g_strModelName (OnUpdate)
    /*0x1c0*/ ptr32 self;                  // [sure] = this (ctor 0x445c2b); returned by 0x446141
};
LAYOUT_SIZE(L_CWINDASView, 0x1c4);
LAYOUT_OFFSET(L_CWINDASView, m_animate, 0x80);
LAYOUT_OFFSET(L_CWINDASView, m_stModelName, 0x180);
LAYOUT_OFFSET(L_CWINDASView, self, 0x1c0);

// ============================================================================================
// CProcSelDlg — CDialog(IDD 0x8e = 142); not DYNAMIC (slot 0 = CDialog::GetRuntimeClass thunk, ord 3597).
// ctor 0x42a7ef, dtor 0x42aa01. Size 0xa0 [sure: OnProcedure 0x41d33a / OnTouchUp 0x41d3ab / OnDcnv 0x41d67f
// keep it on the stack in a 0xa0-byte local; CDialog 0x60 + one CListBox 0x40]. Message map 0x451b98.
// vtable 0x451be8, 54 slots (0..53, the CDialog count; slot 54 is data) [sure]:
//    1 (0x004) 0x42d2e0 scalar deleting dtor (-> 0x42aa01)
//    2..4      0x406d30 / 0x406d80 / 0x406d90 shared helpers
//   12 (0x030) 0x42abae GetMessageMap
//   35 (0x08c) 0x42ab76 DoDataExchange
//   36 (0x090) 0x406e40, 37 (0x094) 0x406e60 shared helpers
//   49 (0x0c4) 0x42abbe OnInitDialog
//   51 (0x0cc) 0x42d197 OnOK
//   52 (0x0d0) 0x42d1bc OnCancel
//   mfc42 ordinal thunks (slot:ord): 0:3597 5:4425 6:4627 7:4080 8:3079 9:3825 10:3831 11:3830 13:2976
//     14:3081 15:2985 16:3262 17:3136 18:4465 19:3259 20:3147 21:2982 22:5277 23:2124 24:2446 25:5261 26:1727
//     27:5065 28:3749 29:6376 30:2055 31:2648 32:4441 33:4837 34:3798 38:5280 39:4353 40:6374 41:5163 42:2385
//     43:5241 44:4407 45:1775 46:4078 47:6052 48:2514 50:4998 53:5265
// The list bookkeeping is global, not in the object: 0x45ff20 int[] row -> procedure index (-1 = separator),
// 0x45ffac int[] status (0 listed, -1 missing, 1 adjusted); GDI objects in globals 0x460024..0x460040.
struct L_CProcSelDlg {
    /*0x000*/ u8 base_CDialog[0x60];       // [sure] CDialog::CDialog(0x8e, parent) in ctor 0x42a7ef
    /*0x060*/ u8 m_list[0x40];             // [sure] CListBox, DDX 1069 (0x42ab76)
};
LAYOUT_SIZE(L_CProcSelDlg, 0xa0);
LAYOUT_OFFSET(L_CProcSelDlg, m_list, 0x60);

// ============================================================================================
// CStepDlg — see prc.h (L_CStepDlg, size 0x84b0, vtable 0x451db8 slot list there). Not DYNAMIC. ctor
// 0x42d584, dtor 0x42dd67; constructed on the stack by CProcSelDlg::RunSelectedProcedure 0x42b8f2.
// Message map 0x451c98 (BN_CLICKED 0x81..0x85, WM_HSCROLL 0x435b80, WM_CTLCOLOR 0x435152, WM_TIMER 0x42f05b,
// WM_USER+0x64 0x434c47). Its child controls are created in OnInitDialog 0x42e3e7 at ids: buttons 0x81..0x85,
// jump edits 0xa1..0xa5, scroll bars 0x89..0x90, value edits 0x91..0x98, name statics 0x99..0xa0, read-back
// statics 0x99..0x9c (both rows), product edits 0x9a..0x9c [sure, OnInitDialog].
LAYOUT_OFFSET(L_CStepDlg, sliders, 0x88);
LAYOUT_OFFSET(L_CStepDlg, sliderEdits, 0xa8);
LAYOUT_OFFSET(L_CStepDlg, sliderNames, 0xc8);
LAYOUT_OFFSET(L_CStepDlg, readbackValues, 0xe8);
LAYOUT_OFFSET(L_CStepDlg, readbackNames, 0x108);
LAYOUT_OFFSET(L_CStepDlg, productEdits, 0x12c);
LAYOUT_OFFSET(L_CStepDlg, listLog, 0x83ec);
LAYOUT_OFFSET(L_CStepDlg, btnDebug, 0x846c);

// ============================================================================================
// CMSFlexGrid — VC6-generated ActiveX wrapper (src/ui/msflexgrid.h). DECLARE_DYNCREATE: CreateObject
// 0x428250 allocates 0x40 (operator new 0x406d60) and runs the ctor 0x40ad00 (CWnd::CWnd + vtable
// 0x4503d0) [sure]. No data members of its own: every property is an InvokeHelper call (0x4282ce..0x42a0f6).
// CRuntimeClass at 0x451a80 ("CMSFlexGrid"), base classCWnd (0x4282b4). CLSID at 0x450490
// {6262D3A0-531B-11CF-91F6-C2863C385E30} (GetClsid 0x40ad60). Embedded as a member in CExpertDlg +0x2e0
// (dtor 0x410a20 calls 0x40ae00 there), CDcnvPointDlg +0x124, CManualSgDlg, CModelSelDlg.
struct L_CMSFlexGrid {
    /*0x00*/ u8 base_CWnd[0x40];   // [sure] CWnd (m_hWnd at +0x20, read by the inline CWnd wrappers)
};
LAYOUT_SIZE(L_CMSFlexGrid, 0x40);

// COleFont / CPicture / CRowCursor — COleDispatchDriver subclasses returned by value from
// GetFont 0x428a19, GetMouseIcon 0x4297e3, GetPicture 0x4298a4, GetCellPicture 0x4298e9,
// GetDataSource 0x429e5e; one shared ctor 0x42a120 = COleDispatchDriver(pDispatch, TRUE) [sure].
// No vtable (COleDispatchDriver has no virtual functions in MFC 4.2) [likely].
struct L_COleDispatchDriver {
    /*0x00*/ u32 m_lpDispatch;     // [sure] LPDISPATCH
    /*0x04*/ s32 m_bAutoRelease;   // [sure] BOOL (1 from 0x42a120)
};
LAYOUT_SIZE(L_COleDispatchDriver, 0x8);

// Wave 4: the MFC shells of CPasswordDlg, CEtiDlg, CModelSelDlg, CFailureDlg, CMaintenanceDlg, CMpuDlg and
// CViewerDlg (src/ui/DataDlgs.h) are the same original objects whose layouts are recorded in
// layouts/dlgdata.h (L_CPasswordDlg, L_CEtiDlg, L_CModelSelDlg, ...); nothing new to record here.
// CWINDASView vtable slot 62 = 0x4462b9 (empty, `ret 4`: one stack argument); 0x446141 returns +0x1c0.
