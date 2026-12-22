// Original 32-bit layouts of the dlgpreset area: CFactPresetDlg, CFactPresetSimpleDlg, CDownloadTimingDlg,
// CUmtInitDlg, CDcnvPointDlg, CContSgPatternDlg, CControlSgDlg, CManualSgDlg, plus the global CString table
// of CManualSgDlg. Ground truth: constructors (member ctor calls at this+off), DoDataExchange (DDX_Control
// pDX, id, this+off), handlers, in the disassembly of original/windas/windas.exe.bak. See
// docs/rebuild_dlgpreset.md.
//
// Common facts:
// - CDialog (MFC 4.2) is 0x60 bytes: every ctor calls CDialog::CDialog(IDD, parent) and the first member
//   is at this+0x60. [sure for the first-member offset]
// - CWnd-derived control members (CButton/CStatic/CEdit/CScrollBar/CListBox/CProgressCtrl) are 0x40 apart.
//   CMSFlexGrid (ctor 0x40ad00, dtor 0x40ae00) is taken as 0x40 too. [sure: spacing; likely for the grid]
// - Brush and font objects of most of these dialogs are globals, not members (see the per-class notes).
// - All are created on the caller's stack or as a member (CDcnvPointDlg inside CStepDlg): no operator new,
//   so sizes come from the last member. [likely]
// - Vtable: 54 CDialog slots. Overridden slots used here: 1 scalar deleting dtor, 12 GetMessageMap,
//   17 GetEventSinkMap (CDcnvPointDlg only; others keep 0x449638), 35 DoDataExchange,
//   38 PreTranslateMessage (default 0x4495cc), 49 OnInitDialog (default 0x4496ce), 51 OnOK (default 0x4496d4).
//   Slot 52 OnCancel is the CDialog one in all eight. [sure: compared slot by slot]
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------------------
// CFactPresetDlg (IDD 133) — vtable 0x450b30, ctor 0x410b9f, dtor 0x41117e, size 0xc64  [likely: last member]
// vtable: 1 0x415340, 12 0x411b29, 35 0x41169c, 38 0x4145bc, 49 0x411b39, 51 0x413e63
// Not members: brushes are new(8) CBrush in globals 0x45fbf0/ec/e8/e4/e0/dc/d8/d4 (ctor), font CFont global
// 0x45fbb8 ("Courier", ctor 0x410f3b); all state is in globals 0x460590..0x4605d4 / 0x45fbc0..0x45fbf4 and
// 30 CStrings at 0x4605d8 (see layouts/globals.h, app area).
struct L_CFactPresetDlg {
    /*0x000*/ u8  base_CDialog[0x60];  // [sure] CDialog::CDialog(0x85)
    /*0x060*/ s32 m_mode;              // [sure] 0 = PRE list, else AVPRE (0x411b39); set by 0x41cf98 only
    /*0x064*/ u8  m_stTimingLbl[0x40]; // [sure] CStatic DDX 0x436 (0x41169c)
    /*0x0a4*/ u8  m_stRestoreLbl[0x40];// [sure] CStatic DDX 0x433
    /*0x0e4*/ u8  m_stOkLbl[0x40];     // [sure] CStatic DDX 0x434
    /*0x124*/ u8  m_stSaveLbl[0x40];   // [sure] CStatic DDX 0x432
    /*0x164*/ u8  m_btnSave[0x40];     // [sure] CButton DDX 0x402 (OnCtlColor 0x413983 compares it)
    /*0x1a4*/ u8  m_btnRestore[0x40];  // [sure] CButton DDX 0x403
    /*0x1e4*/ u8  m_btnOk[0x40];       // [sure] CButton DDX 1
    /*0x224*/ u8  m_stSync[0x40];      // [sure] CStatic DDX 0x428, text in ShowSignalInfo 0x4133da
    /*0x264*/ u8  m_stModel[0x40];     // [sure] CStatic DDX 0x41b, model name (0x411b39)
    /*0x2a4*/ u8  m_stMarks[0x40];     // [sure] CStatic DDX 0x418, "*" column (0x4137c0)
    /*0x2e4*/ u8  m_stReg[8][0x40];    // [sure] CStatic DDX 0x414,0x413,...,0x40d (reverse order)
    /*0x4e4*/ u8  m_scroll[8][0x40];   // [sure] CScrollBar DDX 0x3f1..0x3ea (reverse: field i at 0x6a4-0x40*i)
    /*0x6e4*/ u8  m_stDispSize[0x40];  // [sure] CStatic DDX 0x404
    /*0x724*/ u8  m_stHFreq[0x40];     // [sure] CStatic DDX 0x406
    /*0x764*/ u8  m_stVFreq[0x40];     // [sure] CStatic DDX 0x407
    /*0x7a4*/ u8  m_stModeNo[0x40];    // [sure] CStatic DDX 0x408
    /*0x7e4*/ u8  m_stSigNo[0x40];     // [sure] CStatic DDX 0x405
    /*0x824*/ u8  m_edit[8][0x40];     // [sure] CEdit DDX 0x400,0x3fe,...,0x3f2 (field i at 0x9e4-0x40*i)
    /*0xa24*/ u8  m_stName[8][0x40];   // [sure] CStatic DDX 0x401,0x3ff,...,0x3f3 (field i at 0xbe4-0x40*i)
    /*0xc24*/ u8  m_listTiming[0x40];  // [sure] CListBox DDX 0x3e9 (ctor 0x4086b0)
};
LAYOUT_SIZE(L_CFactPresetDlg, 0xc64);
LAYOUT_OFFSET(L_CFactPresetDlg, m_mode, 0x60);
LAYOUT_OFFSET(L_CFactPresetDlg, m_scroll, 0x4e4);
LAYOUT_OFFSET(L_CFactPresetDlg, m_edit, 0x824);
LAYOUT_OFFSET(L_CFactPresetDlg, m_listTiming, 0xc24);

