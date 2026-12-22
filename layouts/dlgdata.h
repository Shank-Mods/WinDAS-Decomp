// Original 32-bit layouts of the dlgdata area: the data/service dialogs and the backup (.dat) file records.
// Ground truth: constructors (member ctor calls at this+off), DoDataExchange, handlers in decomp/raw and the
// disassembly of original/windas/windas.exe.bak. See docs/rebuild_dlgdata.md.
//
// Common facts (used by every dialog below):
// - CDialog (MFC 4.2, MFC42.DLL retail) is 0x60 bytes: every dialog ctor calls CDialog::CDialog (ord 324,
//   push IDD) and puts its first member at this+0x60 (CAboutDlg at +0x60 is its own pointer, controls from +0x64).
//   [sure for the offset of the first member]
// - Control members (CButton/CStatic/CListBox/CComboBox/CProgressCtrl) are 0x40 apart: sizeof == 0x40 in MFC 4.2
//   (CWnd with no extra members). [sure: spacing in all ctors]
// - CMSFlexGrid (VB control wrapper, CWnd-derived, ctor 0x40ad00): 0x40 assumed. [likely: no member after it]
// - CFile (ord 354 ctor) is 0x10: vptr, m_hFile, m_bCloseOnDelete, m_strFileName. [sure: MFC 4.2 afx.h]
// - Brushes are NOT members: each ctor does new(8) CBrush(COLORREF) and stores it in a global
//   (0x460580/7c/78/74/70/6c for most dialogs, 0x45fe7c..68 for Maintenance, 0x460038.. for ProcSel).
// - All dialogs are created on the caller's stack (no operator new), so the size comes from the last member.
// - Vtable: 54 CDialog slots (0..53). Overridden slots: 1 = scalar deleting dtor, 12 = GetMessageMap,
//   17 = OnCmdMsg/OnNotify-area slot (FlexGrid event sink dialogs only), 35 = DoDataExchange, 38 = PreTranslateMessage,
//   49 = OnInitDialog, 51 = OnOK, 52 = OnCancel. Entries at slot 54+ after some tables are the next table in .rdata,
//   not part of the dialog vtable [likely: CLoadDataDlg/CMpuDlg/CAboutDlg tables end exactly at 54].
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------------------
// CSaveDataDlg (IDD 136) — vtable 0x451f20, ctor 0x43abd3, dtor 0x43ae13, size 0x1b0  [sure]
// vtable: 1 0x43d790 (scalar del dtor), 12 0x43b06e GetMessageMap, 35 0x43afd8 DoDataExchange,
//         49 0x43b07e OnInitDialog, 51 0x43d71f OnOK, 52 CDialog::OnCancel (MFC thunk)
struct L_CSaveDataDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x88, parent) in ctor
    /*0x060*/ u8 m_btnGo[0x40];        // [sure] CButton, DDX 1039 (0x43afd8), hidden at end of 0x43c6db
    /*0x0a0*/ u8 m_btnDisplay[0x40];   // [sure] CButton, DDX 1040, shown iff g_bDebug
    /*0x0e0*/ u8 m_progress[0x40];     // [sure] CProgressCtrl, DDX 1044, SetPos in 0x43c6db
    /*0x120*/ u8 m_stFileName[0x40];   // [sure] CStatic, DDX 1043, "Save File :" text (0x43b07e)
    /*0x160*/ u8 m_list[0x40];         // [sure] CListBox, DDX 1038, log list
    /*0x1a0*/ u8 m_file[0x10];         // [sure] CFile (ord 354), Open/Write/Close via vtable +0x28/+0x40/+0x54
};
LAYOUT_SIZE(L_CSaveDataDlg, 0x1b0);
LAYOUT_OFFSET(L_CSaveDataDlg, m_file, 0x1a0);

