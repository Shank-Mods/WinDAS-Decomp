// Monitor-level operations of windas.exe: free functions that drive g_pEcs with register handles taken
// from the loaded chassis (.chs item table, enter/exit-service lists), standard (.std sequences) and
// model (.mdl) data. All of them use g_app (see app_globals.h); call SetAppGlobalsFromDoc first.
//
// Message boxes go to g_app.host; texts are the original strings byte for byte.
#pragma once
#include "app/app_globals.h"
#include <string>

namespace windas {

// ---- service mode, power, key lock ----

// Original: 0x43dab2 MonitorEnterService
// Writes the chassis enter-service list (chs+0x610). The HASP dongle gate at 0x43db37 is removed: this
// is the key-present path (docs/notes_license_logging.md). Sets g_app.bEcsLinkFailed.
void MonitorEnterService();
// Original: 0x43ded7 MonitorExitService
void MonitorExitService();
// Original: 0x43e21d MonitorPowerOn
int MonitorPowerOn();
// Original: 0x43e299 MonitorPowerOff
int MonitorPowerOff();
// Original: 0x43e318 MonitorKeyOnOffA (key lock released: '!' register -> 0, else 1)
void MonitorKeyOnOffA();
// Original: 0x43e3a2 MonitorKeyOnOffB (key lock set: '!' register -> 1, else 0)
void MonitorKeyOnOffB();
// Original: 0x43e42c MonitorUmtOnOffA
void MonitorUmtOnOffA();
// Original: 0x43e4b6 MonitorUmtOnOffB
void MonitorUmtOnOffB();
// Original: 0x43e540 RunStdSequenceA (std+0x00)
void RunStdSequenceA();
// Original: 0x43e69b RunStdSequenceB (std+0x50)
void RunStdSequenceB();

// ---- current model ----

// Original: 0x43e7f9 ReloadCurrentModel: LoadModel(g_pDoc->m_mdlFile)
void ReloadCurrentModel();
// Original: 0x43e828 SaveLastModelToRegistry: doc+0x68 = g_strMdlFile; PREV_KV, PREV_file
void SaveLastModelToRegistry();
// Original: 0x43e88a LoadPrevModelFromRegistry: g_strModelName/g_strMdlFile from PREV_KV/PREV_file;
// doc+0x68 = g_strMdlFile
void LoadPrevModelFromRegistry();

// Original: 0x420190 CModel::SelectTiming(short timingNo)
// Fills the model block's current-timing record (mdl+0xfb8, laid out as SgModelTiming) from PRE timing
// no (1..99), ADJ timing no-100 (101..199) or, for 201 (0xC9), the model's default PRE timing. Returns 1.
// (CModel is CMdlData: `this+4` is the model block.)
int ModelSelectTiming(CMdlData& mdl, short timingNo);

// Original: 0x43f69b FUN_0043f69b (proposed MdlEnterSgMode(short which))
// which 0/1 selects mdl SPECIAL word spA[0][1] / spA[0][2]: 0 = write the register list spB[which]
// (5 handles, 5 values), 7 = save PRE timing 7's name and replace it with "Can not use".
void MdlEnterSgMode(short which);
// Original: 0x43f820 FUN_0043f820 (proposed MdlExitSgMode(short which)): list spC[which] / restore name.
void MdlExitSgMode(short which);

// Empty helper object around MdlEnter/ExitSgMode (vtable 0x45200c); kept for structure.
class CSgModeGuard {
public:
    // Original: 0x43f670 CSgModeGuard::CSgModeGuard
    CSgModeGuard();
    // Original: 0x43f687 CSgModeGuard::~CSgModeGuard
    ~CSgModeGuard();
    // Original: 0x43f983 _StaticCtor_15Objects (NAMES.md, guess; not a static initialiser: it is a
    // __thiscall member with one argument (ret 4), no callers, in SgMode.cpp right after MdlExitSgMode).
    // Proposed name CSgModeGuard::EmptyLoop15: `for (short i = 0; i < 15; i++) {}` and nothing else.
    void EmptyLoop15(int unused);
};

// Original: 0x40b616 FUN_0040b616 (GetMpuDataForCurrentStdEntry)
// Finds the std MPU block (rows == 0) whose register block is the high byte of chs item 0x0c
// (NEXT_U_MODE) and returns the model's MPU_DATA value for its low byte.
short GetMpuDataForCurrentStdEntry();

// ---- preset timings ----

// Controls of CDownloadTimingDlg (dialog 144) that DownloadPresetTimings touches.
enum DownloadTimingCtl : int {
    IDC_DLT_LIST     = 1038,   // +0xa0 LISTBOX (log)
    IDC_DLT_GO       = 1039,   // +0x120 "Go"
    IDC_DLT_DISPLAY  = 1040,   // +0xe0 "Display Data"
    IDC_DLT_PROGRESS = 1086,   // +0x60 msctls_progress32
};

class IDownloadTimingView {
public:
    virtual ~IDownloadTimingView() = default;
    virtual void SetProgress(int pos) = 0;                  // CProgressCtrl::SetPos on 1086
    virtual void ShowControl(int id, bool show) = 0;        // ShowWindow(SW_SHOW / SW_HIDE)
    virtual void AddLog(const std::string& line) = 0;       // LB_INSERTSTRING(-1) on 1038
};

// Original: 0x40b074 DownloadPresetTimings (CDownloadTimingDlg method; OnGo 0x40b5a6 calls it)
// Writes every PRE timing of the current model into the monitor's preset table, then the preset count,
// Restore (ECS2 only), NEXT_U_MODE and Service Save. Returns 1.
int DownloadPresetTimings(IDownloadTimingView& view);

// The register part of CExpertDlg::OnTimingEdit (0x40f344): read NEXT_U_MODE into g_app.nUserModes
// (clamped to 0..30), then for each mode set the group arg B and read the 5 preset registers into
// g_app.presetValues[k][mode]. Returns the number of modes. The grid filling stays in the dialog.
int UploadPresetTimings();
// Text the original puts in the grid cell for preset register k with value v (0x40f344).
std::string PresetCellText(int k, int v);

// ---- ETI ----

// The elapsed-time-indicator read inside CAboutDlg::PreTranslateMessage (0x44459e, inline there):
// ECS2: (upper << 16) | lower, with no service mode; ECS: MonitorEnterService, read, MonitorExitService,
// (upper << 8) | lower. Returns the raw value; the dialog shows (float)value / 2.0 hours.
int ReadEtiRaw();

} // namespace windas
