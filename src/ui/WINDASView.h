// CWINDASView (CFormView on dialog 101; ctor 0x445c2b, dtor 0x445ce3, vtable 0x452698,
// message map 0x4525d0).
#pragma once
#include "resource.h"
#include "winhost.h"

class CWINDASDoc;

class CWINDASView : public CFormView {
protected:
    CWINDASView();
    DECLARE_DYNCREATE(CWINDASView)

public:
    enum { IDD = IDD_WINDAS_FORM };
    ~CWINDASView() override;

    CWINDASDoc* GetDocument() const;
    void LoadModel(CString mdlFile);   // 0x446155: GetDocument()->LoadModel(mdlFile)

    CAnimateCtrl m_animate;     // +0x80  IDC_ANIMATE1 (1100)
    CStatic m_stFileName;       // +0xc0  1055
    CStatic m_stFileLabel;      // +0x100 1054
    CStatic m_stBackground;     // +0x140 1056
    CStatic m_stModelName;      // +0x180 1053
    CWINDASView* m_self;        // +0x1c0 = this (also stored in DAT_004607c0)

    void DoDataExchange(CDataExchange* pDX) override;
    void OnInitialUpdate() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    BOOL PreCreateWindow(CREATESTRUCT& cs) override;
    void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) override;
    BOOL OnPreparePrinting(CPrintInfo* pInfo) override;
    void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) override;
    void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) override;
    void OnPrint(CDC* pDC, CPrintInfo* pInfo) override;
    void EmptyVirtual62();   // vtable slot 62 0x4462b9 (empty, `ret 4`): UNSURE which CView virtual
    CWINDASView* GetField1C0() const;   // 0x446141: the +0x1c0 member (no callers)

    void OnKeyF2ModelSel();
    void OnKeyF3Config();
    void OnKeyF5FactPreset();
    void OnKeyF6ContSg();

    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnButton1();
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
    DECLARE_MESSAGE_MAP()

private:
    CBrush m_brStatic, m_brDlg;   // DEVIATION: see OnCtlColor
};
