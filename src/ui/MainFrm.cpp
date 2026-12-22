#include "stdafx.h"
#include "MainFrm.h"
#include "WINDAS.h"
#include "dialogs.h"
#include "ProcSelDlg.h"
#include "StepDlg.h"
#include <cstdlib>
#include <cstring>

// Original: 0x41cb00 CMainFrame::CreateObject
// Original: 0x41cb71 CMainFrame::GetRuntimeClass
// Original: 0x41cb67 CMainFrame::_GetBaseClass
IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

// Message map 0x4511f8, same order as the original.
// Original: 0x41cb8b CMainFrame::GetMessageMap
// Original: 0x41cb81 CMainFrame::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_CREATE()                                                      // 0x41cdb2
    ON_COMMAND(ID_MODEL_SEL, &CMainFrame::OnModelSel)                   // 0x8003 -> 0x41cec8
    ON_COMMAND(ID_CONFIG, &CMainFrame::OnConfig)                        // 0x8004 -> 0x41cf30
    ON_COMMAND(ID_FACT_PRESET, &CMainFrame::OnFactPreset)               // 0x8005 -> 0x41cf98
    ON_COMMAND(ID_CONT_SG, &CMainFrame::OnContSg)                       // 0x8006 -> 0x41d13d
    ON_COMMAND(ID_FAILURE, &CMainFrame::OnFailure)                      // 0x8009 -> 0x41d26a
    ON_COMMAND(ID_MAINTENANCE, &CMainFrame::OnMaintenance)              // 0x8007 -> 0x41d2d2
    ON_COMMAND(ID_PROCEDURE, &CMainFrame::OnProcedure)                  // 0x8008 -> 0x41d33a
    ON_COMMAND(ID_LOAD_DATA, &CMainFrame::OnLoadData)                   // 0x800B -> 0x41d41c
    ON_COMMAND(ID_SAVE_DATA, &CMainFrame::OnSaveData)                   // 0x800C -> 0x41d484
    ON_COMMAND(ID_VIEWER, &CMainFrame::OnViewer)                        // 0x800D -> 0x41d4ec
    ON_COMMAND(ID_MPU, &CMainFrame::OnMpu)                              // 0x800E -> 0x41d554
    ON_COMMAND(ID_TOUCH_UP, &CMainFrame::OnTouchUp)                     // 0x8012 -> 0x41d3ab
    ON_COMMAND(ID_EXPERT, &CMainFrame::OnExpert)                        // 0x8010 -> 0x41d5bc
    ON_UPDATE_COMMAND_UI(ID_EXPERT, &CMainFrame::OnUpdateExpert)        // 0x8010 -> 0x41d624
    ON_WM_KEYDOWN()                                                     // 0x41d656
    ON_COMMAND(ID_DCNV, &CMainFrame::OnDcnv)                            // 0x8013 -> 0x41d67f
    ON_UPDATE_COMMAND_UI(ID_DCNV, &CMainFrame::OnUpdateDcnv)            // 0x8013 -> 0x41d6f0
    ON_UPDATE_COMMAND_UI(ID_FAILURE, &CMainFrame::OnUpdateFailure)      // 0x8009 -> 0x41d895
    ON_UPDATE_COMMAND_UI(ID_FACT_PRESET, &CMainFrame::OnUpdateFactPreset) // 0x8005 -> 0x41d907
    ON_UPDATE_COMMAND_UI(ID_MAINTENANCE, &CMainFrame::OnUpdateMaintenance) // 0x8007 -> 0x41d93e
    ON_COMMAND(ID_UMT_INIT, &CMainFrame::OnUmtInit)                     // 0x8015 -> 0x41d975
    ON_UPDATE_COMMAND_UI(ID_UMT_INIT, &CMainFrame::OnUpdateUmtInit)     // 0x8015 -> 0x41d9d8
END_MESSAGE_MAP()