// CFactPresetSimpleDlg (IDD 108) — vtable 0x450e60, ctor 0x415740, dtor 0x415cb7, size 0xa5c  [likely]
// vtable: 1 0x418690, 12 0x41651d, 35 0x416165, 38 0x417bc2, 49 0x41652d, 51 = CDialog::OnOK 0x4496d4
// (its "OnOK" 0x418601 is reached only through the message map, button ID 2).
// Shares the focus/selection/min/max/modified globals 0x460590..0x4605d4 with CFactPresetDlg.
struct L_CFactPresetSimpleDlg {
    /*0x000*/ u8  base_CDialog[0x60];  // [sure] CDialog::CDialog(0x6c)
    /*0x060*/ u8  m_stOkLbl[0x40];     // [sure] CStatic DDX 0x434 (0x416165)
    /*0x0a0*/ u8  m_btnOk[0x40];       // [sure] CButton DDX 2
    /*0x0e0*/ u8  m_st404[0x40];       // [sure] CStatic DDX 0x404 (never written)
    /*0x120*/ u8  m_btnSave[0x40];     // [sure] CButton DDX 0x402 (OnCtlColor 0x418351)
    /*0x160*/ u8  m_btnRestore[0x40];  // [sure] CButton DDX 0x403
    /*0x1a0*/ u8  m_stReg[8][0x40];    // [sure] CStatic DDX 0x414..0x40d
    /*0x3a0*/ u8  m_stName[8][0x40];   // [sure] CStatic DDX 0x401,0x3ff,...,0x3f3
    /*0x5a0*/ u8  m_stSaveLbl[0x40];   // [sure] CStatic DDX 0x432
    /*0x5e0*/ u8  m_stRestoreLbl[0x40];// [sure] CStatic DDX 0x433
    /*0x620*/ u8  m_scroll[8][0x40];   // [sure] CScrollBar DDX 0x3f1..0x3ea (field 0 at 0x7e0)
    /*0x820*/ u8  m_edit[8][0x40];     // [sure] CEdit DDX 0x400..0x3f2 (field 0 at 0x9e0)
    /*0xa20*/ ptr32 m_brush[8];        // [sure] CBrush* (new(8)): 0xb4dcf0,0xdcdc64,0xdcb4f0,0xdcb4f0,0xffffc8,
                                       //        0xb4dcf0,0x6464fa,0xff — ctor 0x415ab6..0x415c8b
    /*0xa40*/ u8  m_font[8];           // [sure] CFont (vptr + m_hObject), CreateFont "Courier" (ctor 0x415a31)
    /*0xa48*/ s16 m_values[8];         // [sure] ReadAllValues 0x416aeb / RefreshValues 0x416b79
    /*0xa58*/ u8  unk_a58[2];          // [unknown] not seen used
    /*0xa5a*/ s16 m_savingFromPrompt;  // [sure] = 0 in ctor (0x415c94), tested by OnSave 0x4182a1, never set 1
};
LAYOUT_SIZE(L_CFactPresetSimpleDlg, 0xa5c);
LAYOUT_OFFSET(L_CFactPresetSimpleDlg, m_brush, 0xa20);
LAYOUT_OFFSET(L_CFactPresetSimpleDlg, m_values, 0xa48);
LAYOUT_OFFSET(L_CFactPresetSimpleDlg, m_savingFromPrompt, 0xa5a);

