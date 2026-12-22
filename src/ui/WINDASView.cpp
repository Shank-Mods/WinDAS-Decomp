#include "stdafx.h"
#include "WINDASView.h"
#include "MainFrm.h"
#include "WINDAS.h"
#include "WINDASDoc.h"
#include "dialogs.h"

// Original: 0x445b90 CWINDASView::CreateObject
// Original: 0x445c01 CWINDASView::GetRuntimeClass
// Original: 0x445bf7 CWINDASView::_GetBaseClass
IMPLEMENT_DYNCREATE(CWINDASView, CFormView)

static CWINDASView* g_pView = nullptr;   // DAT_004607c0

// Message map 0x4525d0
// Original: 0x445c1b CWINDASView::GetMessageMap
// Original: 0x445c11 CWINDASView::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CWINDASView, CFormView)
    ON_WM_CTLCOLOR()                                       // 0x44624d
    ON_BN_CLICKED(IDC_BUTTON_129, &CWINDASView::OnButton1) // 129 -> 0x4462c6
    ON_WM_KEYDOWN()                                        // 0x4462d1
    ON_WM_HELPINFO()                                       // 0x44664f
    ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)         // 0xE107 -> MFC
    ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)  // 0xE108 -> MFC
    ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview) // 0xE109 -> MFC
END_MESSAGE_MAP()

// Original: 0x445c2b CWINDASView::CWINDASView
CWINDASView::CWINDASView() : CFormView(IDD_WINDAS_FORM) {
    m_self = this;
    g_pView = this;
}

// Original: 0x445ce3 CWINDASView::~CWINDASView
// Original: 0x446670 (compiler-generated: CWINDASView scalar deleting destructor: call ~CWINDASView; if (flags & 1) CObject::operator delete 0x406d40)
CWINDASView::~CWINDASView() {
    if (g_pView == this) g_pView = nullptr;
}

// Original: 0x4466c0 CWINDASView::GetDocument (release inline: return (CWINDASDoc*)m_pDocument)
CWINDASDoc* CWINDASView::GetDocument() const {
    return static_cast<CWINDASDoc*>(m_pDocument);
}

// Original: 0x446155 CWINDASView::LoadModel
void CWINDASView::LoadModel(CString mdlFile) { GetDocument()->Core().LoadModel(std::string((LPCSTR)mdlFile)); }

// Original: 0x445d82 CWINDASView::DoDataExchange
void CWINDASView::DoDataExchange(CDataExchange* pDX) {
    CFormView::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_ANIMATE1, m_animate);
    DDX_Control(pDX, IDC_FILE_NAME, m_stFileName);
    DDX_Control(pDX, IDC_FILE_NAME_LABEL, m_stFileLabel);
    DDX_Control(pDX, IDC_VIEW_BACKGROUND, m_stBackground);
    DDX_Control(pDX, IDC_MODEL_NAME, m_stModelName);
}

// Original: 0x445e2a CWINDASView::OnInitialUpdate
void CWINDASView::OnInitialUpdate() {
    CFormView::OnInitialUpdate();
    GetParentFrame()->RecalcLayout(TRUE);
    ResizeParentToFit(TRUE);
    {
        windas::CGlobals g;
        windas::SetAppGlobalsFromDoc(GetDocument()->Core());
    }
    m_stModelName.SetWindowText(windas::g_app.strModelName.c_str());
    if (windas::g_app.bDebug == 0) {
        m_stFileLabel.SetWindowText("");
        m_stFileName.SetWindowText("");
    } else {
        m_stFileLabel.SetWindowText("File Name    :");
        m_stFileName.SetWindowText(windas::g_app.strMdlFile.c_str());
    }
    HDC hdc = ::GetDC(NULL);
    const short dpiX = (short)GetDeviceCaps(hdc, LOGPIXELSX);
    const short dpiY = (short)GetDeviceCaps(hdc, LOGPIXELSY);
    ::ReleaseDC(NULL, hdc);   // DEVIATION: the original never releases the two screen DCs
    short x = 0, y = 0;
    const short cx = (short)((dpiX * 800) / 96);
    const short cy = (short)((dpiY * 575) / 96);
    const short scrW = (short)GetSystemMetrics(SM_CXFULLSCREEN);
    const short scrH = (short)GetSystemMetrics(SM_CYFULLSCREEN);
    if (scrW - cx > 0) {
        x = (short)((scrW - cx) / 2);
        y = (short)((scrH - cy) / 2);
    }
    GetParentFrame()->MoveWindow(x, y, cx, cy, TRUE);
    if (scrW < 0x321 && dpiX > 0x60)
        AfxMessageBox("Resolution is under 800*600.or System Font is not Normal.\n"
                      "This condition can't use this program.Please change condition!", 0, 0);
    // The second HASP seed call (DAT_0046058a) is dropped with the dongle code.
}

// Original: 0x445e11 CWINDASView::PreCreateWindow
BOOL CWINDASView::PreCreateWindow(CREATESTRUCT& cs) { return CFormView::PreCreateWindow(cs); }

