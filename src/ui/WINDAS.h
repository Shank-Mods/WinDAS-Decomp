// CWINDASApp: the MFC application object (theApp; ctor 0x443d4a, vtable 0x452328, message map 0x452258).
// The non-UI part of InitInstance (title, expert flag) is windas::CWINDASApp in src/core/app.
#pragma once
#include "resource.h"
#include "winhost.h"

class CWINDASApp : public CWinApp {
public:
    CWINDASApp();
    ~CWINDASApp() override;

    BOOL InitInstance() override;
    int ExitInstance() override;

    // ---- rebuild-only: the environment the core layers run in ----
    windas::CWINDASApp m_core;            // title + expert flag logic
    CRegistrySettings m_settings;         // g_app.settings
    CMfcAppHost* m_appHost = nullptr;     // g_app.host
    CMfcSgHost* m_sgHost = nullptr;
    windas::SgState m_sgState;            // SG globals (0x4606b8.., 0x45e4f8..)
    windas::RecordingSgDriver m_sgDriver; // generator DLL stubs: record only, nothing leaves the PC
    windas::prc::PrcGlobals m_prcGlobals; // procedure interpreter globals (survive between procedures)

    windas::CSgCtrl Sg() { return windas::CSgCtrl(m_sgState, m_sgDriver, *AsSgHost(m_sgHost)); }

    afx_msg void OnAppAbout();
    DECLARE_MESSAGE_MAP()
};

extern CWINDASApp theApp;