// CDownloadTimingDlg (IDD 144) — vtable 0x4504f0, ctor 0x40ae80, dtor 0x40b720, size 0x160  [likely]
// vtable: 1 0x40b6f0, 12 0x40af97, 35 0x40af18, 49 0x40afa7, 51 0x40b603 (only calls CDialog::OnOK)
// "Display Data" flag is global 0x460548, group count copy global 0x46054c.
struct L_CDownloadTimingDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x90)
    /*0x060*/ u8 m_progress[0x40];     // [sure] CProgressCtrl DDX 0x43e; SetRange/SetPos (0x40afa7, 0x40b074)
    /*0x0a0*/ u8 m_list[0x40];         // [sure] CListBox DDX 0x40e (log)
    /*0x0e0*/ u8 m_btnDisplay[0x40];   // [sure] CButton DDX 0x410
    /*0x120*/ u8 m_btnGo[0x40];        // [sure] CButton DDX 0x40f
};
LAYOUT_SIZE(L_CDownloadTimingDlg, 0x160);
LAYOUT_OFFSET(L_CDownloadTimingDlg, m_btnGo, 0x120);

// CUmtInitDlg (IDD 111) — vtable 0x452050, ctor 0x43fec0, dtor 0x41da60, size 0xe0  [likely]
// vtable: 1 0x440450, 12 0x43ff80, 35 0x43ff31, 49 = CDialog::OnInitDialog 0x4496ce, 51 = CDialog::OnOK
struct L_CUmtInitDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x6f)
    /*0x060*/ u8 m_btnGo[0x40];        // [sure] CButton DDX 0x81 (ctor 0x408630), hidden at end of OnGo 0x43ff90
    /*0x0a0*/ u8 m_progress[0x40];     // [sure] CProgressCtrl DDX 0x457 (ctor 0x40b7b0)
};
LAYOUT_SIZE(L_CUmtInitDlg, 0xe0);
LAYOUT_OFFSET(L_CUmtInitDlg, m_progress, 0xa0);

// CDcnvPointDlg (IDD 153) — vtable 0x4502f8, ctor 0x40a630, dtor 0x40ad70, size 0x16c  [likely]
// vtable: 1 0x40acd0, 12 0x40a753, 17 0x40ac5a GetEventSinkMap, 35 0x40a6d4, 49 0x40a763
// Grid size globals 0x45bab4/0x45bab6, save register 0x46050c, click results 0x4604e8/ec/f0, owner HWND
// holder 0x4604f4 (CStepDlg) are globals.
struct L_CDcnvPointDlg {
    /*0x000*/ u8  base_CDialog[0x60];  // [sure] CDialog::CDialog(0x99)
    /*0x060*/ s16 m_cellW;             // [sure] 0x12c0/(cols+1) in DrawGrid 0x40a7c8
    /*0x062*/ s16 m_cellH;             // [sure] 0xe10/(rows+1)
    /*0x064*/ u8  m_btnClear[0x40];    // [sure] CButton DDX 0x404 (0x40a6d4)
    /*0x0a4*/ u8  m_btnJump[0x40];     // [sure] CButton DDX 0x403
    /*0x0e4*/ u8  m_btnSave[0x40];     // [sure] CButton DDX 0x402 (hidden in OnSave 0x40ab9a)
    /*0x124*/ u8  m_grid[0x40];        // [likely] CMSFlexGrid DDX 0x44e (size assumed)
    /*0x164*/ ptr32 m_self;            // [sure] = this in ctor 0x40a630 (UNSURE why)
    /*0x168*/ s16 m_markCol;           // [sure] MarkPoint 0x40aa6e, 0 in OnInitDialog 0x40a763
    /*0x16a*/ s16 m_markRow;           // [sure]
};
LAYOUT_SIZE(L_CDcnvPointDlg, 0x16c);
LAYOUT_OFFSET(L_CDcnvPointDlg, m_grid, 0x124);
LAYOUT_OFFSET(L_CDcnvPointDlg, m_markRow, 0x16a);

