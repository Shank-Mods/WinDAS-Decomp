// CProcSelDlg (dialog 142 "Procedure Select"; ctor 0x42a7ef, dtor 0x42aa01, vtable 0x451be8,
// message map 0x451b98). Logic: CProcSelLogic (procsel_logic.h).
#pragma once
#include "procsel_logic.h"
#include "resource.h"

class CProcSelDlg : public CDialog, private IProcSelView {
public:
    enum { IDD = IDD_PROC_SEL };
    explicit CProcSelDlg(CWnd* pParent = nullptr);
    ~CProcSelDlg() override;

    CListBox m_list;   // +0x60 1069

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    afx_msg void OnDblclkList();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    DECLARE_MESSAGE_MAP()

private:
    // IProcSelView
    void ResetContent() override { m_list.ResetContent(); }
    void AddLine(const std::string& text) override { m_list.InsertString(-1, text.c_str()); }
    void SetCurSel(int i) override { m_list.SetCurSel(i); }
    int GetCurSel() override { return m_list.GetCurSel(); }
    void MessageBox(const std::string& text) override { AfxMessageBox(text.c_str(), 0, 0); }
    void Cancel() override { OnCancel(); }
    void BeginWaitCursor() override { CCmdTarget::BeginWaitCursor(); }
    void EndWaitCursor() override { CCmdTarget::EndWaitCursor(); }
    void RunStepDialog() override;

    CProcSelLogic m_logic;
};