// CLoadDataDlg (IDD 137) — vtable 0x451108, ctor 0x419970, dtor 0x419bb0, size 0x1b0  [sure]
// vtable: 1 0x41ca60, 12 0x419e0b, 35 0x419d75 DoDataExchange, 49 0x419e1b OnInitDialog, 51 0x41c9ed OnOK,
//         52 0x41c903 OnCancel
struct L_CLoadDataDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x89)
    /*0x060*/ u8 m_btnGo[0x40];        // [sure] CButton, DDX 1039
    /*0x0a0*/ u8 m_btnDisplay[0x40];   // [sure] CButton, DDX 1040
    /*0x0e0*/ u8 m_stFileName[0x40];   // [sure] CStatic, DDX 1042, "Load File :" (0x419e1b)
    /*0x120*/ u8 m_progress[0x40];     // [sure] CProgressCtrl, DDX 1041
    /*0x160*/ u8 m_list[0x40];         // [sure] CListBox, DDX 1038
    /*0x1a0*/ u8 m_file[0x10];         // [sure] CFile, Open(path, 0)/Read(+0x3c) in 0x41b858
};
LAYOUT_SIZE(L_CLoadDataDlg, 0x1b0);
LAYOUT_OFFSET(L_CLoadDataDlg, m_file, 0x1a0);

// CExpertDlg (IDD 143) — vtable 0x4509a8, ctor 0x40ec80, dtor 0x410a20, size 0x320  [likely: grid size]
// vtable: 1 0x4109f0, 12 0x40eeba, 17 0x40f92a (event sink map / OnCmdMsg area, FlexGrid events), 35 0x40ed96,
//         49 0x40eeca OnInitDialog, 51 0x40f8bb OnOK
struct L_CExpertDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8f)
    /*0x060*/ u8 m_stMode[0x40];       // [sure] CStatic DDX 1099, "Mode :" / "Select Mode" text (0x40f344, 0x40f93a)
    /*0x0a0*/ u8 m_btn0a0[0x40];       // [sure] CButton DDX 1098 (0x40ed96) (timing edit buttons, DDX 0x40ed96; IDs 1098,1095,..)
    /*0x0e0*/ u8 m_btn0e0[0x40];       // [sure] CButton DDX 1095 (0x40ed96)
    /*0x120*/ u8 m_btn120[0x40];       // [sure] CButton DDX 1093 (0x40ed96)
    /*0x160*/ u8 m_btn160[0x40];       // [sure] CButton DDX 1092 (0x40ed96)
    /*0x1a0*/ u8 m_btn1a0[0x40];       // [sure] CButton DDX 1096 (0x40ed96)
    /*0x1e0*/ u8 m_btn1e0[0x40];       // [sure] CButton DDX 1094 (0x40ed96)
    /*0x220*/ u8 m_btn220[0x40];       // [sure] CButton DDX 1091 (0x40ed96)
    /*0x260*/ u8 m_btn260[0x40];       // [sure] CButton DDX 1090 (0x40ed96)
    /*0x2a0*/ u8 m_btn2a0[0x40];       // [sure] CButton DDX 1097 (0x40ed96) (Hide/ShowTimingEdit 0x4104f0/0x4105a8 toggle these)
    /*0x2e0*/ u8 m_grid[0x40];         // [sure offset, likely size] CMSFlexGrid, DDX 1089
};
LAYOUT_SIZE(L_CExpertDlg, 0x320);
LAYOUT_OFFSET(L_CExpertDlg, m_grid, 0x2e0);

// CMaintenanceDlg (IDD 134) — vtable 0x4516c0, ctor 0x420510, dtor 0x420750, size 0x1e0  [sure]
// vtable: 1 0x421580, 12 0x4209c3, 35 0x420915, 38 0x421526 PreTranslateMessage, 49 0x4209d3, 51 0x42141b
struct L_CMaintenanceDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x86)
    /*0x060*/ u8 m_st060[0x40];        // [sure] CStatic (Monitor ID / Factory ID / 1106 texts, DDX 0x420915)
    /*0x0a0*/ u8 m_st0a0[0x40];        // [sure] CStatic
    /*0x0e0*/ u8 m_st0e0[0x40];        // [sure] CStatic
    /*0x120*/ u8 m_btn120[0x40];       // [sure] CButton (Degauss 1033 / Aging 1034 / Power 1035; enabled from chs+0x858)
    /*0x160*/ u8 m_btn160[0x40];       // [sure] CButton
    /*0x1a0*/ u8 m_btn1a0[0x40];       // [sure] CButton
};
LAYOUT_SIZE(L_CMaintenanceDlg, 0x1e0);

