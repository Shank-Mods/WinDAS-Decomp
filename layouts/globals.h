// Global data of windas.exe (.data / .bss), as far as known. Owned by the app area.
// One entry per global: address, type, size, meaning, confidence, evidence.
// Sizes marked "<=" are bounded by the next known global. Other areas' notes (NAMES.md, docs/rebuild_*.md)
// are the source for entries outside the app area; corrections welcome.
#pragma once
#include "layout_common.h"

struct L_GlobalVar {
    u32 address;
    u32 size;          // bytes (0 = unknown)
    const char* type;
    const char* name;
    const char* confidence;
    const char* note;
};

static const L_GlobalVar kWindasGlobals[] = {
    // ---- SG layer (docs/rebuild_sg.md, sg_ctrl.h) ----
    {0x45e4f0, 4,     "int",            "g_vtgCard",        "sure",   ".data initial 1; VTG card handle"},
    {0x45e4f8, 0,     "SgTiming",       "g_sgTiming",       "sure",   "current SG timing, initial \"VGA Graphics\" (size: see layouts/sg.h)"},
    {0x45e5e8, 0xc,   "int[3]",         "g_sgPatternState", "sure",   "pattern, color (initial 3), inverse; CSgCtrl::GetSgPatternState 0x43ec0a"},
    // ---- static CString tables (NAMES.md) ----
    {0x45f810, 0x28,  "CString[10]",    "g_ecsPortNames",   "sure",   "NON, COM1..; static ctor 0x405e16"},
    {0x45f838, 0x28,  "CString[10]",    "g_sgIsaNames",     "sure",   "NON, ISA1, Default, ISA3..; 0x405d42"},
    {0x45f860, 0x28,  "CString[10]",    "g_sgPortNames",    "sure",   "NON, COM1..COM5; 0x405c6e"},
    {0x45f888, 0x3c,  "CString[15]",    "g_sgNames",        "sure",   "VG-819 .. VG-802_PCI, END, 3 x empty; $E1..$E4 0x405b40/0x405b4f/0x405c35/0x405c47 (sg_names.h)"},
    {0x45f8c4, 0x34,  "u32[13]",        "s_emptyWords",     "likely", "zeroed .bss words used as \"\" by the four ConfigDlg tables: 0x45f8c4/c8/cc (sg names), d0/d4/d8 (sg ports), dc..e8 (ISA), ec/f0/f4 (ECS ports)"},
    // ---- app area ----
    {0x45f8f8, 0x10,  "char[16] (<=0x18)", "g_savedTimingName", "likely", "PRE timing 7 name saved by MdlEnterSgMode 0x43f69b, restored by 0x43f820 (strcpy of a 16-byte name); 0x45f910 is the \"\" string"},
    {0x45f910, 1,     "char[]",         "s_empty",          "sure",   "\"\" used as a blank log line by DownloadPresetTimings 0x40b074"},
    {0x45f918, 4,     "int",            "gEcsLoggingOn",    "sure",   "EcsSetLogging 0x40e9e2 / EcsIsLogging 0x40e9d2"},
    {0x45f920, 0x10,  "CFile",          "g_ecsLogFile",     "sure",   "ecs.log / ecs2.log; static ctor 0x40d93f (MFC 4.2 CFile = 0x10: vtbl, m_hFile, m_bCloseOnDelete, m_strFileName)"},
    {0x45f930, 4,     "int",            "g_ecsType",        "sure",   "1 = ECS, else ECS2; EcsSetType 0x40eaac / EcsGetType 0x40eac1"},
    {0x45f940, 0x258, "int[5][30]",     "g_presetValues",   "sure",   "[register k][mode i]: ReadReg(chs+0xe8[k]) per preset in CExpertDlg::OnTimingEdit 0x40f344 (stride 0x78 per k)"},
    {0x45fbc4, 0x20,  "int[8]",         "g_factPresetValues","likely","CFactPresetDlg::ReadAllValues 0x41308b (prc/dlgpreset areas)"},
    {0x45feec, 4,     "ModelDisplayRow*", "g_modelDisplayRows", "likely", "0xAA-byte rows built by ModelDb_BuildDisplayTable, freed by 0x4258cb (NAMES.md calls the object below g_modelDisplayTable)"},
    {0x45fef0, 4,     "CModelDisplayTable", "g_modelDisplayTable", "sure", "vtable-only object, vtable 0x45193c; $E1..$E4 0x422a16/0x422a25/0x422a34/0x422a46"},
    {0x45fef4, 0x20,  "CString[8]",     "g_unusedModelNames","sure",  "\"CPD-G200(U/C)  D99 ...\" x4, END, E200, OEM, END; no reader; $E2 0x42296f (data/model_names.h)"},
    {0x46009c, 0x60,  "CString[24]",    "g_prcButtonLabels","sure",   "NON, OK, CANCEL, READJUST ... HIGH, LOW; $E2 InitPrcButtonLabels 0x42d3ed, $E4 0x42d56c (prc/PrcButtonLabels.h)"},
    {0x460548, 4,     "int",            "g_downloadListShown","sure",  "dword cmp/mov at 0x40b5c0/0x41c91d/0x4270fb/0x43d64f (OnDisplayData x4) and 0x40afcd/0x419e4b/0x4263e2/0x43b0ae (OnInitDialog x4)"},
    {0x46054c, 4,     "int",            "g_groupCount",     "sure",   "GetGroupCount copy in 0x40b074 / 0x40f344"},
    {0x460550, 4,     "int",            "g_nUserModes",     "sure",   "NEXT_U_MODE read by 0x40f344, clamped 0..30"},
    {0x46055c, 4,     "CString",        "g_strDataFilePath","sure",   "0x43ab8f"},
    {0x460560, 4,     "CString",        "g_strDataFileName","sure",   "0x43ab8f"},
    {0x460574, 4,     "HBRUSH",         "g_brush2",         "guess",  "CControlSgDlg::OnCtlColor 0x4081a0"},
    {0x460580, 4,     "HBRUSH",         "g_brush1",         "guess",  "CControlSgDlg::OnCtlColor 0x4081a0"},
    {0x460584, 2,     "short",          "gKeyCheckResult",  "sure",   "HASP check result (must be 2); removed with the dongle code"},
    {0x460586, 2,     "short",          "gHaspDocValue",    "likely", "HASP query 0x929 at the end of the doc ctor 0x444d08 (removed)"},
    {0x46058c, 2,     "short",          "g_procMode",       "sure",   "1 Procedure, 2 Touch up, 3 DCnv"},
    {0x46058e, 2,     "short",          "gUnrelatedStateFlag","likely","0 in the doc ctor 0x444d08"},
    {0x460592, 2,     "short",          "g_focusState",     "likely", "CFactPresetDlg::NextField 0x413f47 / CStepDlg 0x4373b8"},
    {0x4605c8, 2,     "short",          "g_curItem",        "likely", "CFactPresetDlg::StepValue 0x412a87"},
    {0x4605d8, 0x78,  "CString[30]",    "g_regNameStrings", "likely", "default-constructed (0x43d8cb); used only by CFactPresetDlg as \"*\" marks beside preset timings (0x411b39, 0x4122cb, 0x4137c0): proposed g_factPresetMarks"},
    {0x460650, 4,     "CString",        "g_strPrcDir",      "guess",  "prefix of every prc path"},
    {0x460654, 4,     "CString",        "g_strPrcPath",     "sure",   "ProcSel / LoadPrc"},
    {0x460658, 4,     "CString",        "g_strMdlFile",     "sure",   "registry PREV_file; SaveLastModelToRegistry 0x43e828 / LoadPrevModelFromRegistry 0x43e88a"},
    {0x46065c, 4,     "CString",        "g_strModelName",   "sure",   "registry PREV_KV; same functions; OnFactPreset 0x41cf98 compares it"},
    {0x460660, 4,     "StdBlock*",      "g_stdBlock",       "sure",   "CGlobals::SetStd 0x43d97b = pStd->GetData()"},
    {0x460664, 4,     "ChsFailure*",    "g_chsFailure",     "sure",   "SetChassisGlobals 0x43d9a0 = chs+0x2b8"},
    {0x460668, 4,     "short*",         "g_chsThunkRegs",   "sure",   "SetChassisGlobals = chs+0x81c; the 30 CContSgPatternDlg registers"},
    {0x46066c, 4,     "short*",         "g_chsItems",       "sure",   "SetChassisGlobals = chs+0x12c (item table)"},
    {0x460670, 4,     "ChsTimingTable*","g_chsTiming",      "sure",   "SetChassisGlobals = chs+0x14"},
    {0x460674, 4,     "ChsBlock*",      "g_chsBlock",       "sure",   "SetChassisGlobals = pChs->GetData(); enter list chs+0x610 used by MonitorEnterService 0x43dab2"},
    {0x460678, 4,     "MdlTiming*",     "g_mdlTimings",     "sure",   "CGlobals::SetMdl 0x43da07 = mdl+0x18"},
    {0x46067c, 4,     "MdlBlock*",      "g_mdlBlock",       "sure",   "CGlobals::SetMdl"},
    {0x460680, 4,     "CMdlData*",      "g_pMdl",           "sure",   "CGlobals::SetMdl / GetMdl 0x43da7b"},
    {0x460684, 4,     "CChsData*",      "g_pChs",           "sure",   "SetChassisGlobals / GetChs 0x43da6b"},
    {0x460688, 4,     "CStdData*",      "g_pStd",           "sure",   "CGlobals::SetStd / GetStd 0x43da5b"},
    {0x46068c, 4,     "int",            "g_chsIndex",       "guess",  "CGlobals::SetChsIndex 0x43d95c / GetChsIndex 0x43da4b; meaning unknown"},
    {0x460690, 4,     "CEcsMonitor*",   "g_pEcs",           "sure",   "CGlobals::SetEcs 0x43d93d (from CWINDASView::OnInitialUpdate 0x445e2a); NOT updated by ReopenEcsPort 0x445308"},
    {0x460694, 2,     "short",          "g_bExpert",        "sure",   "InitInstance 0x443daa: CheckExpertFile()==1 or srvkey.key opens"},
    {0x460696, 2,     "short",          "g_bDebug",         "likely", "About-box Debug button; DownloadPresetTimings shows \"Display Data\" iff set"},
    {0x460698, 2,     "short",          "g_bEcsLinkFailed", "sure",   "MonitorEnterService 0x43dab2 (comm failure, no-key path)"},
    {0x4606b4, 4,     "int",            "g_sgPort",         "sure",   "registry SG_PORT"},
    {0x4606b8, 4,     "int",            "g_sgType",         "sure",   "registry SG_NAME (8 MANUAL, 9 eVilla, ...)"},
    {0x4606bc, 4,     "int",            "g_sgIsaNo",        "sure",   "registry SG_ISANO"},
    {0x4606c0, 4,     "int",            "g_sgDebug",        "guess",  "SgSetDebug 0x43f626"},
    {0x4606d0, 4,     "int",            "g_jobState",       "guess",  "CStepDlg::ResetJobRegs 0x435348"},
    {0x4606e0, 0xc4,  "CWINDASApp (<=0xc8)", "theApp",      "sure",   "_StaticCtor_theApp 0x443d7a; size = sizeof(CWinApp) MFC 4.2 (guess 0xc4)"},
    {0x4607a4, 2,     "short",          "g_aboutSwitchBits","sure",   "About box SW1/SW2 bits (Deb / Log buttons)"},
    {0x4607a8, 4,     "CWINDASDoc*",    "g_pDoc",           "sure",   "set first thing in the doc ctor 0x444d08; ReloadCurrentModel 0x43e7f9 uses it"},
};

static_assert(sizeof(kWindasGlobals) / sizeof(kWindasGlobals[0]) > 0, "globals table");
