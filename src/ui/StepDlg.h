// CStepDlg (dialog 135, the procedure run dialog; ctor 0x42d584, dtor 0x42dd67, vtable 0x451db8,
// message map 0x451c98). The interpreter is windas::prc::CProcedureRunner (src/core/prc); this class
// creates the controls, implements IProcedureUI and forwards the messages.
#pragma once
#include "resource.h"
#include "winhost.h"
#include <memory>

class CDcnvPointDlg;

// IPrcHost over the app globals (g_pEcs, model, SG). Rebuild glue, see StepDlg.cpp.
class CPrcHostImpl : public windas::prc::IPrcHost {
public:
    std::string GetRegName(windas::WORD handle) override;
    short GetRegMax(windas::WORD handle) override;
    short GetRegMin(windas::WORD handle) override;
    void ClearCache() override;
    void SetGroupModeIndex(int modeIndex) override;
    void RunStdSequenceA() override;
    void RunStdSequenceB() override;
    int GetSgType() override;
    void SgSelectTiming(int signal) override;
    void SgCopyTiming() override;
    void SgSend() override;
    void SgSetIreWindow(int ire, int boxPct) override;
};

// The chassis/model values the interpreter needs, taken from g_app (chs, std and mdl blocks).
windas::prc::PrcChassisData BuildPrcChassisData();

class CStepDlg : public CDialog, private windas::prc::IProcedureUI {
public:
    enum { IDD = IDD_STEP };
    explicit CStepDlg(CWnd* pParent = nullptr);
    ~CStepDlg() override;

    // Controls created in OnInitDialog (heap objects of 0x40 bytes in the original).
    CButton* m_btn[5] = {};          // +0x60  ids 0x81..0x85 "B1".."B5"
    CEdit* m_jump[5] = {};           // +0x74  ids 0xa1..0xa5 jump labels (debug)
    CScrollBar* m_scroll[8] = {};    // +0x88  ids 0x89..0x90
    CEdit* m_value[8] = {};          // +0xa8  ids 0x91..0x98
    CStatic* m_name[8] = {};         // +0xc8  ids 0x99..0xa0
    CStatic* m_rbValue[8] = {};      // +0xe8  readback values (4 created)
    CStatic* m_rbName[8] = {};       // +0x108 readback names (4 created)
    CDcnvPointDlg* m_pDcnv = nullptr;   // +0x128 modeless dialog 153
    CEdit* m_product[3] = {};        // +0x12c/+0x130/+0x134 YEAR/WEEK/SERIAL
    CEdit m_signal;                  // +0x836c 1071
    CStatic m_stepName;              // +0x83ac 1072
    CListBox m_log;                  // +0x83ec 1069
    CStatic m_stepNo;                // +0x842c 1070
    CButton m_ok;                    // +0x846c IDOK

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnButton1();
    afx_msg void OnButton2();
    afx_msg void OnButton3();
    afx_msg void OnButton4();
    afx_msg void OnButton5();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg LRESULT OnGotoStep(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()

private:
    // IProcedureUI
    void SetWindowTitle(const std::string& text) override;
    void SetStepNoText(const std::string& text) override;
    void SetStepNameText(const std::string& text) override;
    void ShowDebugPanel(bool show) override;
    void ClearLog() override;
    void Log(const std::string& line) override;
    void SetLogVisible(bool visible) override;
    void SetSignalStatus(const std::string& text) override;
    void ShowMessageBox(const std::string& text, unsigned type) override;
    void CloseDialog() override;
    void SetFocus(windas::prc::PrcFocusKind kind, int index) override;
    void Sleep(int ms) override;
    void BeginWaitCursor() override;
    void EndWaitCursor() override;
    void ShowButton(int slot, const std::string& label) override;
    void HideButton(int slot) override;
    void ShowDebugLabel(int slot, const std::string& text) override;
    void HideDebugLabel(int slot) override;
    void ShowSlider(int i, const std::string& name, int minPos, int maxPos, int pos,
                    const std::string& valueText) override;
    void HideSlider(int i) override;
    void SetSliderPos(int i, int pos) override;
    void SetSliderText(int i, const std::string& text) override;
    int GetSliderPos(int i) override;
    std::string GetSliderText(int i) override;
    void ShowReadbackName(int i, const std::string& name) override;
    void ShowReadbackValue(int i, const std::string& text) override;
    void HideReadback(int i) override;
    void ShowProductInfo() override;
    void HideProductInfo() override;
    std::string GetProductInfoText(int field) override;
    void ShowDcnvDialog(int cols, int rows, int resetReg) override;
    void SelectDcnvPoint(int x, int y) override;
    void RunFactoryDialog(bool simple) override;
    void RunFailureDialog() override;
    void RunManualSgDialog(bool ireMode, const std::string& ireText) override;

    CPrcHostImpl m_host;
    windas::LoggingPatternGenerator m_pg;
    windas::prc::CMsgTable m_msgs;
    windas::prc::PrcChassisData m_chs;
    std::unique_ptr<windas::prc::CProcedureRunner> m_runner;
};
