// CControlSgDlg, CContSgPatternDlg, CManualSgDlg. See sg_dlgs.h and docs/rebuild_dlgpreset.md.
#include "dlgpreset/sg_dlgs.h"
#include "common/interfaces.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "ecs/ecs_bus.h"
#include "sg/sg_ctrl.h"
#include <cstdlib>
#include <cstring>

namespace windas {

namespace {
std::string Field16(const char* s) { return std::string(s, strnlen(s, 16)); }
// Brushes created by the CControlSgDlg constructor (globals 0x460580 .. 0x46056c).
const DWORD kCsgBrushDlg = 0xdcb4f0;    // 0x460580
const DWORD kCsgBrushEdit = 0xdcb4f0;   // 0x460574
const DWORD kCsgBrushList = 0xffffc8;   // 0x460570
const DWORD kCsgBrushStatic = 0xdcb4f0; // 0x46056c
} // namespace

// =============================================================================================
// CControlSgDlg

static const PresetMsgMapEntry kControlSgEntries[] = {
    {kWM_CTLCOLOR, 0, 0, 0, 0x4, 0x4081a0, "OnCtlColor"},
    {kWM_COMMAND, kLBN_DBLCLK, 0x3e9, 0x3e9, 0xc, 0x40754d, "OnDblclkTiming"},
    {kWM_COMMAND, 0, 0x427, 0x427, 0xc, 0x4076a5, "OnPatternCrosshatch"},
    {kWM_COMMAND, 0, 0x428, 0x428, 0xc, 0x407723, "OnPatternMeme"},
    {kWM_COMMAND, 0, 0x429, 0x429, 0xc, 0x4077a1, "OnPatternGrayscale"},
    {kWM_COMMAND, 0, 0x42a, 0x42a, 0xc, 0x40781f, "OnPatternWhite"},
    {kWM_COMMAND, 0, 0x42b, 0x42b, 0xc, 0x40789d, "OnPatternUser1"},
    {kWM_COMMAND, 0, 0x42c, 0x42c, 0xc, 0x40791b, "OnPatternChecker"},
    {kWM_COMMAND, 0, 0x42d, 0x42d, 0xc, 0x407999, "OnPattern4x3Hatch"},
    {kWM_COMMAND, 0, 0x42e, 0x42e, 0xc, 0x407a17, "OnPattern5x4Hatch"},
    {kWM_COMMAND, 0, 0x42f, 0x42f, 0xc, 0x407a95, "OnPatternSmallHatch"},
    {kWM_COMMAND, 0, 0x430, 0x430, 0xc, 0x407b13, "OnPatternGray30Ire"},
    {kWM_COMMAND, 0, 0x431, 0x431, 0xc, 0x407b91, "OnPatternBlack"},
    {kWM_COMMAND, 0, 0x432, 0x432, 0xc, 0x407c0f, "OnPattern6PctWhite"},
    {kWM_COMMAND, 0, 0x433, 0x433, 0xc, 0x407c8d, "OnColorRgb"},
    {kWM_COMMAND, 0, 0x434, 0x434, 0xc, 0x407d0d, "OnColorR"},
    {kWM_COMMAND, 0, 0x435, 0x435, 0xc, 0x407d8d, "OnColorG"},
    {kWM_COMMAND, 0, 0x436, 0x436, 0xc, 0x407e0d, "OnColorB"},
    {kWM_COMMAND, 0, 0x437, 0x437, 0xc, 0x407e8d, "OnColorRB"},
    {kWM_COMMAND, 0, 0x438, 0x438, 0xc, 0x407f0d, "OnColorRG"},
    {kWM_COMMAND, 0, 0x439, 0x439, 0xc, 0x407f8d, "OnColorBG"},
    {kWM_COMMAND, 0, 0x43a, 0x43a, 0xc, 0x40800d, "OnNormal"},
    {kWM_COMMAND, 0, 0x43b, 0x43b, 0xc, 0x40808d, "OnInvert"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kControlSgMap = {"CDialog", kControlSgEntries};

// Original: 0x406f60 CControlSgDlg::CControlSgDlg
CControlSgDlg::CControlSgDlg(const PresetDlgEnv& env, IControlSgView& view) : m_env(env), m_view(view) {
    // Creates the six global brushes above; 0x45f908 = &SG pattern state (CSgCtrl::GetSgPatternState).
}

// Original: 0x4071a1 CControlSgDlg::~CControlSgDlg
// Original: 0x408560 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CControlSgDlg; if (flags & 1) CObject::operator delete)
CControlSgDlg::~CControlSgDlg() = default;   // (deletes the six global brushes)

// Original: 0x4073be CControlSgDlg::GetMessageMap
const PresetMsgMap* CControlSgDlg::GetMessageMap() { return &kControlSgMap; }

// Original: 0x4073b4 CControlSgDlg::_GetBaseMessageMap
const char* CControlSgDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x407342 CControlSgDlg::DoDataExchange
const std::vector<DdxBinding>& CControlSgDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = {
        {1, 0x60, "CButton OK"}, {0x41b, 0xa0, "CStatic model"}, {0x405, 0xe0, "CStatic sig no"},
        {0x3e9, 0x120, "CListBox timing"},
    };
    return b;
}

bool CControlSgDlg::OnCommand(int id, int code) {
    if (id == IDC_CSG_TIMING_LIST) {
        if (code != kLBN_DBLCLK) return false;
        OnDblclkTiming();
        return true;
    }
    if (code != 0) return false;
    if (id >= IDC_CSG_PTN_FIRST && id < IDC_CSG_PTN_FIRST + 12) {
        static void (CControlSgDlg::*const kPtn[12])() = {
            &CControlSgDlg::OnPatternCrosshatch, &CControlSgDlg::OnPatternMeme,
            &CControlSgDlg::OnPatternGrayscale, &CControlSgDlg::OnPatternWhite,
            &CControlSgDlg::OnPatternUser1, &CControlSgDlg::OnPatternChecker,
            &CControlSgDlg::OnPattern4x3Hatch, &CControlSgDlg::OnPattern5x4Hatch,
            &CControlSgDlg::OnPatternSmallHatch, &CControlSgDlg::OnPatternGray30Ire,
            &CControlSgDlg::OnPatternBlack, &CControlSgDlg::OnPattern6PctWhite};
        (this->*kPtn[id - IDC_CSG_PTN_FIRST])();
        return true;
    }
    switch (id) {
    case 0x433: OnColorRgb(); return true;
    case 0x434: OnColorR(); return true;
    case 0x435: OnColorG(); return true;
    case 0x436: OnColorB(); return true;
    case 0x437: OnColorRB(); return true;
    case 0x438: OnColorRG(); return true;
    case 0x439: OnColorBG(); return true;
    case 0x43a: OnNormal(); return true;
    case 0x43b: OnInvert(); return true;
    default: return false;
    }
}

// Original: 0x4073ce CControlSgDlg::OnInitDialog
int CControlSgDlg::OnInitDialog() {
    m_view.SetControlText(IDC_CSG_MODEL, m_env.host->ModelName());
    m_env.host->MdlEnterSgMode(1);
    m_view.ListReset(IDC_CSG_TIMING_LIST);
    const MdlBlock* m = m_env.Mdl();
    for (int i = 0; i < m->nPre; ++i)
        m_view.ListAdd(IDC_CSG_TIMING_LIST,
                       PFmt("%2d : %-15s", i + 1, i < 30 ? Field16(m->pre[i].name).c_str() : ""));
    m_selected = -1;
    m_view.SetCheck(IDC_CSG_PTN_FIRST, 1);
    m_view.SetCheck(IDC_CSG_COLOR_RGB, 1);
    m_view.SetCheck(IDC_CSG_NORMAL, 1);
    // UNSURE: the radios show crosshatch / RGB / normal but the SG pattern state is not reset here; it
    // keeps whatever the last dialog set.
    return 1;
}

// Original: 0x40754d CControlSgDlg::OnDblclkTiming
void CControlSgDlg::OnDblclkTiming() {
    const int sel = m_view.ListGetCurSel(IDC_CSG_TIMING_LIST);
    if (sel < 0 || sel >= 30) return;   // DEVIATION: the original reads pre[-1] with no selection
    const MdlBlock* m = m_env.Mdl();
    if (std::strcmp(Field16(m->pre[sel].name).c_str(), "Can not use") == 0) return;
    if (sel == m_selected) return;
    m_selected = sel;
    ShowTimingName(sel);
    m_env.sgState->timingUnchanged = 0;
    m_env.sgState->colorUnchanged = 0;
    m_env.host->ModelSelectTiming(static_cast<short>(sel + 1));
    SgModelTiming t;
    std::memcpy(&t, m->curTiming, sizeof t);
    m_env.sg->SgLoadTimingFromModel(t);
    m_env.sg->SgOutput();
}

void CControlSgDlg::SetPattern(int p) {
    SgPatternState& ps = m_env.sg->GetSgPatternState();
    if (ps.pattern == p) return;
    m_env.sgState->timingUnchanged = 1;
    m_env.sgState->colorUnchanged = 1;
    ps.pattern = p;
    m_env.sg->SgOutput();
}

void CControlSgDlg::SetColor(int c) {
    SgPatternState& ps = m_env.sg->GetSgPatternState();
    if (ps.color == c) return;
    m_env.sgState->timingUnchanged = 1;
    m_env.sgState->colorUnchanged = 0;
    ps.color = c;
    m_env.sg->SgOutput();
}

void CControlSgDlg::SetInverse(int inv) {
    SgPatternState& ps = m_env.sg->GetSgPatternState();
    if (ps.inverse == inv) return;
    m_env.sgState->timingUnchanged = 1;
    m_env.sgState->colorUnchanged = 1;   // UNSURE: inverse goes with the "colour unchanged" flag set
    ps.inverse = inv;
    m_env.sg->SgOutput();
}

// Original: 0x4076a5 CControlSgDlg::OnPatternCrosshatch
void CControlSgDlg::OnPatternCrosshatch() { SetPattern(0); }
// Original: 0x407723 CControlSgDlg::OnPatternMeme
void CControlSgDlg::OnPatternMeme() { SetPattern(1); }
// Original: 0x4077a1 CControlSgDlg::OnPatternGrayscale
void CControlSgDlg::OnPatternGrayscale() { SetPattern(2); }
// Original: 0x40781f CControlSgDlg::OnPatternWhite
void CControlSgDlg::OnPatternWhite() { SetPattern(3); }
// Original: 0x40789d CControlSgDlg::OnPatternUser1
void CControlSgDlg::OnPatternUser1() { SetPattern(4); }
// Original: 0x40791b CControlSgDlg::OnPatternChecker
void CControlSgDlg::OnPatternChecker() { SetPattern(5); }
// Original: 0x407999 CControlSgDlg::OnPattern4x3Hatch
void CControlSgDlg::OnPattern4x3Hatch() { SetPattern(6); }
// Original: 0x407a17 CControlSgDlg::OnPattern5x4Hatch
void CControlSgDlg::OnPattern5x4Hatch() { SetPattern(7); }
// Original: 0x407a95 CControlSgDlg::OnPatternSmallHatch
void CControlSgDlg::OnPatternSmallHatch() { SetPattern(8); }
// Original: 0x407b13 CControlSgDlg::OnPatternGray30Ire
void CControlSgDlg::OnPatternGray30Ire() { SetPattern(9); }
// Original: 0x407b91 CControlSgDlg::OnPatternBlack
void CControlSgDlg::OnPatternBlack() { SetPattern(10); }
// Original: 0x407c0f CControlSgDlg::OnPattern6PctWhite
void CControlSgDlg::OnPattern6PctWhite() { SetPattern(11); }
// Original: 0x407c8d CControlSgDlg::OnColorRgb
void CControlSgDlg::OnColorRgb() { SetColor(3); }
// Original: 0x407d0d CControlSgDlg::OnColorR
void CControlSgDlg::OnColorR() { SetColor(0); }
// Original: 0x407d8d CControlSgDlg::OnColorG
void CControlSgDlg::OnColorG() { SetColor(1); }
// Original: 0x407e0d CControlSgDlg::OnColorB
void CControlSgDlg::OnColorB() { SetColor(2); }
// Original: 0x407e8d CControlSgDlg::OnColorRB
void CControlSgDlg::OnColorRB() { SetColor(4); }
// Original: 0x407f0d CControlSgDlg::OnColorRG
void CControlSgDlg::OnColorRG() { SetColor(5); }
// Original: 0x407f8d CControlSgDlg::OnColorBG
void CControlSgDlg::OnColorBG() { SetColor(6); }
// Original: 0x40800d CControlSgDlg::OnNormal
void CControlSgDlg::OnNormal() { SetInverse(0); }
// Original: 0x40808d CControlSgDlg::OnInvert
void CControlSgDlg::OnInvert() { SetInverse(1); }

// Original: 0x40810d CControlSgDlg::ShowTimingName
void CControlSgDlg::ShowTimingName(int n) { m_view.SetControlText(IDC_CSG_SIG_NO, PFmt("%-2d", n + 1)); }

// Original: 0x4081a0 CControlSgDlg::OnCtlColor
CtlColorResult CControlSgDlg::OnCtlColor(int, int ctlType) const {
    switch (ctlType) {
    case kCTLCOLOR_DLG: return MakeCtlColor(true, -1, kCsgBrushDlg);
    case kCTLCOLOR_EDIT: return MakeCtlColor(true, 0, kCsgBrushEdit);
    case kCTLCOLOR_LISTBOX: return MakeCtlColor(true, 0, kCsgBrushList);
    case kCTLCOLOR_STATIC: return MakeCtlColor(true, -1, kCsgBrushStatic);
    default: return CtlColorResult();
    }
}

// Original: 0x408257 CControlSgDlg::OnOK
void CControlSgDlg::OnOK() {
    m_env.host->MdlExitSgMode(1);
    m_env.sg->SgInit();
    m_view.EndDialog(kIDOK);
}

// Original: 0x4082d3 CControlSgDlg::PreTranslateMessage
int CControlSgDlg::PreTranslateMessage(unsigned message, unsigned key) {
    if (message != kWM_KEYDOWN) return 0;
    int idx = -1;
    if (key == '0' || key == 0x60) idx = 9;
    else if (key >= '1' && key <= '9') idx = static_cast<int>(key - '1');
    else if (key >= 0x61 && key <= 0x69) idx = static_cast<int>(key - 0x61);
    if (idx >= 0) {
        m_view.ListSetCurSel(IDC_CSG_TIMING_LIST, idx);
        OnDblclkTiming();
        return 1;
    }
    if (key == kVK_RETURN) {
        const int focus = m_view.GetFocusControl();
        if (focus == IDC_CSG_TIMING_LIST) OnDblclkTiming();
        if (focus == IDC_CSG_OK) OnOK();
        return 1;
    }
    if (key == kVK_ESCAPE) {
        OnOK();
        return 1;
    }
    return 0;
}

// =============================================================================================
// CContSgPatternDlg

static const PresetMsgMapEntry kContSgEntries[] = {
    {kWM_COMMAND, 0, 0x81, 0x81, 0xc, 0x40978b, "OnPatn1"},
    {kWM_COMMAND, 0, 0x8a, 0x8a, 0xc, 0x4097bd, "OnPatn10"},
    {kWM_COMMAND, 0, 0x8b, 0x8b, 0xc, 0x4097f0, "OnPatn11"},
    {kWM_COMMAND, 0, 0x8c, 0x8c, 0xc, 0x409823, "OnPatn12"},
    {kWM_COMMAND, 0, 0x8d, 0x8d, 0xc, 0x409856, "OnPatn13"},
    {kWM_COMMAND, 0, 0x8e, 0x8e, 0xc, 0x409889, "OnPatn14"},
    {kWM_COMMAND, 0, 0x8f, 0x8f, 0xc, 0x4098bc, "OnPatn15"},
    {kWM_COMMAND, 0, 0x90, 0x90, 0xc, 0x4098ef, "OnPatn16"},
    {kWM_COMMAND, 0, 0x91, 0x91, 0xc, 0x409922, "OnPatn17"},
    {kWM_COMMAND, 0, 0x92, 0x92, 0xc, 0x409955, "OnPatn18"},
    {kWM_COMMAND, 0, 0x93, 0x93, 0xc, 0x409988, "OnPatn19"},
    {kWM_COMMAND, 0, 0x82, 0x82, 0xc, 0x4099bb, "OnPatn2"},
    {kWM_COMMAND, 0, 0x94, 0x94, 0xc, 0x4099ee, "OnPatn20"},
    {kWM_COMMAND, 0, 0x95, 0x95, 0xc, 0x409a21, "OnPatn21"},
    {kWM_COMMAND, 0, 0x96, 0x96, 0xc, 0x409a54, "OnPatn22"},
    {kWM_COMMAND, 0, 0x97, 0x97, 0xc, 0x409a87, "OnPatn23"},
    {kWM_COMMAND, 0, 0x98, 0x98, 0xc, 0x409aba, "OnPatn24"},
    {kWM_COMMAND, 0, 0x99, 0x99, 0xc, 0x409aed, "OnPatn25"},
    {kWM_COMMAND, 0, 0x9a, 0x9a, 0xc, 0x409b20, "OnPatn26"},
    {kWM_COMMAND, 0, 0x9b, 0x9b, 0xc, 0x409b53, "OnPatn27"},
    {kWM_COMMAND, 0, 0x9c, 0x9c, 0xc, 0x409b86, "OnPatn28"},
    {kWM_COMMAND, 0, 0x9d, 0x9d, 0xc, 0x409bb9, "OnPatn29"},
    {kWM_COMMAND, 0, 0x83, 0x83, 0xc, 0x409bec, "OnPatn3"},
    {kWM_COMMAND, 0, 0x9e, 0x9e, 0xc, 0x409c1f, "OnPatn30"},
    {kWM_COMMAND, 0, 0x84, 0x84, 0xc, 0x409c52, "OnPatn4"},
    {kWM_COMMAND, 0, 0x85, 0x85, 0xc, 0x409c85, "OnPatn5"},
    {kWM_COMMAND, 0, 0x86, 0x86, 0xc, 0x409cb8, "OnPatn6"},
    {kWM_COMMAND, 0, 0x87, 0x87, 0xc, 0x409ceb, "OnPatn7"},
    {kWM_COMMAND, 0, 0x88, 0x88, 0xc, 0x409d1e, "OnPatn8"},
    {kWM_COMMAND, 0, 0x89, 0x89, 0xc, 0x409d51, "OnPatn9"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kContSgMap = {"CDialog", kContSgEntries};

// Original: 0x4087c0 CContSgPatternDlg::CContSgPatternDlg
CContSgPatternDlg::CContSgPatternDlg(const PresetDlgEnv& env, IPresetDlgView& view) : m_env(env), m_view(view) {}

// Original: 0x409dc0 CContSgPatternDlg::~CContSgPatternDlg
// Original: 0x409d90 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CContSgPatternDlg; if (flags & 1) CObject::operator delete)
CContSgPatternDlg::~CContSgPatternDlg() = default;

// Original: 0x408d0f CContSgPatternDlg::GetMessageMap
const PresetMsgMap* CContSgPatternDlg::GetMessageMap() { return &kContSgMap; }

// Original: 0x408d05 CContSgPatternDlg::_GetBaseMessageMap
const char* CContSgPatternDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x408a29 CContSgPatternDlg::DoDataExchange
const std::vector<DdxBinding>& CContSgPatternDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = [] {
        // DDX order of the 30 buttons (member offsets this+0x60 + 0x40*k).
        static const int ids[30] = {0x84, 0x89, 0x88, 0x87, 0x86, 0x85, 0x9e, 0x83, 0x9d, 0x9c,
                                    0x9b, 0x9a, 0x99, 0x98, 0x97, 0x96, 0x95, 0x94, 0x82, 0x93,
                                    0x92, 0x91, 0x90, 0x8f, 0x8e, 0x8d, 0x8c, 0x8b, 0x8a, 0x81};
        std::vector<DdxBinding> v;
        for (int k = 0; k < 30; ++k) v.push_back({ids[k], 0x60u + 0x40u * k, "CButton"});
        return v;
    }();
    return b;
}

bool CContSgPatternDlg::OnCommand(int id, int code) {
    if (code != 0 || id < IDC_CONTSG_PATN1 || id > IDC_CONTSG_PATN1 + 29) return false;
    Patn(id - IDC_CONTSG_PATN1 + 1);
    return true;
}

// Original: 0x408d1f CContSgPatternDlg::OnInitDialog
int CContSgPatternDlg::OnInitDialog() {
    const ChsBlock* c = m_env.Chs();
    for (int i = 0; i < 30; ++i) {
        const short reg = c->thunkRegs[i];
        // A non-positive handle (0, or 0xCDCD junk = negative) hides the button.
        if (reg <= 0) m_view.ShowControl(IDC_CONTSG_PATN1 + i, kSW_HIDE);
        else m_view.SetControlText(IDC_CONTSG_PATN1 + i, m_env.RegName(reg));
    }
    return 1;
}

void CContSgPatternDlg::Patn(int k) {
    m_env.io->WriteReg(static_cast<WORD>(m_env.Chs()->thunkRegs[k - 1]), 1, 1);
}

// Original: 0x40978b CContSgPatternDlg::OnPatn1
void CContSgPatternDlg::OnPatn1() { Patn(1); }
// Original: 0x4099bb CContSgPatternDlg::OnPatn2
void CContSgPatternDlg::OnPatn2() { Patn(2); }
// Original: 0x409bec CContSgPatternDlg::OnPatn3
void CContSgPatternDlg::OnPatn3() { Patn(3); }
// Original: 0x409c52 CContSgPatternDlg::OnPatn4
void CContSgPatternDlg::OnPatn4() { Patn(4); }
// Original: 0x409c85 CContSgPatternDlg::OnPatn5
void CContSgPatternDlg::OnPatn5() { Patn(5); }
// Original: 0x409cb8 CContSgPatternDlg::OnPatn6
void CContSgPatternDlg::OnPatn6() { Patn(6); }
// Original: 0x409ceb CContSgPatternDlg::OnPatn7
void CContSgPatternDlg::OnPatn7() { Patn(7); }
// Original: 0x409d1e CContSgPatternDlg::OnPatn8
void CContSgPatternDlg::OnPatn8() { Patn(8); }
// Original: 0x409d51 CContSgPatternDlg::OnPatn9
void CContSgPatternDlg::OnPatn9() { Patn(9); }
// Original: 0x4097bd CContSgPatternDlg::OnPatn10
void CContSgPatternDlg::OnPatn10() { Patn(10); }
// Original: 0x4097f0 CContSgPatternDlg::OnPatn11
void CContSgPatternDlg::OnPatn11() { Patn(11); }
// Original: 0x409823 CContSgPatternDlg::OnPatn12
void CContSgPatternDlg::OnPatn12() { Patn(12); }
// Original: 0x409856 CContSgPatternDlg::OnPatn13
void CContSgPatternDlg::OnPatn13() { Patn(13); }
// Original: 0x409889 CContSgPatternDlg::OnPatn14
void CContSgPatternDlg::OnPatn14() { Patn(14); }
// Original: 0x4098bc CContSgPatternDlg::OnPatn15
void CContSgPatternDlg::OnPatn15() { Patn(15); }
// Original: 0x4098ef CContSgPatternDlg::OnPatn16
void CContSgPatternDlg::OnPatn16() { Patn(16); }
// Original: 0x409922 CContSgPatternDlg::OnPatn17
void CContSgPatternDlg::OnPatn17() { Patn(17); }
// Original: 0x409955 CContSgPatternDlg::OnPatn18
void CContSgPatternDlg::OnPatn18() { Patn(18); }
// Original: 0x409988 CContSgPatternDlg::OnPatn19
void CContSgPatternDlg::OnPatn19() { Patn(19); }
// Original: 0x4099ee CContSgPatternDlg::OnPatn20
void CContSgPatternDlg::OnPatn20() { Patn(20); }
// Original: 0x409a21 CContSgPatternDlg::OnPatn21
void CContSgPatternDlg::OnPatn21() { Patn(21); }
// Original: 0x409a54 CContSgPatternDlg::OnPatn22
void CContSgPatternDlg::OnPatn22() { Patn(22); }
// Original: 0x409a87 CContSgPatternDlg::OnPatn23
void CContSgPatternDlg::OnPatn23() { Patn(23); }
// Original: 0x409aba CContSgPatternDlg::OnPatn24
void CContSgPatternDlg::OnPatn24() { Patn(24); }
// Original: 0x409aed CContSgPatternDlg::OnPatn25
void CContSgPatternDlg::OnPatn25() { Patn(25); }
// Original: 0x409b20 CContSgPatternDlg::OnPatn26
void CContSgPatternDlg::OnPatn26() { Patn(26); }
// Original: 0x409b53 CContSgPatternDlg::OnPatn27
void CContSgPatternDlg::OnPatn27() { Patn(27); }
// Original: 0x409b86 CContSgPatternDlg::OnPatn28
void CContSgPatternDlg::OnPatn28() { Patn(28); }
// Original: 0x409bb9 CContSgPatternDlg::OnPatn29
void CContSgPatternDlg::OnPatn29() { Patn(29); }
// Original: 0x409c1f CContSgPatternDlg::OnPatn30
void CContSgPatternDlg::OnPatn30() { Patn(30); }

// =============================================================================================
// CManualSgDlg

// Original: 0x41dbcf _StaticCtor_g_manualSgLabels
ManualSgTable::ManualSgTable() {
    static const char* const init[87] = {
        "NON", "", "",            "Mode", "", "",           "Timing Name", "", "",
        "Resolution", "", "",     "Interlace", "", "",      "Dot Clock", "", "[MHz]",
        "H Frequency", "", "[KHz]", "H Total", "", "[uSec]", "H Blanking", "", "[uSec]",
        "H Front ", "", "[uSec]", "H Sync", "", "[uSec]",   "H Back", "", "[uSec]",
        "H Active", "", "[uSec]", "V Frequency", "", "[Hz]", "V Total", "", "[Line]",
        "V Blanking", "", "[Line]", "V Front ", "", "[Line]", "V Sync", "", "[Line]",
        "V Back", "", "[Line]",   "V Active", "", "[Line]", "Sync Type", "", "",
        "H polality", "", "",     "V Polarity", "", "",     "Pattern", "", "",
        "Color", "", "",          "END", "", "",            "", "", "",
        "", "", "",               "", "", "",
    };
    for (int i = 0; i < 87; ++i) cell[i] = init[i];
}

// The one ManualSgTable holds two globals of ManualSgDlg.cpp: the CString[87] table 0x45fc40 and the
// CString[5] 0x45fc28 (the rebuild keeps element 0, infoText, the only one read or written). Its
// definition is the counterpart of the VC6 static-init glue of both:
// Original: 0x41dbc0 (compiler-generated: $E1 _StaticInit_g_manualSgLabels = $E2 0x41dbcf + $E3)
// Original: 0x41e0ed (compiler-generated: $E3 _StaticAtexit_g_manualSgLabels = atexit($E4))
// Original: 0x41e0ff (compiler-generated: $E4 _StaticDtor_g_manualSgLabels = eh vector dtor, 87 x ~CString at 0x45fc40)
// Original: 0x41e117 (compiler-generated: $E1 _StaticInit_g_manualSgText5)
// Original: 0x41e126 (compiler-generated: $E2 _StaticCtor_g_manualSgText5 = eh vector ctor, 5 x CString at 0x45fc28)
// Original: 0x41e143 (compiler-generated: $E3 _StaticAtexit_g_manualSgText5)
// Original: 0x41e155 (compiler-generated: $E4 _StaticDtor_g_manualSgText5 = 5 x ~CString at 0x45fc28)
ManualSgTable& g_manualSgLabels() {
    static ManualSgTable t;
    return t;
}

static const PresetMsgMapEntry kManualSgEntries[] = {{0, 0, 0, 0, 0, 0, nullptr}};
static const PresetMsgMap kManualSgMap = {"CDialog", kManualSgEntries};

// Original: 0x41e16d CManualSgDlg::CManualSgDlg
CManualSgDlg::CManualSgDlg(const PresetDlgEnv& env, IManualSgView& view, ManualSgTable& table)
    : m_env(env), m_view(view), m_t(table) {}

// Original: 0x415370 CManualSgDlg::~CManualSgDlg
// Original: 0x41ea40 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CManualSgDlg 0x415370; if (flags & 1) CObject::operator delete)
CManualSgDlg::~CManualSgDlg() = default;

// Original: 0x41e207 CManualSgDlg::GetMessageMap
const PresetMsgMap* CManualSgDlg::GetMessageMap() { return &kManualSgMap; }

// Original: 0x41e1fd CManualSgDlg::_GetBaseMessageMap
const char* CManualSgDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x41e1cf CManualSgDlg::DoDataExchange
const std::vector<DdxBinding>& CManualSgDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = {{0x44e, 0x60, "CMSFlexGrid"}};
    return b;
}

// Original: 0x41e217 CManualSgDlg::OnInitDialog
int CManualSgDlg::OnInitDialog() {
    IManualSgView& v = m_view;
    const int g = IDC_MSG_GRID;
    const SgTiming& t = m_env.sg->GetSgTiming();
    const SgPatternState& ps = m_env.sg->GetSgPatternState();
    v.GridSetColWidth(g, 0, 400);
    v.GridSetColWidth(g, 1, 2000);
    v.GridSetColWidth(g, 2, 2000);
    v.GridSetColWidth(g, 3, 1000);
    v.GridSetRow(g, 0);
    v.GridSetCol(g, 1);
    v.GridSetText(g, "    ITEM");
    v.GridSetCol(g, 2);
    v.GridSetText(g, "     VALUE");
    v.GridSetCol(g, 3);
    v.GridSetText(g, " UNIT");

    if (t.modeNo > 100 && t.modeNo < 200) m_t.Value(1) = PFmt("ADJ_%-2d", t.modeNo - 100);
    else m_t.Value(1) = PFmt("%2d", t.modeNo);
    if (t.modeNo == 201) m_t.Value(1) = "Prime Mode";
    m_t.Value(2) = std::string(t.signalName, strnlen(t.signalName, 16));
    m_t.Value(3) = std::string(t.resolution, strnlen(t.resolution, 16));
    m_t.Value(4) = (t.interlace == 0) ? "NON Interlace" : "Interlace";
    m_t.Value(5) = PFmt("%4.3f", (double)t.dotClockMHz);
    // fld hFreq; fdiv dword 1000.0f; fstp qword: the quotient goes to Format unrounded (double), not via
    // a float. (An earlier rebuild divided in float: "15.000" instead of "15.001" for 15000.5 Hz.)
    m_t.Value(6) = PFmt("%4.3f", (double)t.hFreqHz / 1000.0);
    m_t.Value(7) = PFmt("%3.3f", (double)t.hTotalUs);
    m_t.Value(8) = PFmt(" %3.3f", (double)t.hBlankUs);
    m_t.Value(9) = PFmt(" %3.3f", (double)t.hFrontPorchUs);
    m_t.Value(10) = PFmt(" %3.3f", (double)t.hSyncUs);
    m_t.Value(11) = PFmt(" %3.3f", (double)t.hBackPorchUs);
    m_t.Value(12) = PFmt(" %3.3f", (double)t.hActiveUs);
    m_t.Value(13) = PFmt("%3.3f", (double)t.vFreqHz);
    m_t.Value(14) = PFmt("%3d", t.vTotal);
    m_t.Value(15) = PFmt("%3d", t.vBlank);
    m_t.Value(16) = PFmt("%3d", t.vFrontPorch);
    m_t.Value(17) = PFmt("%3d", t.vSync);
    m_t.Value(18) = PFmt("%3d", t.vBackPorch);
    m_t.Value(19) = PFmt("%3d", t.vActive);
    // ORIGINAL BUG: the "else" branches write " dummy " into the H polarity value (row 21), not the sync
    // type (row 20); row 21 is overwritten just below, and row 20 keeps the text of the last sync type
    // that was set (in this or an earlier dialog) when none of the three flags is set.
    if (t.separateSync == 1) m_t.Value(20) = " External"; else m_t.Value(21) = " dummy ";
    if (t.compositeSync == 1) m_t.Value(20) = " Composite"; else m_t.Value(21) = " dummy ";
    if (t.syncOnGreen == 1) m_t.Value(20) = " Sync on Green"; else m_t.Value(21) = " dummy ";
    m_t.Value(21) = (t.hSyncNegative == 0) ? " +" : " -";
    m_t.Value(22) = (t.vSyncNegative == 0) ? " +" : " -";
    static const char* const kPtn[14] = {"CROSSHATCH", "PATT_MEME", "GRAYSCALE", "WHITE", "PATT_USER_1",
                                         "PATT_MOIRE", "PATT_43_HATCH", "PATT_54_HATCH", "SMALL_HATCH",
                                         "GRAY(30IRE)", "BLACK", "6%_WHITE", "PATT_USER_2", "Special WHITE"};
    m_t.Value(23) = (ps.pattern >= 0 && ps.pattern <= 13) ? kPtn[ps.pattern] : "CROSSHATCH";
    static const char* const kCol[7] = {"GUN_R", "GUN_G", "GUN_B", "Normal(RGB)", "GUN_RB", "GUN_RG", "GUN_BG"};
    m_t.Value(24) = (ps.color >= 0 && ps.color <= 6) ? kCol[ps.color] : "Normal(RGB)";
    if (m_t.infoFlag == 1) {
        m_t.Label(25) = "Information";
        m_t.Label(26) = "END";
        m_t.Value(25) = m_t.infoText;
    } else {
        m_t.Label(25) = "END";
    }
    for (short r = 1; r <= 0x1d; ++r) {
        v.GridSetRow(g, r);
        v.GridSetRowHeight(g, r, 0xf0);
        // DEVIATION: the original would read row 29 past the table if no "END" was found; row 25 or 26
        // always holds one, so the guard never triggers.
        if (r >= 29 || m_t.Label(r) == "END") {
            v.GridSetRows(g, r);
            break;
        }
        v.GridSetCol(g, 0);
        v.GridSetText(g, PFmt("%d", r));   // _itoa(r, buf, 10)
        v.GridSetCol(g, 1);
        v.GridSetText(g, m_t.Label(r));
        v.GridSetCol(g, 2);
        v.GridSetCellAlignment(g, 7);
        v.GridSetText(g, m_t.Value(r));
        v.GridSetCol(g, 3);
        v.GridSetCellAlignment(g, 1);
        v.GridSetText(g, m_t.Unit(r));
    }
    return 1;
}

} // namespace windas
