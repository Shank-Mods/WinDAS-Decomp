// CMainFrame (CFrameWnd; ctor 0x41cb9b, dtor 0x41cd18, vtable 0x451440, message map 0x4511f8).
#pragma once
#include "winhost.h"

class CMainFrame : public CFrameWnd {
protected:
    CMainFrame();
    DECLARE_DYNCREATE(CMainFrame)

public:
    ~CMainFrame() override;
    BOOL PreCreateWindow(CREATESTRUCT& cs) override;

    // Help-text records of dashlp.txt (windas::HelpTextRecord, 0x96 bytes: +0 kind, +2 model, +0x16 text).
    BYTE* m_pHelp = nullptr;      // +0xc0 calloc(count, 0x96)
    short m_nHelp = 0;            // +0xc8 HelpText_GetCount(1)
    CStatusBar m_wndStatusBar;    // +0xcc (constructed, never created: no status bar in the original)
    CToolBar m_wndToolBar;        // +0x14c

    // Message-map handlers (0x4511f8)
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnModelSel();
    afx_msg void OnConfig();
    afx_msg void OnFactPreset();
    afx_msg void OnContSg();
    afx_msg void OnFailure();
    afx_msg void OnMaintenance();
    afx_msg void OnProcedure();
    afx_msg void OnLoadData();
    afx_msg void OnSaveData();
    afx_msg void OnViewer();
    afx_msg void OnMpu();
    afx_msg void OnTouchUp();
    afx_msg void OnExpert();
    afx_msg void OnUpdateExpert(CCmdUI* pCmdUI);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnDcnv();
    afx_msg void OnUpdateDcnv(CCmdUI* pCmdUI);
    afx_msg void OnUpdateFailure(CCmdUI* pCmdUI);
    afx_msg void OnUpdateFactPreset(CCmdUI* pCmdUI);
    afx_msg void OnUpdateMaintenance(CCmdUI* pCmdUI);
    afx_msg void OnUmtInit();
    afx_msg void OnUpdateUmtInit(CCmdUI* pCmdUI);
    DECLARE_MESSAGE_MAP()
};