// CFailureDlg (IDD 132) — vtable 0x450f88, ctor 0x4186c0, dtor 0x4188ca, size 0x120  [sure]
// vtable: 1 0x419040, 12 0x418aa8, 35 0x418a59, 38 0x418fe5 PreTranslateMessage, 49 0x418ab8, 51 0x418ebe OnOK
struct L_CFailureDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x84)
    /*0x060*/ u8 m_st060[0x40];        // [sure] CStatic (1073)
    /*0x0a0*/ u8 m_list[0x40];         // [sure] CListBox (1035) failure list
    /*0x0e0*/ u8 m_st0e0[0x40];        // [sure] CStatic
};
LAYOUT_SIZE(L_CFailureDlg, 0x120);

// CMpuDlg (IDD 138) — vtable 0x4519a8, ctor 0x425f70, dtor 0x42618c, size 0x160  [sure]
// vtable: 1 0x428220, 12 0x4263ac, 35 0x42632d, 49 0x4263bc, 51 0x4271cb
struct L_CMpuDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8a)
    /*0x060*/ u8 m_btnGo[0x40];        // [sure] CButton (1039)
    /*0x0a0*/ u8 m_btnDisplay[0x40];   // [sure] CButton (1040)
    /*0x0e0*/ u8 m_progress[0x40];     // [sure] CProgressCtrl (1045)
    /*0x120*/ u8 m_list[0x40];         // [sure] CListBox (1038)
};
LAYOUT_SIZE(L_CMpuDlg, 0x160);

// CViewerDlg (IDD 140) — vtable 0x452180, ctor 0x442060, dtor 0x44227c, size 0x130  [sure]
// vtable: 1 0x443d00, 12 0x442484, 35 0x44241d, 49 0x442494, 52 0x443c5c OnCancel
struct L_CViewerDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8c)
    /*0x060*/ u8 m_list1[0x40];        // [sure] CListBox (1057)
    /*0x0a0*/ u8 m_list2[0x40];        // [sure] CListBox (1058)
    /*0x0e0*/ u8 m_stFileName[0x40];   // [sure] CStatic (1059)
    /*0x120*/ u8 m_file[0x10];         // [sure] CFile (ord 354), ViewFile 0x4430bc reads the .dat
};
LAYOUT_SIZE(L_CViewerDlg, 0x130);

// CAboutDlg (IDD 100) — vtable 0x4523cc, ctor 0x444009, dtor 0x444c20 (slot 1), size 0x264  [sure]
// vtable: 1 0x444c20, 12 0x4442a1, 35 0x4441c4, 38 0x44459e PreTranslateMessage, 49 0x444312 OnInitDialog,
//         51 0x44445f OnOK
struct L_CAboutDlg {
    /*0x000*/ u8    base_CDialog[0x60]; // [sure] CDialog::CDialog(0x64)
    /*0x060*/ ptr32 m_pRelease;         // [sure] calloc(0x33, GetReleaseCount(1)) in 0x444312; records of 0x33 bytes
    /*0x064*/ u8    m_stIcon[0x40];     // [sure] CStatic 1107: right-click opens CPasswordDlg -> CEtiDlg (0x44459e)
    /*0x0a4*/ u8    m_stVersion[0x40];  // [sure] CStatic 1101 "WinDAS Version " + last release record
    /*0x0e4*/ u8    m_stSw2[0x40];      // [sure] CStatic 1081, hidden switch SW2 (bit 2)
    /*0x124*/ u8    m_stSw1[0x40];      // [sure] CStatic 1080, hidden switch SW1 (bit 1)
    /*0x164*/ u8    m_btnLog[0x40];     // [sure] CButton 1083 -> OnLog 0x444538
    /*0x1a4*/ u8    m_btnDeb[0x40];     // [sure] CButton 1082 -> OnDeb 0x444487
    /*0x1e4*/ u8    m_stDebug[0x40];    // [sure] CStatic 1084 "Debug ON"/"Debug OFF"
    /*0x224*/ u8    m_stLog[0x40];      // [sure] CStatic 1066 "Log open"/"Log close"
};
LAYOUT_SIZE(L_CAboutDlg, 0x264);
LAYOUT_OFFSET(L_CAboutDlg, m_pRelease, 0x60);
LAYOUT_OFFSET(L_CAboutDlg, m_stLog, 0x224);

