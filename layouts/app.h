// Original layouts, app area: CWINDASApp, CWINDASDoc, CGlobals and the small vtable-only helpers, the
// Cont SG / Download Timing dialogs whose logic the app area rebuilt, and the release / help file records.
// CEcsMonitor / CEcsBus / CEcsPort are in layouts/ecs.h; the chs/std/mdl blocks in the data area's header.
// Globals: layouts/globals.h.
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------
// CWINDASApp — vtable 0x452328 (message map 0x452258), ctor 0x443d4a, dtor 0x444c00  [sure]
// Static object theApp at 0x4606e0 (_StaticCtor_theApp 0x443d7a: mov ecx, 0x4606e0; call 0x443d4a).
// No members of its own: the ctor only calls CWinApp::CWinApp(NULL) (0x449a82) and stores the vtable.
// Size: sizeof(CWinApp) of MFC 4.2. [unknown exactly] Upper bound 0xC8: the next global, g_pDoc, is at
// 0x4607a8 = 0x4606e0 + 0xC8.
// vtable slots (from the MFC CWinApp order): slot 22 = InitInstance 0x443daa [sure, docs/map.md]; the rest
// are CWinApp's.
struct L_CWINDASApp {
    /*0x000*/ u8 base_CWinApp[0xC4];   // [guess] MFC 4.2 CWinApp size 0xC4 (not verified from a sizeof site)
};

// ---------------------------------------------------------------------------------------------
// CWINDASDoc — vtable 0x452500 (message map 0x4524c8), ctor 0x444d08, dtor 0x4451ad, size 0x78  [sure]
// Size: CreateObject 0x444c70 calls operator new(0x78) (FUN_00406d60(0x78)) then the ctor.
// Base CDocument (MFC 4.2): 0x54 bytes [likely] — the first member the ctor touches is +0x54, and the four
// CString members it constructs (0x44955a) are +0x68..+0x74.
// vtable: slot 2 = Serialize 0x4453ed [sure, docs/map.md]; OnNewDocument 0x4453cd is the CDocument
// OnNewDocument slot [likely]. Message map: ID_FILE_OPEN 0xE101 -> OnFileOpen 0x445402.
struct L_CWINDASDoc {
    /*0x000*/ u8    base_CDocument[0x54]; // [likely] MFC 4.2 CDocument
    /*0x054*/ ptr32 pEcs;      // [sure] CEcsMonitor*: new(0x85c) + 0x40b870 in ctor 0x444d08; deleted first
                               //        in 0x4451ad; replaced in ReopenEcsPort 0x445308
    /*0x058*/ ptr32 pMdl;      // [sure] CMdlData*  (ctor 0x444d08, LoadModel 0x44559e)
    /*0x05c*/ ptr32 pChs;      // [sure] CChsData*
    /*0x060*/ ptr32 pStd;      // [sure] CStdData*
    /*0x064*/ u8    unk_064[4];// [unknown] not written by the ctor; no reader found
    /*0x068*/ ptr32 strMdlFile;// [sure] CString: model file "3549.mdl" (LoadModel arg; OnFileOpen title+".mdl";
                               //        LoadPrevModelFromRegistry 0x43e88a / SaveLastModelToRegistry 0x43e828)
    /*0x06c*/ ptr32 strChsFile;// [sure] CString: from mdl block +0 (LoadModel)
    /*0x070*/ ptr32 strBusFile;// [sure] CString: std block +0x3fec, "No bus Files" clears it
    /*0x074*/ ptr32 strStdFile;// [sure] CString: from chs block +0
};
LAYOUT_SIZE(L_CWINDASDoc, 0x78);
LAYOUT_OFFSET(L_CWINDASDoc, pEcs, 0x54);
LAYOUT_OFFSET(L_CWINDASDoc, strMdlFile, 0x68);
LAYOUT_OFFSET(L_CWINDASDoc, strStdFile, 0x74);

// ---------------------------------------------------------------------------------------------
// CGlobals — vtable 0x451ff8, ctor 0x43d912, dtor 0x43d929, size 8  [sure]
// Stack helper whose methods set/read the program globals (0x43d93d..0x43daa1). NOTE: NAMES.md gives
// vtable 0x451eb4 for this class; the ctor 0x43d912 stores 0x451ff8 (0x451eb4 is CReleaseFile's).
struct L_CGlobals {
    /*0x000*/ ptr32 vtbl;      // [sure] 0x451ff8 (0x43d91c)
    /*0x004*/ s32   state;     // [sure] SetState 0x43da8b writes [this+4]; GetState 0x43daa1; SetEcs/SetChsIndex
                               //        store 0 here
};
LAYOUT_SIZE(L_CGlobals, 0x8);

