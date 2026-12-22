// Pattern-generator dialogs:
//   CControlSgDlg     (dialog 139, "Control SG": timing list + pattern / colour / invert radios)
//   CContSgPatternDlg (dialog 102, "Cont SG": 30 buttons that each write 1 to a chassis register; SG = eVilla)
//   CManualSgDlg      (dialog 141, "Manual SG Parameter": grid with the timing the operator must set by
//                      hand; SG = MANUAL)
// Opened by CMainFrame::OnContSg 0x41d13d (F6); CManualSgDlg by CFactPresetDlg::SelectTiming and the
// procedure step SG code.
#pragma once
#include "dlgpreset/preset_dlg_common.h"
#include <string>

namespace windas {

// ---------------------------------------------------------------------------------------------
// CControlSgDlg

enum ControlSgCtl : int {
    IDC_CSG_OK          = 1,
    IDC_CSG_TIMING_LIST = 0x3e9,   // LISTBOX (LBN_DBLCLK -> OnDblclkTiming)
    IDC_CSG_SIG_NO      = 0x405,
    IDC_CSG_MODEL       = 0x41b,
    IDC_CSG_PTN_FIRST   = 0x427,   // 12 pattern radios 0x427..0x432 -> pattern 0..11
    IDC_CSG_COLOR_RGB   = 0x433,   // colour radios 0x433..0x439
    IDC_CSG_NORMAL      = 0x43a,
    IDC_CSG_INVERT      = 0x43b,
};

class IControlSgView : public IPresetDlgView, public IListView {
public:
    virtual void SetCheck(int id, int check) = 0;   // CButton::SetCheck (via CheckDlgButton-style wrapper)
};

class CControlSgDlg {
public:
    // Original: 0x406f60 CControlSgDlg::CControlSgDlg
    CControlSgDlg(const PresetDlgEnv& env, IControlSgView& view);
    // Original: 0x4071a1 CControlSgDlg::~CControlSgDlg
    ~CControlSgDlg();
    // Original: 0x4073be CControlSgDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x4073b4 CControlSgDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x407342 CControlSgDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x4073ce CControlSgDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x40754d CControlSgDlg::OnDblclkTiming
    void OnDblclkTiming();
    // Original: 0x4076a5 CControlSgDlg::OnPatternCrosshatch
    void OnPatternCrosshatch();
    // Original: 0x407723 CControlSgDlg::OnPatternMeme
    void OnPatternMeme();
    // Original: 0x4077a1 CControlSgDlg::OnPatternGrayscale
    void OnPatternGrayscale();
    // Original: 0x40781f CControlSgDlg::OnPatternWhite
    void OnPatternWhite();
    // Original: 0x40789d CControlSgDlg::OnPatternUser1
    void OnPatternUser1();
    // Original: 0x40791b CControlSgDlg::OnPatternChecker
    void OnPatternChecker();
    // Original: 0x407999 CControlSgDlg::OnPattern4x3Hatch
    void OnPattern4x3Hatch();
    // Original: 0x407a17 CControlSgDlg::OnPattern5x4Hatch
    void OnPattern5x4Hatch();
    // Original: 0x407a95 CControlSgDlg::OnPatternSmallHatch
    void OnPatternSmallHatch();
    // Original: 0x407b13 CControlSgDlg::OnPatternGray30Ire
    void OnPatternGray30Ire();
    // Original: 0x407b91 CControlSgDlg::OnPatternBlack
    void OnPatternBlack();
    // Original: 0x407c0f CControlSgDlg::OnPattern6PctWhite
    void OnPattern6PctWhite();
    // Original: 0x407c8d CControlSgDlg::OnColorRgb
    void OnColorRgb();
    // Original: 0x407d0d CControlSgDlg::OnColorR
    void OnColorR();
    // Original: 0x407d8d CControlSgDlg::OnColorG
    void OnColorG();
    // Original: 0x407e0d CControlSgDlg::OnColorB
    void OnColorB();
    // Original: 0x407e8d CControlSgDlg::OnColorRB
    void OnColorRB();
    // Original: 0x407f0d CControlSgDlg::OnColorRG
    void OnColorRG();
    // Original: 0x407f8d CControlSgDlg::OnColorBG
    void OnColorBG();
    // Original: 0x40800d CControlSgDlg::OnNormal
    void OnNormal();
    // Original: 0x40808d CControlSgDlg::OnInvert
    void OnInvert();
    // Original: 0x40810d CControlSgDlg::ShowTimingName
    void ShowTimingName(int n);
    // Original: 0x4081a0 CControlSgDlg::OnCtlColor
    CtlColorResult OnCtlColor(int ctlId, int ctlType) const;
    // Original: 0x408257 CControlSgDlg::OnOK
    void OnOK();
    // Original: 0x4082d3 CControlSgDlg::PreTranslateMessage (1 = handled, 0 = CDialog's)
    int PreTranslateMessage(unsigned message, unsigned wParam);

    int SelectedTiming() const { return m_selected; }

private:
    void SetPattern(int p);   // body of the 12 pattern handlers
    void SetColor(int c);     // body of the 7 colour handlers
    void SetInverse(int inv); // body of OnNormal / OnInvert