// CConfigDlg (IDD 131) — vtable 0x44f768, ctor 0x405edb, dtor 0x406d00 (slot 1), size 0x160  [sure]
// vtable: 1 0x406d00, 12 0x406317, 35 0x406298, 49 0x406327 OnInitDialog, 51 0x406b22 OnOK, 52 0x406c94 OnCancel
// (expert unlock: ECS port 0 "NON", SG 7 "QD-801_232", SG port 0 "NON" -> g_bExpert = 1)
struct L_CConfigDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x83)
    /*0x060*/ u8 m_cbSgName[0x40];     // [sure] CComboBox 1001, table 0x45f888
    /*0x0a0*/ u8 m_cbSgPort[0x40];     // [sure] CComboBox 1002, table 0x45f860
    /*0x0e0*/ u8 m_cbSgIsaNo[0x40];    // [sure] CComboBox 1003, table 0x45f838
    /*0x120*/ u8 m_cbEcsPort[0x40];    // [sure] CComboBox 1000, table 0x45f810
};
LAYOUT_SIZE(L_CConfigDlg, 0x160);

// CModelSelDlg (IDD 130) — vtable 0x451860, ctor 0x422a55, dtor 0x422dd3, size 0x160  [likely: grid size]
// vtable: 1 0x424700, 12 0x423082, 17 0x423c45 (FlexGrid event sink), 35 0x423018 DoDataExchange,
//         38 0x42460c PreTranslateMessage, 49 0x423092 OnInitDialog, 51 0x423809 OnOK, 52 0x4237f6 OnCancel
struct L_CModelSelDlg {
    /*0x000*/ u8    base_CDialog[0x60]; // [sure] CDialog::CDialog(0x82)
    /*0x060*/ ptr32 m_pModels;          // [sure] calloc(count, 0x80) in ctor; model records of 0x80 bytes (FillGrid 0x42312f)
    /*0x064*/ u8    unk_064[0x6];       // [unknown] not seen used
    /*0x06a*/ s16   m_nModels;          // [sure] ModelDb_GetCount in ctor
    /*0x06c*/ ptr32 m_pLookup1;         // [sure] LoadLookups 0x42381c / freed in dtor
    /*0x070*/ s16   m_nLookup1;         // [sure] count for 0x6c (record size 0xc, +10 in calloc)
    /*0x072*/ u8    pad_072[0x2];       // [sure] alignment
    /*0x074*/ ptr32 m_pLookup2;         // [sure] (record size 0x16)
    /*0x078*/ s16   m_nLookup2;         // [sure]
    /*0x07a*/ u8    pad_07a[0x2];
    /*0x07c*/ ptr32 m_pLookup3;         // [sure] (record size 0xc)
    /*0x080*/ s16   m_nLookup3;         // [sure]
    /*0x082*/ u8    pad_082[0x2];
    /*0x084*/ ptr32 m_pLookup4;         // [sure] (record size 0xc)
    /*0x088*/ s16   m_nLookup4;         // [sure]
    /*0x08a*/ u8    unk_08a[0x6];       // [unknown]
    /*0x090*/ s16   m_nRows;            // [sure] = m_nModels in ctor
    /*0x092*/ s16   m_nUnused092;       // [sure: a member, not padding] two shorts at +0x90/+0x94 leave no
                                        // alignment gap under VC6, so a 2-byte member sits here; never read or
                                        // written in the class code (0x422a55..0x424700). Name unknown.
    /*0x094*/ s16   m_nDisplay;         // [sure] rows in the display table: = ModelDb_BuildDisplayTable in FillGrid
                                        // 0x42312f (resort 0), = n otherwise; loop bound of FillGrid and the three
                                        // Sort* functions (0x423c55/0x423ecb/0x424144). (Wave 1 called it m_nSelected.)
    /*0x096*/ u8    pad_096[0x2];
    /*0x098*/ ptr32 m_pOrder;           // [sure] calloc'd short index array, filled 0..n-1, sorted by Sort* functions
    /*0x09c*/ ptr32 m_pOrderCur;        // [likely] copy of m_pOrder in ctor
    /*0x0a0*/ u8    m_st0a0[0x40];      // [sure] CStatic
    /*0x0e0*/ u8    m_list[0x40];       // [sure] CListBox
    /*0x120*/ u8    m_grid[0x40];       // [sure offset, likely size] CMSFlexGrid
};
LAYOUT_SIZE(L_CModelSelDlg, 0x160);
LAYOUT_OFFSET(L_CModelSelDlg, m_nModels, 0x6a);
LAYOUT_OFFSET(L_CModelSelDlg, m_pOrder, 0x98);
LAYOUT_OFFSET(L_CModelSelDlg, m_nDisplay, 0x94);