// Vtable-only stack helpers (ctor stores the vtable, dtor restores it, no members): size 4  [sure]
struct L_VtableOnly { /*0x000*/ ptr32 vtbl; };
LAYOUT_SIZE(L_VtableOnly, 0x4);
// CReleaseFile        vtable 0x451eb4  ctor 0x439d50 dtor 0x439d67 (scalar deleting 0x43aab0)
// CHelpTextFile       vtable 0x451060  ctor 0x4192f0 dtor 0x419307 (scalar deleting 0x4197e0); a member
//                     of CMainFrame at +0xc4 (CMainFrame ctor; table ptr at frame+0xc0, count short at +200)
// CMdlSelCya          vtable 0x44f6b8  ctor 0x404330 dtor 0x404347
// CNibbleCodec        vtable 0x44f6c0  ctor 0x4050c0 dtor 0x4050d7
// CMdlSelCmm          vtable 0x44f6c8  ctor 0x405530 dtor 0x405547
// CMdlSelCus          vtable 0x450258  ctor 0x40a020 dtor 0x40a037
// CMdlSelMai          vtable 0x45179c  ctor 0x422350 dtor 0x422367
// CModelDb            vtable 0x451938  ctor 0x424730 dtor 0x424747
// CModelDisplayTable  vtable 0x45193c  ctor 0x4258a0 dtor 0x4258b7
// CServiceKey         vtable 0x451a98  ctor 0x42a140 dtor 0x42a157
// CSgModeGuard        vtable 0x45200c  ctor 0x43f670 dtor 0x43f687
// Wave 3 notes on these vtable-only classes:
//  - CServiceKey: FindServiceKeyFile 0x42a16b..0x42a4a8 is a non-virtual __thiscall member (ecx stored at
//    ebp-0x288, `ret 4`); 0x42a2d3 ("FindServiceKeyFile2") is only its second loop. Frame 0x280 bytes +
//    EH: CFileFind ebp-0x158, CNibbleCodec ebp-0x138, drive letters ebp-0x134[256], GetLogicalDriveStrings
//    buffer ebp-0x258[255], root "X:\\" ebp-0x260, path ebp-0x34[32], CFile ebp-0x270 (0x10 bytes).
//    Scalar deleting dtor 0x42a4b0 (slot 0) [sure].
//  - CSgModeGuard: 0x43f983 is a non-virtual member with one stack argument (`ret 4`) that only counts a
//    short at ebp-4 from 0 to 15 (proposed EmptyLoop15). Scalar deleting dtor 0x43f9c0 (slot 0) [likely].
//  - CModelDisplayTable: one static instance at 0x45fef0 ($E1..$E4 0x422a16/0x422a25/0x422a34/0x422a46).
// CModelSelDlg fields read by the model-select handler 0x4244b8 (layout owned by layouts/dlgdata.h):
//  +0x060 ptr32 model records (ModelRecord[], 0x80 each; +0x2c comType) [sure], +0x06a s16 record count
//  [sure], +0x0a0 control whose window text gets the model name [sure: SetWindowTextA], +0x120 CMSFlexGrid
//  (GetRow 0x42858c) [sure].

// ---------------------------------------------------------------------------------------------
// CContSgPatternDlg — dialog 102 "Cont SG", vtable 0x450180, message map 0x44fe90, ctor 0x4087c0,
// dtor 0x409dc0 (scalar deleting 0x409d90), size 0x7e0  [likely]
// Base CDialog (MFC 4.2) 0x60 [sure: the first DDX_Control member is +0x60]. 30 CButton members of 0x40
// each (CWnd size in MFC 4.2) [sure: DDX_Control offsets in DoDataExchange 0x408a29 step by 0x40, last at
// +0x7a0]. Size 0x60 + 30 * 0x40 = 0x7e0 (no member after the last button seen) [likely].
// The member order is NOT the id order (from DoDataExchange): offset -> control id ("Patn" = id - 128):
//   0x060 0x84  0x0a0 0x89  0x0e0 0x88  0x120 0x87  0x160 0x86  0x1a0 0x85  0x1e0 0x9e  0x220 0x83
//   0x260 0x9d  0x2a0 0x9c  0x2e0 0x9b  0x320 0x9a  0x360 0x99  0x3a0 0x98  0x3e0 0x97  0x420 0x96
//   0x460 0x95  0x4a0 0x94  0x4e0 0x82  0x520 0x93  0x560 0x92  0x5a0 0x91  0x5e0 0x90  0x620 0x8f
//   0x660 0x8e  0x6a0 0x8d  0x6e0 0x8c  0x720 0x8b  0x760 0x8a  0x7a0 0x81
// vtable: slot 1 = scalar deleting dtor 0x409d90, slot 35 = DoDataExchange 0x408a29, slot 49 =
// OnInitDialog 0x408d1f. Handlers OnPatn1..30 0x40978b..0x409d51 (BN_CLICKED ids 129..158).
struct L_CContSgPatternDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure] MFC 4.2 CDialog
    /*0x060*/ u8 buttons[30][0x40];    // [sure] CButton, order above
};
LAYOUT_SIZE(L_CContSgPatternDlg, 0x7e0);