    PresetDlgEnv m_env;
    IControlSgView& m_view;
    int m_selected = -1;   // 0x4605d0 (the same global CFactPresetDlg uses)
};

// ---------------------------------------------------------------------------------------------
// CContSgPatternDlg

enum ContSgCtl : int {
    IDC_CONTSG_PATN1 = 0x81,   // buttons Patn1..Patn30 = 0x81..0x9e
};

class CContSgPatternDlg {
public:
    // Original: 0x4087c0 CContSgPatternDlg::CContSgPatternDlg
    CContSgPatternDlg(const PresetDlgEnv& env, IPresetDlgView& view);
    // Original: 0x409dc0 CContSgPatternDlg::~CContSgPatternDlg
    ~CContSgPatternDlg();
    // Original: 0x408d0f CContSgPatternDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x408d05 CContSgPatternDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x408a29 CContSgPatternDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x408d1f CContSgPatternDlg::OnInitDialog
    int OnInitDialog();

    // Original: 0x40978b CContSgPatternDlg::OnPatn1
    void OnPatn1();
    // Original: 0x4099bb CContSgPatternDlg::OnPatn2
    void OnPatn2();
    // Original: 0x409bec CContSgPatternDlg::OnPatn3
    void OnPatn3();
    // Original: 0x409c52 CContSgPatternDlg::OnPatn4
    void OnPatn4();
    // Original: 0x409c85 CContSgPatternDlg::OnPatn5
    void OnPatn5();
    // Original: 0x409cb8 CContSgPatternDlg::OnPatn6
    void OnPatn6();
    // Original: 0x409ceb CContSgPatternDlg::OnPatn7
    void OnPatn7();
    // Original: 0x409d1e CContSgPatternDlg::OnPatn8
    void OnPatn8();
    // Original: 0x409d51 CContSgPatternDlg::OnPatn9
    void OnPatn9();
    // Original: 0x4097bd CContSgPatternDlg::OnPatn10
    void OnPatn10();
    // Original: 0x4097f0 CContSgPatternDlg::OnPatn11
    void OnPatn11();
    // Original: 0x409823 CContSgPatternDlg::OnPatn12
    void OnPatn12();
    // Original: 0x409856 CContSgPatternDlg::OnPatn13
    void OnPatn13();
    // Original: 0x409889 CContSgPatternDlg::OnPatn14
    void OnPatn14();
    // Original: 0x4098bc CContSgPatternDlg::OnPatn15
    void OnPatn15();
    // Original: 0x4098ef CContSgPatternDlg::OnPatn16
    void OnPatn16();
    // Original: 0x409922 CContSgPatternDlg::OnPatn17
    void OnPatn17();
    // Original: 0x409955 CContSgPatternDlg::OnPatn18
    void OnPatn18();
    // Original: 0x409988 CContSgPatternDlg::OnPatn19
    void OnPatn19();
    // Original: 0x4099ee CContSgPatternDlg::OnPatn20
    void OnPatn20();
    // Original: 0x409a21 CContSgPatternDlg::OnPatn21
    void OnPatn21();
    // Original: 0x409a54 CContSgPatternDlg::OnPatn22
    void OnPatn22();
    // Original: 0x409a87 CContSgPatternDlg::OnPatn23
    void OnPatn23();
    // Original: 0x409aba CContSgPatternDlg::OnPatn24
    void OnPatn24();
    // Original: 0x409aed CContSgPatternDlg::OnPatn25
    void OnPatn25();
    // Original: 0x409b20 CContSgPatternDlg::OnPatn26
    void OnPatn26();
    // Original: 0x409b53 CContSgPatternDlg::OnPatn27
    void OnPatn27();
    // Original: 0x409b86 CContSgPatternDlg::OnPatn28
    void OnPatn28();
    // Original: 0x409bb9 CContSgPatternDlg::OnPatn29
    void OnPatn29();
    // Original: 0x409c1f CContSgPatternDlg::OnPatn30
    void OnPatn30();

private:
    void Patn(int k);   // the one-line body: WriteReg(thunkRegs[k-1], 1, 1)

    PresetDlgEnv m_env;
    IPresetDlgView& m_view;
};

// ---------------------------------------------------------------------------------------------
// CManualSgDlg

enum ManualSgCtl : int {
    IDC_MSG_GRID = 0x44e,   // MSFlexGrid
};

// The 29 x 3 CString table at 0x45fc40 (label, value, unit per row; static ctor 0x41dbcf) and the
// "Information" text the procedure interpreter sets (flag 0x45fc3c, CString 0x45fc28).
// It is program-wide state in the original: values written by one CManualSgDlg stay for the next.
struct ManualSgTable {
    std::string cell[87];
    short infoFlag = 0;        // 0x45fc3c (set by ExecStep 0x4302e2)
    std::string infoText;      // 0x45fc28 (first of 5 CStrings)

    // Original: 0x41dbcf _StaticCtor_g_manualSgLabels
    ManualSgTable();
    std::string& Label(int row) { return cell[row * 3]; }
    std::string& Value(int row) { return cell[row * 3 + 1]; }
    std::string& Unit(int row) { return cell[row * 3 + 2]; }
};
ManualSgTable& g_manualSgLabels();

class IManualSgView : public IPresetDlgView, public IFlexGridView {};

class CManualSgDlg {
public:
    // Original: 0x41e16d CManualSgDlg::CManualSgDlg
    CManualSgDlg(const PresetDlgEnv& env, IManualSgView& view, ManualSgTable& table = g_manualSgLabels());
    // Original: 0x415370 CManualSgDlg::~CManualSgDlg
    ~CManualSgDlg();
    // Original: 0x41e207 CManualSgDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x41e1fd CManualSgDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x41e1cf CManualSgDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    // Original: 0x41e217 CManualSgDlg::OnInitDialog
    int OnInitDialog();

private:
    PresetDlgEnv m_env;
    IManualSgView& m_view;
    ManualSgTable& m_t;
};

} // namespace windas