// CEtiDlg (IDD 110) — vtable 0x4506c8, ctor 0x40eb10, dtor 0x40ec30, size 0xa4  [sure]
// vtable: 1 0x40ec00, 12 0x40eba7 GetMessageMap (map 0x4506a8, no entries), 35 0x40eb6f DoDataExchange,
//         49 0x40ebb7 OnInitDialog; 51/52 CDialog::OnOK/OnCancel (0x4496d4/0x4496e6)
struct L_CEtiDlg {
    /*0x000*/ u8  base_CDialog[0x60];   // [sure] CDialog::CDialog(0x6e)
    /*0x060*/ f32 m_hours;              // [sure] fld [this+0x60] in 0x40ebb7 -> sprintf "%-10.1f" -> static 1109;
                                        // set by CAboutDlg::PreTranslateMessage 0x44459e before DoModal
    /*0x064*/ u8  m_stHours[0x40];      // [sure] CStatic (DDX 1109)
};
LAYOUT_SIZE(L_CEtiDlg, 0xa4);
LAYOUT_OFFSET(L_CEtiDlg, m_hours, 0x60);

// CPasswordDlg (IDD 109) — vtable 0x451ac0, ctor 0x42a4e0, dtor 0x42a53f, size 0xa4  [sure]
// vtable: 1 0x42a690, 12 0x42a5cb (map 0x451aa0, no entries), 35 0x42a593, 49 CDialog::OnInitDialog,
//         51 0x42a5db OnOK, 52 0x42a669 OnCancel
struct L_CPasswordDlg {
    /*0x000*/ u8  base_CDialog[0x60];   // [sure] CDialog::CDialog(0x6d)
    /*0x060*/ s16 m_ok;                 // [sure] = 1 in OnOK 0x42a5db when the edit text is "GET_ETI", = 0 in OnCancel
                                        // 0x42a669; not set by the ctor; read by CAboutDlg 0x44459e
    /*0x062*/ u8  pad_062[0x2];         // [sure] alignment (CEdit at +0x64)
    /*0x064*/ u8  m_edit[0x40];         // [sure] CEdit (DDX 1108), ctor 0x415620
};
LAYOUT_SIZE(L_CPasswordDlg, 0xa4);
LAYOUT_OFFSET(L_CPasswordDlg, m_ok, 0x60);

// CProcSelDlg (IDD 142) — vtable 0x451be8, ctor 0x42a7ef, dtor 0x42aa01, size 0xa0  [sure]
// vtable: 1 0x42d2e0, 12 0x42abae, 35 0x42ab76, 49 0x42abbe OnInitDialog, 51 0x42d197 OnOK, 52 0x42d1bc OnCancel
// The ctor also creates the global CFont at 0x460040 (CreateFont(0xf,3,..,0x190,..,"Courier")) and brushes at
// 0x460038/0x460034/...; none are members.
struct L_CProcSelDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] CDialog::CDialog(0x8e)
    /*0x060*/ u8 m_list[0x40];         // [sure] CListBox 1069 (procedure list)
};
LAYOUT_SIZE(L_CProcSelDlg, 0xa0);

