#include "stdafx.h"
#include "apphost.h"
#include "WINDAS.h"
#include <cstring>
#include <map>
#include <memory>
#include <vector>

void CWinDasHost::MonitorEnterService() { windas::MonitorEnterService(); }
void CWinDasHost::MonitorExitService() { windas::MonitorExitService(); }
void CWinDasHost::MonitorPowerOn() { windas::MonitorPowerOn(); }
void CWinDasHost::MonitorPowerOff() { windas::MonitorPowerOff(); }
void CWinDasHost::MonitorUmtOnOffA() { windas::MonitorUmtOnOffA(); }
void CWinDasHost::RunStdSequenceA() { windas::RunStdSequenceA(); }
void CWinDasHost::RunStdSequenceB() { windas::RunStdSequenceB(); }
void CWinDasHost::MdlEnterSgMode(short which) { windas::MdlEnterSgMode(which); }
void CWinDasHost::MdlExitSgMode(short which) { windas::MdlExitSgMode(which); }

int CWinDasHost::ModelSelectTiming(short no) {
    if (!windas::g_app.pMdl) return 0;
    return windas::ModelSelectTiming(*windas::g_app.pMdl, no);
}

int CWinDasHost::DownloadPresetTimings() {
    // Only reachable from CDownloadTimingDlg::OnGo, which sets the view for its lifetime.
    if (!m_dlView) return 0;
    return windas::DownloadPresetTimings(*m_dlView);
}

void CWinDasHost::Sleep(int ms) { ::Sleep((DWORD)ms); }
void CWinDasHost::ShowMessage(const std::string& text) { UiMessageBox(text, 0); }

int CWinDasHost::EcsType() const { return windas::EcsGetType(); }
bool CWinDasHost::EcsLinkFailed() const { return windas::g_app.bEcsLinkFailed != 0; }
bool CWinDasHost::ProcedureOpen() const {
    return windas::g_app.unrelatedStateFlag != 0 || theApp.m_prcGlobals.procOpen != 0;
}
bool CWinDasHost::DebugMode() const { return windas::g_app.bDebug != 0; }
std::string CWinDasHost::ModelName() const { return windas::g_app.strModelName; }

windas::CSgCtrl& CWinDasHost::Sg() {
    // CSgCtrl only refers to the program-wide SG state, driver and host owned by theApp.
    static std::unique_ptr<windas::CSgCtrl> sg;
    if (!sg) sg.reset(new windas::CSgCtrl(theApp.m_sgState, theApp.m_sgDriver, *AsSgHost(theApp.m_sgHost)));
    return *sg;
}

std::string CWinDasHost::LastReleaseText() {
    windas::CReleaseFile rf;
    const short n = windas::GetReleaseCount(1);
    if (n <= 0) return std::string();   // DEVIATION: the original reads before a NULL buffer here
    // calloc(0x33, n) in the original (+1: see windas::ReadReleaseRecords). The original never frees it
    // (leak, kept at dlg+0x60); DEVIATION: freed here.
    std::vector<BYTE> buf((size_t)n * windas::kReleaseSlotSize + 1, 0);
    windas::ReadReleaseRecords(buf.data(), 1, n);
    const char* last = reinterpret_cast<const char*>(buf.data() + (n - 1) * windas::kReleaseSlotSize);
    return std::string(last, strnlen(last, windas::kReleaseSlotSize));
}

std::vector<CWinDasHost::ReleaseRow> CWinDasHost::ReleaseRecords() {
    std::vector<ReleaseRow> rows;
    windas::CReleaseFile rf;
    const short n = windas::GetReleaseCount(1);   // -1 with a message box when windas.rls is missing
    if (n <= 0) return rows;
    std::vector<BYTE> buf((size_t)n * windas::kReleaseSlotSize + 1, 0);
    windas::ReadReleaseRecords(buf.data(), 1, n);
    // The original passes buf + k*0x33 + off to CMSFlexGrid::SetText, i.e. up to the first NUL.
    // DEVIATION: the read stops at the end of the slot as well.
    auto field = [&](int k, int off) {
        const char* p = reinterpret_cast<const char*>(buf.data() + k * windas::kReleaseSlotSize + off);
        return std::string(p, strnlen(p, windas::kReleaseSlotSize - off));
    };
    for (int k = 0; k < n; ++k) rows.push_back(ReleaseRow{field(k, 0), field(k, 0xf), field(k, 0x1f)});
    return rows;
}

short CWinDasHost::SgGetType() { return Sg().GetSgType(); }

void CWinDasHost::SgLoadTimingFromModel() {
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    if (!m) return;   // (ModelReady() is checked before the dialogs open)
    windas::SgModelTiming t;
    std::memcpy(&t, m->curTiming, sizeof t);
    Sg().SgLoadTimingFromModel(t);
}

void CWinDasHost::SgSetTimingModeNo(int modeNo) { Sg().GetSgTiming().modeNo = modeNo; }
void CWinDasHost::SgOutput() { Sg().SgOutput(); }

void CWinDasHost::EcsSetType(short comType) { windas::EcsSetType((int)comType); }

void CWinDasHost::SaveLastModelToRegistry(const std::string& modelName, const std::string& mdlFile) {
    windas::g_app.strModelName = modelName;
    windas::g_app.strMdlFile = mdlFile;
    windas::SaveLastModelToRegistry();
}

void CWinDasHost::ReloadCurrentModel() { windas::ReloadCurrentModel(); }

void CWinDasHost::SgReopen(int sgName, int sgPort, int sgIsa) {
    windas::CSgCtrl& sg = Sg();
    sg.SgClose();
    sg.SetSgName(sgName);
    sg.SetSgPort(sgPort);
    sg.SetSgIsaNo(sgIsa);
    sg.SgOpen();
    sg.SgInit();
}

void CWinDasHost::ReopenEcsPort(int port) {
    if (windas::g_app.pDoc) windas::g_app.pDoc->ReopenEcsPort(port);
}

bool CWinDasHost::ModelReady() const {
    const windas::AppGlobals& g = windas::g_app;
    return g.pEcs && g.pStd && g.stdBlock && g.pChs && g.chsBlock && g.pMdl && g.mdlBlock;
}

CWinDasHost& UiHost() {
    static CWinDasHost host;
    return host;
}

HBRUSH UiBrush(COLORREF color) {
    static std::map<COLORREF, std::unique_ptr<CBrush>> brushes;
    std::unique_ptr<CBrush>& b = brushes[color];
    if (!b) b.reset(new CBrush(color));
    return (HBRUSH)b->GetSafeHandle();
}

CFont& UiCourierFont() {
    // The rebuild's g_fontFactPreset (CFont 0x45fbb8):
    // static-init glue of g_fontFactPreset ($E1 init = $E2 + $E3, $E2 CFont::CFont, $E3 atexit($E4), $E4 CFont::~CFont):
    // Original: 0x410b60 (compiler-generated: $E1 _StaticInit_g_fontFactPreset)
    // Original: 0x410b6f (compiler-generated: $E2 _StaticCtor_g_fontFactPreset)
    // Original: 0x410b7e (compiler-generated: $E3 _StaticAtexit_g_fontFactPreset)
    // Original: 0x410b90 (compiler-generated: $E4 _StaticDtor_g_fontFactPreset)
    static CFont font;
    if (!font.GetSafeHandle()) font.CreateFont(15, 3, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0x30, "Courier");
    return font;
}

void UiNoModelMessage() {
    UiMessageBox("No model data is loaded, so this dialog cannot be opened.\n(WinDAS rebuild message)",
                 MB_ICONEXCLAMATION);
}