// CContSgPatternDlg (IDD 102) — vtable 0x450180, ctor 0x4087c0, dtor 0x409dc0, size 0x7e0  [likely]
// vtable: 1 0x409d90, 12 0x408d0f, 35 0x408a29, 49 0x408d1f
struct L_CContSgPatternDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x66)
    // [sure] 30 CButtons; DDX order (0x408a29) of the IDs at this+0x60+0x40*k:
    // 0x84 0x89 0x88 0x87 0x86 0x85 0x9e 0x83 0x9d 0x9c 0x9b 0x9a 0x99 0x98 0x97 0x96 0x95 0x94 0x82 0x93
    // 0x92 0x91 0x90 0x8f 0x8e 0x8d 0x8c 0x8b 0x8a 0x81  (Patn1 = 0x81 at +0x7a0, Patn2 = 0x82 at +0x4e0)
    /*0x060*/ u8 m_btn[30][0x40];
};
LAYOUT_SIZE(L_CContSgPatternDlg, 0x7e0);

// CControlSgDlg (IDD 139) — vtable 0x44fb58, ctor 0x406f60, dtor 0x4071a1, size 0x160  [likely]
// vtable: 1 0x408560, 12 0x4073be, 35 0x407342, 38 0x4082d3, 49 0x4073ce, 51 0x408257
// Brushes: new(8) CBrush in globals 0x460580/7c/78/74 (0xdcb4f0), 0x460570 (0xffffc8), 0x46056c (0xdcb4f0);
// 0x45f908 = &SG pattern state (ctor). Selected timing is global 0x4605d0.
struct L_CControlSgDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8b)
    /*0x060*/ u8 m_btnOk[0x40];        // [sure] CButton DDX 1 (0x407342)
    /*0x0a0*/ u8 m_stModel[0x40];      // [sure] CStatic DDX 0x41b
    /*0x0e0*/ u8 m_stSigNo[0x40];      // [sure] CStatic DDX 0x405
    /*0x120*/ u8 m_listTiming[0x40];   // [sure] CListBox DDX 0x3e9
};
LAYOUT_SIZE(L_CControlSgDlg, 0x160);

// CManualSgDlg (IDD 141) — vtable 0x451560, ctor 0x41e16d, dtor 0x415370, size 0xa0  [likely]
// vtable: 1 0x41ea40, 12 0x41e207 (empty map), 35 0x41e1cf, 49 0x41e217
struct L_CManualSgDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8d)
    /*0x060*/ u8 m_grid[0x40];         // [likely] CMSFlexGrid DDX 0x44e (ctor 0x40ad00); size assumed
};
LAYOUT_SIZE(L_CManualSgDlg, 0xa0);

// g_manualSgLabels — 0x45fc40, 87 CStrings (29 rows x {label, value, unit}), static ctor 0x41dbcf,
// atexit dtor 0x41e0ff. Row r: label 0x45fc40+0xc*r, value +4, unit +8. [sure]
// Neighbours: 0x45fc28 CString[5] (0x41e126; [0] = "Information" text from ExecStep 0x4302e2),
// 0x45fc3c s16 information flag (ExecStep). [sure]
struct L_ManualSgRow {
    /*0x0*/ ptr32 label;   // CString (m_pchData)
    /*0x4*/ ptr32 value;
    /*0x8*/ ptr32 unit;
};
struct L_g_manualSgLabels {
    /*0x000*/ L_ManualSgRow row[29];
};
LAYOUT_SIZE(L_ManualSgRow, 0xc);
LAYOUT_SIZE(L_g_manualSgLabels, 0x15c);