// ---------------------------------------------------------------------------------------------------------
// Backup file (.dat) written by CSaveDataDlg::SaveFromMonitor 0x43c6db, read by CLoadDataDlg::LoadToMonitor
// 0x41b858 and CViewerDlg::ViewFile 0x4430bc. Text, no line breaks, no block table: the layout follows the
// model's .std block list. Verified byte-exact against the owner's Fw900.dat (14637 bytes, G1W.std).  [sure]

// File header: 3 x 16 bytes, each CString::Format("%-15s", s).Left(15) + NUL.
struct L_BackupHeader {
    /*0x00*/ char model[16];     // [sure] g_strModelName ("GDM-FW900      \0"); Load: strcmp, Yes/No if different
    /*0x10*/ char mdlFile[16];   // [sure] g_strMdlFile ("3536.mdl       \0"); read, never checked
    /*0x20*/ char stdFile[16];   // [sure] chs+0 std file name ("G1W.std        \0"); Load refuses if different
};
LAYOUT_SIZE(L_BackupHeader, 0x30);

// Block label, one per std block (special "SP" blocks only when n > 0): strcpy(buf, Format("=%-14s", name)),
// Write(buf, 16). Load checks only label[0] == '='.
struct L_BackupLabel {
    /*0x00*/ char text[16];      // [sure] "=" + name padded to 14 + NUL (name of 15+ chars: 16 bytes, no NUL)
};
LAYOUT_SIZE(L_BackupLabel, 0x10);

// Row header, before each row of a std block with rows > 0: "=Mode = %-5d" (13 chars) + NUL, written from the
// label buffer, so bytes 14..15 are left over from the block label. Load compares the first 4 chars ("=Mod").
struct L_BackupRowHeader {
    /*0x00*/ char text[14];      // [sure] "=Mode = 0    \0"
    /*0x0e*/ char stale[2];      // [sure] leftover label bytes 14..15 (" \0" for names of up to 13 chars)
};
LAYOUT_SIZE(L_BackupRowHeader, 0x10);

// One register value: sprintf("%5d", (short)v) truncated to 5 bytes (so -32768..-10000 lose the last digit),
// or "=err=" for a failed read; then "  ". Registers flagged -1 are saved as 0, -99 as 1 (single page only).
struct L_BackupValue {
    /*0x0*/ char value[5];       // [sure] "  149", "=err="
    /*0x5*/ char sep[2];         // [sure] "  "
};
LAYOUT_SIZE(L_BackupValue, 7);

// File = L_BackupHeader, then per std block:
//   rows == 0: L_BackupLabel, n x L_BackupValue
//   rows  > 0: L_BackupLabel, rows x (L_BackupRowHeader, n x L_BackupValue)   (a failed read here writes nothing)
//   name "SP<t>..": if n > 0: L_BackupLabel, then values as SaveBlockType<t> (0x43c18d/0x43bd2f/0x43b8b5/0x43b43b)

// ---------------------------------------------------------------------------------------------------------
// Globals of the wave 3 dialogs (owned by layouts/globals.h; listed here for the dialogs that use them)  [sure]
//   0x45f934 s32 gridRow, 0x45f938 s32 gridCol, 0x45f93c s16 keyCode: CExpertDlg::OnKeyDownGrid 0x41067b /
//     OnKeyPressGrid 0x410816. 0x45f940 s32[5][30] expert table (stride 0x78), 0x45fb98 s32 selected mode,
//     0x459b24 s32 OnSync counter (initial -1, never read).
//   0x45fe64 u32 power state, 0x45fe60 u32 aging state (CMaintenanceDlg 0x4209d3/0x421067/0x421220/0x42141b);
//     brushes 0x45fe7c..0x45fe68.
//   0x4606d8 s32 "model differs" answered, 0x4606dc s32 selected block line (CViewerDlg 0x442494/0x442784).
//   0x45fee8 s16 FillGrid header row count (max(m_nModels, 20)), 0x45feec model display table (CModelSelDlg).
//   0x46058e s16 flag: CFailureDlg skips MonitorEnter/ExitService when nonzero (0x418ab8 / 0x418ebe).
//   0x45fe80 CString[26] g_msgFileNames (CMsgFile, prc area).