// ---------------------------------------------------------------------------------------------
// CDownloadTimingDlg — dialog 144 "Download Timing Data", vtable 0x4504f0, message map 0x4504a0,
// ctor 0x40ae80, dtor 0x40b720 (scalar deleting 0x40b6f0), size 0x160  [likely]
// Members from DoDataExchange 0x40af18 and DownloadPresetTimings 0x40b074; size = last member + 0x40.
// vtable: slot 35 DoDataExchange 0x40af18, slot 49 OnInitDialog 0x40afa7, slot 51 OnOK 0x40b603.
struct L_CDownloadTimingDlg {
    /*0x000*/ u8 base_CDialog[0x60];   // [sure]
    /*0x060*/ u8 progress[0x40];       // [sure] CProgressCtrl id 1086 (SetPos in 0x40b074)
    /*0x0a0*/ u8 list[0x40];           // [sure] CListBox id 1038 (log lines, LogList_Add 0x408760)
    /*0x0e0*/ u8 btnDisplay[0x40];     // [sure] CButton id 1040 "Display Data" (shown iff g_bDebug)
    /*0x120*/ u8 btnGo[0x40];          // [sure] CButton id 1039 "Go" (hidden after the download)
};
LAYOUT_SIZE(L_CDownloadTimingDlg, 0x160);

// ---------------------------------------------------------------------------------------------
// windas.rls / wincat.rls / serv.exp record, 0x34 bytes on disk  [sure]
// GetReleaseCount 0x439fbb = len / 0x34 - 1; ReadReleaseRecords 0x439d7b reads 0x34-byte records but
// stores them at a 0x33-byte stride (calloc(0x33, n) in InitInstance 0x443daa).
struct L_ReleaseHeader {               // record 0 (WriteReleaseRecords 0x43a1cd)
    /*0x000*/ s32 count;               // [sure] number of records incl. this one
    /*0x004*/ s32 year, month, day, hour, minute;   // [sure] CTime at write time
    /*0x018*/ u8  unk_018[0x1c];       // [sure] uninitialised stack bytes when written by 0x43a1cd
};
LAYOUT_SIZE(L_ReleaseHeader, 0x34);
struct L_ReleaseRecord {               // records 1..n
    /*0x000*/ char version[15];        // [sure] "1.690.126" (title suffix in InitInstance)
    /*0x00f*/ char author[16];         // [sure] GetLastReleaseInfo 0x43a596 copies out+0xf
    /*0x01f*/ char date[20];           // [sure] "2002/11/01 12:42", out+0x1f
    /*0x033*/ u8   flag;               // [likely] '1' on every record but the last (0); no reader found
};
LAYOUT_SIZE(L_ReleaseRecord, 0x34);

// dashlp.txt / catshlp.txt record, 0x96 bytes  [sure]
// CHelpTextFile::GetCount 0x419513 = len / 0x96; OnFactPreset 0x41cf98 tests kind == 0x15, strcmp(rec+2,
// g_strModelName), MessageBox(rec+0x16).
struct L_HelpTextRecord {
    /*0x000*/ s16  kind;               // [sure] 0x15 = Factory Preset help
    /*0x002*/ char model[20];          // [sure]
    /*0x016*/ char text[0x80];         // [sure]
};
LAYOUT_SIZE(L_HelpTextRecord, 0x96);

// ---------------------------------------------------------------------------------------------
// Current-timing record in the model block (mdl+0xfb8), written by CModel::SelectTiming 0x420190 and read
// by the SG layer as SgModelTiming. Offsets from 0x420190.  [sure]
struct L_MdlCurTiming {
    /*0x000*/ char name[16];           // [sure] strcpy(timing name)
    /*0x010*/ char resolution[16];     // [sure] sprintf("%4d x %-4d", h[5], v[5])
    /*0x020*/ s16  modeNo;             // [sure] timing number (default PRE no. for 201)
    /*0x022*/ u8   unk_022[2];         // [unknown] not written
    /*0x024*/ f32  f[9];               // [sure] dot clock, fH*1000, 6 horizontal times (us), fV
    /*0x048*/ s16  v[12];              // [sure] v[0..5] vertical, v[6..8] sync (SoG/separate/composite),
                                       //        v[9..11] flags 0x39..0x3b of the timing
};
LAYOUT_SIZE(L_MdlCurTiming, 0x60);
