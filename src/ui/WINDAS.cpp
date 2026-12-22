#include "stdafx.h"
#include "WINDAS.h"
#include "MainFrm.h"
#include "WINDASDoc.h"
#include "WINDASView.h"
#include "dialogs.h"

// Message map 0x452258 (same IDs -> handlers).
// Original: 0x443d3a CWINDASApp::GetMessageMap
// Original: 0x443d30 CWINDASApp::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CWINDASApp, CWinApp)
    ON_COMMAND(ID_APP_ABOUT, &CWINDASApp::OnAppAbout)          // 0xE140 -> 0x4442b1
    ON_COMMAND(ID_FILE_NEW, &CWinApp::OnFileNew)               // 0xE100 -> MFC
    ON_COMMAND(ID_FILE_OPEN, &CWinApp::OnFileOpen)             // 0xE101 -> MFC (the doc's map wins)
    ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinApp::OnFilePrintSetup)// 0xE106 -> MFC
END_MESSAGE_MAP()

// Original: 0x443d4a CWINDASApp::CWINDASApp
CWINDASApp::CWINDASApp() {
    // The original constructor only runs CWinApp's. The core part (windas::CWINDASApp) is a member.
}

CWINDASApp::~CWINDASApp() {
    windas::g_app.host = nullptr;
    windas::g_app.settings = nullptr;
    DeleteHosts(m_appHost, m_sgHost);
}

// static-init glue of theApp ($E1 init = $E2 + $E3, $E2 CWINDASApp::CWINDASApp 0x443d4a (0x4606e0), $E3 atexit($E4), $E4 CWINDASApp::~CWINDASApp 0x444c00):
// Original: 0x443d6b (compiler-generated: $E1 _StaticInit_theApp)
// Original: 0x443d7a (compiler-generated: $E2 _StaticCtor_theApp)
// Original: 0x443d89 (compiler-generated: $E3 _StaticAtexit_theApp)
// Original: 0x443d9b (compiler-generated: $E4 _StaticDtor_theApp)
CWINDASApp theApp;

// Original: 0x443daa CWINDASApp::InitInstance
BOOL CWINDASApp::InitInstance() {
    // ---- rebuild-only set-up (no counterpart): options, hosts, registry store, message boxes ----
    ParseUiOptions(__argc, __argv);
    if (!g_uiOptions.root.empty()) SetCurrentDirectoryA(g_uiOptions.root.c_str());
    m_appHost = NewAppHost();
    m_sgHost = NewSgHost();
    windas::g_app.host = AsAppHost(m_appHost);
    windas::g_app.settings = &m_settings;
    InstallCoreMessageBoxes();

    // ---- the original ----
    AfxEnableControlContainer();          // MSFlexGrid in dialogs 130/141/143/153
    // Enable3dControls: obsolete (CTL3D); not available in MFC 14. Nothing to do.
    SetRegistryKey("WINDAS");             // windas::CWINDASApp::kRegistryKey
    LoadStdProfileSettings(windas::CWINDASApp::kMruCount);

    CSingleDocTemplate* pDocTemplate = new CSingleDocTemplate(IDR_MAINFRAME,
        RUNTIME_CLASS(CWINDASDoc), RUNTIME_CLASS(CMainFrame), RUNTIME_CLASS(CWINDASView));
    AddDocTemplate(pDocTemplate);

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);
    // The rebuild options (/noport, /root:) are flags: CCommandLineInfo ignores unknown flags.
    if (!ProcessShellCommand(cmdInfo)) {
        m_core.InitInstance(false);
        return FALSE;
    }
    m_pMainWnd->ShowWindow(SW_SHOW);
    m_pMainWnd->UpdateWindow();           // FUN_00444c50
    m_core.InitInstance(true);            // release title, g_bExpert (serv.exp / srvkey.key)
    m_pMainWnd->SetWindowText(m_core.MainTitle().c_str());
    return TRUE;
}

int CWINDASApp::ExitInstance() {
    // Not overridden in the original (vtable slot is CWinApp's); the documents are gone by now.
    return CWinApp::ExitInstance();
}

// Original: 0x4442b1 CWINDASApp::OnAppAbout
void CWINDASApp::OnAppAbout() {
    RunAboutDlg(NULL);   // CAboutDlg aboutDlg; aboutDlg.DoModal();
}