// Original: 0x41cb9b CMainFrame::CMainFrame
CMainFrame::CMainFrame() {
    // The HASP seed call (result only stored in DAT_00460588) is dropped with the dongle code.
    windas::CHelpTextFile helpFile;   // +0xc4 helper object
    m_nHelp = windas::HelpText_GetCount(1);
    if (m_nHelp < 1) {
        m_pHelp = nullptr;
    } else {
        m_pHelp = static_cast<BYTE*>(calloc(m_nHelp, windas::kHelpRecSize));
        windas::HelpText_Read(reinterpret_cast<windas::HelpTextRecord*>(m_pHelp), m_nHelp, 1);
    }
}

// Original: 0x41cd18 CMainFrame::~CMainFrame
// Original: 0x41da30 (compiler-generated: CMainFrame scalar deleting destructor: call ~CMainFrame; if (flags & 1) CObject::operator delete 0x406d40)
CMainFrame::~CMainFrame() {
    if (m_pHelp) free(m_pHelp);
}

// Original: 0x41cdb2 CMainFrame::OnCreate
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) {
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1) return -1;
    if (!m_wndToolBar.CreateEx(this, 0x800 /*TBSTYLE_FLAT*/, 0x50402834, CRect(0, 0, 0, 0),
                               AFX_IDW_TOOLBAR) ||
        !m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
        return -1;
    // File menu: remove item 5 ("UMT Init") and item 4 (its separator), by position.
    CMenu* file = CMenu::FromHandle(::GetSubMenu(::GetMenu(m_hWnd), 2));
    ::RemoveMenu(file->m_hMenu, 5, MF_BYPOSITION);
    ::RemoveMenu(file->m_hMenu, 4, MF_BYPOSITION);
    return 0;
}

// Original: 0x41ce7a CMainFrame::PreCreateWindow
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs) {
    if (!CFrameWnd::PreCreateWindow(cs)) return FALSE;
    cs.x = 0;
    cs.y = 0;
    cs.cx = 800;
    cs.cy = 600;
    return TRUE;
}

// Original: 0x41cec8 CMainFrame::OnModelSel
void CMainFrame::OnModelSel() { RunModelSelDlg(this); }

// Original: 0x41cf30 CMainFrame::OnConfig
void CMainFrame::OnConfig() { RunConfigDlg(this); }

// Original: 0x41cf98 CMainFrame::OnFactPreset
void CMainFrame::OnFactPreset() {
    windas::CSgCtrl sg = theApp.Sg();
    for (short i = 0; i < m_nHelp; ++i) {
        const BYTE* rec = m_pHelp + i * windas::kHelpRecSize;
        short kind;
        std::memcpy(&kind, rec, sizeof kind);
        if (kind == 0x15 && strcmp(reinterpret_cast<const char*>(rec + 2),
                                   windas::g_app.strModelName.c_str()) == 0) {
            ::MessageBoxA(m_hWnd, reinterpret_cast<const char*>(rec + 0x16), NULL, 0);
            return;
        }
    }
    if (sg.GetSgType() == 9) {   // eVilla
        RunFactPresetSimpleDlg(this);
    } else {
        RunFactPresetDlg(this, 0);   // +0x60 word set to 0 before DoModal (local_1678)
    }
}

// Original: 0x41d13d CMainFrame::OnContSg
void CMainFrame::OnContSg() {
    windas::CSgCtrl sg = theApp.Sg();
    if (sg.GetSgType() == 8) {   // MANUAL
        CString msg;
        msg.Format("This mode lets you choose the patterns and colors generated by the Signal Generator.\n"
                   "You must select a generator first from the Setup Menu.");
        AfxMessageBox(msg, 0, 0);
    } else if (sg.GetSgType() == 9) {
        RunContSgPatternDlg(this);
    } else {
        RunControlSgDlg(this);
    }
}

// Original: 0x41d26a CMainFrame::OnFailure
void CMainFrame::OnFailure() { RunFailureDlg(this); }

