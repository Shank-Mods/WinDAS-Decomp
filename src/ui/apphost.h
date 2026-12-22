// The Windows host object of the dialog logic (rebuild glue, no original counterpart).
//
// The portable dialog classes reach the rest of the program through small interfaces:
//   dlgpreset: windas::IPresetHost                       (preset_dlg_common.h)
//   dlgdata:   windas::IMonitorOps, IReleaseInfo, IConfigOps, IServiceSgOps, IModelSelOps
//              (dlg_common.h, service_dlgs.h, model_sel_dlg.h)
// In the original these are the CGlobals helpers, CModel::SelectTiming, DownloadPresetTimings,
// CWINDASDoc::ReopenEcsPort and a few globals. They are implemented ONCE here, over src/core/app
// (monitor_ops, g_app, CWINDASDoc). The two dialog areas' headers cannot be included in the same
// translation unit (both define kIDOK.. as enumerators in namespace windas), so each area's shell file
// has a tiny adapter that forwards to UiHost(); no logic lives in the adapters.
#pragma once
#include "winhost.h"
#include <string>
#include <vector>

class CWinDasHost {
public:
    // ---- CGlobals helpers (app/monitor_ops) ----
    void MonitorEnterService();          // 0x43dab2 (sets g_app.bEcsLinkFailed)
    void MonitorExitService();           // 0x43ded7
    void MonitorPowerOn();               // 0x43e21d
    void MonitorPowerOff();              // 0x43e299
    void MonitorUmtOnOffA();             // 0x43e42c
    void RunStdSequenceA();              // 0x43e540
    void RunStdSequenceB();              // 0x43e69b
    void MdlEnterSgMode(short which);    // 0x43f69b
    void MdlExitSgMode(short which);     // 0x43f820
    int  ModelSelectTiming(short no);    // 0x420190 CModel::SelectTiming on g_pMdl
    // 0x40b074 DownloadPresetTimings, with the controls of the open CDownloadTimingDlg (SetDownloadView).
    int  DownloadPresetTimings();
    void SetDownloadView(windas::IDownloadTimingView* v) { m_dlView = v; }

    // ---- environment ----
    void Sleep(int ms);
    void ShowMessage(const std::string& text);   // AfxMessageBox(text, 0, 0)

    // ---- globals ----
    int  EcsType() const;                // 0x45f930 EcsGetType()
    bool EcsLinkFailed() const;          // 0x460698
    bool ProcedureOpen() const;          // 0x46058e (CStepDlg open)
    bool DebugMode() const;              // 0x460696
    std::string ModelName() const;       // 0x46065c
    windas::CSgCtrl& Sg();               // the CSgCtrl the dialogs use (stack object in the original)

    // ---- SG steps of the Failure / Maintenance OnInitDialog (IServiceSgOps, MANUAL SG only) ----
    short SgGetType();                   // CSgCtrl::GetSgType 0x43eb6b
    void SgLoadTimingFromModel();        // 0x43e95b with the model block's current timing (mdl+0xfb8)
    void SgSetTimingModeNo(int modeNo);  // *(int*)(SgGetTiming() + 0x20) = modeNo
    void SgOutput();                     // 0x43efa8

    // ---- Model Sel (IModelSelOps) ----
    void EcsSetType(short comType);      // 0x40eaac
    // 0x43e828 with the name / .mdl file the dialog selected (g_strModelName / g_strMdlFile set first).
    void SaveLastModelToRegistry(const std::string& modelName, const std::string& mdlFile);
    void ReloadCurrentModel();           // 0x43e7f9 -> CWINDASDoc::LoadModel(doc+0x68)

    // ---- About / Config / Expert ----
    std::string LastReleaseText();       // CAboutDlg::OnInitDialog's windas.rls read (0x439fbb, 0x439d7b)
    // All windas.rls records (GetReleaseCount(1) + ReadReleaseRecords(buf, 1, n)), the fields
    // CExpertDlg::OnReleaseVer shows: version +0, editor +0xf, date +0x1f of each 0x33-byte slot.
    struct ReleaseRow { std::string version, editor, date; };
    std::vector<ReleaseRow> ReleaseRecords();
    void SgReopen(int sgName, int sgPort, int sgIsa);   // CConfigDlg::OnOK: SgClose, SetSg*, SgOpen, SgInit
    void ReopenEcsPort(int port);        // CWINDASDoc 0x445308 (/noport: still no COM port)

    // Rebuild guard: the dialogs dereference the loaded model objects (g_pEcs, chs, std, mdl).
    bool ModelReady() const;

private:
    windas::IDownloadTimingView* m_dlView = nullptr;
};

CWinDasHost& UiHost();

// One cached brush per colour (the original creates CBrush objects in the dialog constructors and in
// some OnCtlColor handlers; DEVIATION, as for CStepDlg/CProcSelDlg: created once, never leaked).
HBRUSH UiBrush(COLORREF color);

// The dialog font of CFactPresetDlg / CFactPresetSimpleDlg (0x45fbb8 / this+0xa40):
// CreateFont(15, 3, 0, 0, 400, 0,0,0,0,0,0,0, 0x30, "Courier") (FUN_00415560 = inline CFont::CreateFont).
CFont& UiCourierFont();

// "No model data" message for the rebuild guard above (DEVIATION: the original always has the objects).
void UiNoModelMessage();