// Original: 0x4461c8 CWINDASView::OnUpdate (UpdateAllViews after a model change)
void CWINDASView::OnUpdate(CView*, LPARAM, CObject*) {
    m_stModelName.SetWindowText(windas::g_app.strModelName.c_str());
    if (windas::g_app.bDebug != 0) {
        m_stFileLabel.SetWindowText("File Name    :");
        m_stFileName.SetWindowText(windas::g_app.strMdlFile.c_str());
    } else {
        m_stFileLabel.SetWindowText("");
        m_stFileName.SetWindowText("");
    }
}

// Original: 0x446101 CWINDASView::OnPreparePrinting
BOOL CWINDASView::OnPreparePrinting(CPrintInfo* pInfo) { return DoPreparePrinting(pInfo); }
// Original: 0x44611a CWINDASView::OnBeginPrinting (empty)
void CWINDASView::OnBeginPrinting(CDC*, CPrintInfo*) {}
// Original: 0x446127 CWINDASView::OnEndPrinting (empty)
void CWINDASView::OnEndPrinting(CDC*, CPrintInfo*) {}
// Original: 0x446134 CWINDASView::OnPrint (empty)
void CWINDASView::OnPrint(CDC*, CPrintInfo*) {}
// Original: 0x4462b9 CWINDASView::EmptyVirtual62 (empty override, `ret 4`: one stack argument, ignored)
void CWINDASView::EmptyVirtual62() {}
// Original: 0x446141 CWINDASView::GetField1C0 (returns this+0x1c0; no callers in the original)
CWINDASView* CWINDASView::GetField1C0() const { return m_self; }

// Original: 0x44631e CWINDASView::PreTranslateMessage
BOOL CWINDASView::PreTranslateMessage(MSG* pMsg) {
    if (pMsg->message == WM_KEYDOWN) {
        switch (pMsg->wParam) {
        case VK_F2: OnKeyF2ModelSel(); return TRUE;
        case VK_F3: OnKeyF3Config(); return TRUE;
        case VK_F5: OnKeyF5FactPreset(); return TRUE;
        case VK_F6: OnKeyF6ContSg(); return TRUE;
        default: break;
        }
    }
    return CFormView::PreTranslateMessage(pMsg);
}

// Original: 0x446455 CWINDASView::OnKeyF2ModelSel
void CWINDASView::OnKeyF2ModelSel() { RunModelSelDlg(this); }

// Original: 0x4464bd CWINDASView::OnKeyF3Config
void CWINDASView::OnKeyF3Config() { RunConfigDlg(this); }

// Original: 0x446525 CWINDASView::OnKeyF5FactPreset
// Unlike the menu: no help-text check and no eVilla test, always CFactPresetDlg.
void CWINDASView::OnKeyF5FactPreset() {
    // DEVIATION: the original leaves the +0x60 mode word uninitialised here; 0 (PRE timings).
    RunFactPresetDlg(this, 0);
}

// Original: 0x44658d CWINDASView::OnKeyF6ContSg
// Unlike the menu (0x41d13d): no MANUAL (8) message, only the eVilla (9) test.
void CWINDASView::OnKeyF6ContSg() {
    windas::CSgCtrl sg = theApp.Sg();
    if (sg.GetSgType() == 9) {
        RunContSgPatternDlg(this);
    } else {
        RunControlSgDlg(this);
    }
}

// Original: 0x44624d CWINDASView::OnCtlColor
HBRUSH CWINDASView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);
    // DEVIATION: the original calls CreateSolidBrush on every WM_CTLCOLOR and never deletes the brush
    // (a GDI leak on every repaint). Same colours, created once.
    if (nCtlColor == CTLCOLOR_DLG) {
        pDC->SetBkMode(TRANSPARENT);
        if (!m_brDlg.m_hObject) m_brDlg.CreateSolidBrush(0xb4dcf0);
        hbr = (HBRUSH)m_brDlg.m_hObject;
    } else if (nCtlColor == CTLCOLOR_STATIC) {
        pDC->SetBkMode(TRANSPARENT);
        if (!m_brStatic.m_hObject) m_brStatic.CreateSolidBrush(0xf0dcc8);
        hbr = (HBRUSH)m_brStatic.m_hObject;
    }
    return hbr;
}

// Original: 0x4462c6 CWINDASView::OnButton1 (empty)
void CWINDASView::OnButton1() {}

// Original: 0x4462d1 CWINDASView::OnKeyDown
// Leftover debug code in the original: "KEYDOWN..." box, and one more for F2 (Shift-JIS texts).
void CWINDASView::OnKeyDown(UINT nChar, UINT, UINT) {
    AfxMessageBox("KEYDOWN\x82\xd6\x97\x88\x82\xbd\x81\x42", 0, 0);
    if (nChar == VK_F2) AfxMessageBox("\x90\xb3\x82\xb5\x82\xa2\x81\x40" "F2\x83\x4c\x81\x5b \x82\xc5\x82\xb7\x81\x42", 0, 0);
    Default();
}

// Original: 0x44664f CWINDASView::OnHelpInfo
BOOL CWINDASView::OnHelpInfo(HELPINFO* pHelpInfo) {
    return CFormView::OnHelpInfo(pHelpInfo);
}