// Original: 0x41d2d2 CMainFrame::OnMaintenance
void CMainFrame::OnMaintenance() { RunMaintenanceDlg(this); }

// Original: 0x41d33a CMainFrame::OnProcedure
void CMainFrame::OnProcedure() {
    g_procMode = 1;
    CProcSelDlg dlg(this);
    dlg.DoModal();
}

// Original: 0x41d3ab CMainFrame::OnTouchUp
void CMainFrame::OnTouchUp() {
    g_procMode = 2;
    CProcSelDlg dlg(this);
    dlg.DoModal();
}

// Original: 0x41d67f CMainFrame::OnDcnv
void CMainFrame::OnDcnv() {
    g_procMode = 3;
    CProcSelDlg dlg(this);
    dlg.DoModal();
}

// Original: 0x41d41c CMainFrame::OnLoadData
void CMainFrame::OnLoadData() { RunLoadDataDlg(this); }

// Original: 0x41d484 CMainFrame::OnSaveData
void CMainFrame::OnSaveData() { RunSaveDataDlg(this); }

// Original: 0x41d4ec CMainFrame::OnViewer
void CMainFrame::OnViewer() { RunViewerDlg(this); }

// Original: 0x41d554 CMainFrame::OnMpu
void CMainFrame::OnMpu() { RunMpuDlg(this); }

// Original: 0x41d975 CMainFrame::OnUmtInit
void CMainFrame::OnUmtInit() { RunUmtInitDlg(this); }

// Original: 0x41d5bc CMainFrame::OnExpert
void CMainFrame::OnExpert() { RunExpertDlg(this); }

// Original: 0x41d624 CMainFrame::OnUpdateExpert
void CMainFrame::OnUpdateExpert(CCmdUI* pCmdUI) { pCmdUI->Enable(windas::g_app.bExpert != 0); }

// Original: 0x41d656 CMainFrame::OnKeyDown
void CMainFrame::OnKeyDown(UINT, UINT, UINT) { Default(); }

// Original: 0x41d6f0 CMainFrame::OnUpdateDcnv
void CMainFrame::OnUpdateDcnv(CCmdUI* pCmdUI) {
    pCmdUI->Enable(FALSE);
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    if (!m) return;   // rebuild guard: OnInitialUpdate has not run yet
    for (short i = 0; i < m->nTup && i < 5; ++i) {   // DEVIATION: capped at the 5-entry table
        CString name;
        name.Format("%s", windas::FieldString(m->tup[i], 16).c_str());
        CString path = CString(g_strPrcDir.c_str()) + "\\" + name + ".PRC";
        if (path.Right(8) == "dcnv.PRC") {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
}

// Original: 0x41d895 CMainFrame::OnUpdateFailure
void CMainFrame::OnUpdateFailure(CCmdUI* pCmdUI) {
    windas::CGlobals g;
    const windas::ChsFailure* f = windas::g_app.chsFailure;
    pCmdUI->Enable(f && *reinterpret_cast<const short*>(f) != 0);
}

// Original: 0x41d907 CMainFrame::OnUpdateFactPreset
void CMainFrame::OnUpdateFactPreset(CCmdUI* pCmdUI) {
    const windas::ChsBlock* c = windas::g_app.chsBlock;
    pCmdUI->Enable(c && c->menuFlags[1][1] != 0);
}

// Original: 0x41d93e CMainFrame::OnUpdateMaintenance
void CMainFrame::OnUpdateMaintenance(CCmdUI* pCmdUI) {
    const windas::ChsBlock* c = windas::g_app.chsBlock;
    pCmdUI->Enable(c && c->menuFlags[1][2] != 0);
}

// Original: 0x41d9d8 CMainFrame::OnUpdateUmtInit
void CMainFrame::OnUpdateUmtInit(CCmdUI* pCmdUI) {
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    pCmdUI->Enable(m && m->umtNo != 0 && m->umtNo <= 0x1e);
}
