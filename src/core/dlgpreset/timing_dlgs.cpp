// CDownloadTimingDlg, CUmtInitDlg, CDcnvPointDlg. See timing_dlgs.h and docs/rebuild_dlgpreset.md.
#include "dlgpreset/timing_dlgs.h"
#include "common/interfaces.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include "ecs/ecs_bus.h"

namespace windas {

// =============================================================================================
// CDownloadTimingDlg

static const PresetMsgMapEntry kDownloadTimingEntries[] = {
    {kWM_COMMAND, 0, IDC_DT_GO, IDC_DT_GO, 0xc, 0x40b5a6, "OnGo"},
    {kWM_COMMAND, 0, IDC_DT_DISPLAY, IDC_DT_DISPLAY, 0xc, 0x40b5b9, "OnDisplayData"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kDownloadTimingMap = {"CDialog", kDownloadTimingEntries};

// Original: 0x40ae80 CDownloadTimingDlg::CDownloadTimingDlg
CDownloadTimingDlg::CDownloadTimingDlg(const PresetDlgEnv& env, IDownloadTimingDlgView& view)
    : m_env(env), m_view(view) {}

// Original: 0x40b720 CDownloadTimingDlg::~CDownloadTimingDlg
// Original: 0x40b6f0 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CDownloadTimingDlg; if (flags & 1) CObject::operator delete)
CDownloadTimingDlg::~CDownloadTimingDlg() = default;

// Original: 0x40af97 CDownloadTimingDlg::GetMessageMap
const PresetMsgMap* CDownloadTimingDlg::GetMessageMap() { return &kDownloadTimingMap; }

// Original: 0x40af8d CDownloadTimingDlg::_GetBaseMessageMap
const char* CDownloadTimingDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x40af18 CDownloadTimingDlg::DoDataExchange
const std::vector<DdxBinding>& CDownloadTimingDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = {
        {IDC_DT_PROGRESS, 0x60, "CProgressCtrl"}, {IDC_DT_LIST, 0xa0, "CListBox log"},
        {IDC_DT_DISPLAY, 0xe0, "CButton Display Data"}, {IDC_DT_GO, 0x120, "CButton Go"},
    };
    return b;
}

bool CDownloadTimingDlg::OnCommand(int id, int code) {
    if (code != 0) return false;
    if (id == IDC_DT_GO) { OnGo(); return true; }
    if (id == IDC_DT_DISPLAY) { OnDisplayData(); return true; }
    return false;
}

// Original: 0x40afa7 CDownloadTimingDlg::OnInitDialog
int CDownloadTimingDlg::OnInitDialog() {
    m_displayFlag = 0;
    m_view.SetProgressRange(IDC_DT_PROGRESS, 0, 100);
    m_view.ShowControl(IDC_DT_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_DT_DISPLAY, kSW_HIDE);
    m_view.ListReset(IDC_DT_LIST);
    m_view.ListAdd(IDC_DT_LIST, PFmt("%s", " === Down Timing Data List ==="));   // CString::Format
    return 1;
}

// Original: 0x40b5a6 CDownloadTimingDlg::OnGo
void CDownloadTimingDlg::OnGo() { m_env.host->DownloadPresetTimings(); }

// Original: 0x40b5b9 CDownloadTimingDlg::OnDisplayData
void CDownloadTimingDlg::OnDisplayData() {
    if (m_displayFlag != 0) {
        m_view.ShowControl(IDC_DT_LIST, kSW_HIDE);
        m_displayFlag = 0;
    } else {
        m_view.ShowControl(IDC_DT_LIST, kSW_SHOW);
        m_displayFlag = 1;
    }
}

// Original: 0x40b603 CDownloadTimingDlg::OnOK
void CDownloadTimingDlg::OnOK() { m_view.EndDialog(kIDOK); }

// =============================================================================================
// CUmtInitDlg

static const PresetMsgMapEntry kUmtInitEntries[] = {
    {kWM_COMMAND, 0, IDC_UMT_GO, IDC_UMT_GO, 0xc, 0x43ff90, "OnGo"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kUmtInitMap = {"CDialog", kUmtInitEntries};

// Original: 0x43fec0 CUmtInitDlg::CUmtInitDlg
CUmtInitDlg::CUmtInitDlg(const PresetDlgEnv& env, IUmtInitView& view) : m_env(env), m_view(view) {}

// Original: 0x41da60 CUmtInitDlg::~CUmtInitDlg
// Original: 0x440450 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CUmtInitDlg 0x41da60; if (flags & 1) CObject::operator delete)
CUmtInitDlg::~CUmtInitDlg() = default;

// Original: 0x43ff80 CUmtInitDlg::GetMessageMap
const PresetMsgMap* CUmtInitDlg::GetMessageMap() { return &kUmtInitMap; }

// Original: 0x43ff76 CUmtInitDlg::_GetBaseMessageMap
const char* CUmtInitDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x43ff31 CUmtInitDlg::DoDataExchange
const std::vector<DdxBinding>& CUmtInitDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = {
        {IDC_UMT_GO, 0x60, "CButton Go"}, {IDC_UMT_PROGRESS, 0xa0, "CProgressCtrl"},
    };
    return b;
}

bool CUmtInitDlg::OnCommand(int id, int code) {
    if (code != 0 || id != IDC_UMT_GO) return false;
    OnGo();
    return true;
}

// Original: 0x43ff90 CUmtInitDlg::OnGo
// Writes the model's UMT table (MPU_MODE block umtNo, one row per PRE timing) into the monitor:
// for each preset p, every group with a nonzero arg-B source gets arg B = p, then the n registers of the
// std UMT block are written (deferred, flags 0) with mpuMode[umtNo-1].grid[p][k].
void CUmtInitDlg::OnGo() {
    IRegisterIO& io = *m_env.io;
    CEcsBus& bus = *m_env.bus;
    const StdBlock* s = m_env.std->GetData();
    const MdlBlock* m = m_env.Mdl();
    int pos = 0;
    // CGlobals stack helper.
    const int blockCount = m_env.std->GetCount();
    const int groupCount = bus.GetGroupCount();
    m_view.SetProgressPos(IDC_UMT_PROGRESS, pos);
    bus.ClearCache();
    m_env.host->RunStdSequenceA();
    io.WriteReg(static_cast<WORD>(m_env.Item(0x1e)), 0, 1);   // Erase_UMT

    short mpuModeNo = 0;
    int b = 0;
    int lastValue = 0;   // DEVIATION: uninitialised in the original when no UMT block / no preset is written
    bool found = false;
    for (b = 0; b < blockCount; ++b) {
        pos += 4;
        m_view.SetProgressPos(IDC_UMT_PROGRESS, pos);
        if (b < 30 && s->blocks[b].rows >= 1) {
            mpuModeNo = static_cast<short>(mpuModeNo + 1);
            if (m->umtNo == mpuModeNo) {   // int compare: zero-extended umtNo vs movsx counter (0x437fa5)
                found = true;
                break;
            }
        }
    }
    if (found) {
        const StdMpuBlock& blk = s->blocks[b];
        const int nPre = m->nPre;
        const int n = blk.n;
        // DEVIATION: the original does not range-check umtNo (1..10 MPU_MODE blocks in the file) nor
        // p / k against the 30 x 30 grid.
        const int mode = m->umtNo - 1;
        for (int p = 0; p < nPre; ++p) {
            for (int k = 0; k < n; ++k) {
                for (int g = 0; g < groupCount; ++g) {
                    EcsGroup grp = bus.GetGroup(g);
                    if (grp.ArgBSource() == 0) continue;
                    grp.raw[0x16] = static_cast<BYTE>(p);   // arg B
                    bus.SetGroup(g, grp);
                }
                const int handle = (blk.block << 8) + blk.idx[k];
                lastValue = (mode >= 0 && mode < 10 && p < 30 && k < 30) ? m->mpuMode[mode].grid[p][k] : 0;
                const int rc = io.WriteReg(static_cast<WORD>(handle), lastValue, 0);
                if (rc == kECS_ERR_LINE) {
                    m_env.host->AfxMessageBox("Check RS232C line");
                    return;
                }
            }
        }
    }
    if (m_env.host->EcsType() == 2) io.WriteReg(static_cast<WORD>(m_env.Item(0x1a)), 0, 1);   // Restore
    // When no block matched, b == blockCount here and the original reads that (unused) descriptor.
    const short postReg = (b < 30) ? s->blocks[b].postReg : 0;
    if (postReg != 0) {
        io.WriteReg(static_cast<WORD>(postReg), 0, 1);
        m_env.host->Sleep(2000);
    }
    // UNSURE: handle 1 (block 0, index 1) with the last UMT value and flags 1; the local that held the
    // last register handle is set to 1 just before. Probably meant to flush the deferred block write.
    io.WriteReg(1, lastValue, 1);
    io.WriteReg(static_cast<WORD>(m_env.Item(0x06)), m->nPre, 1);   // N_FACT_PRE
    io.WriteReg(static_cast<WORD>(m_env.Item(0x0c)), m->nPre, 1);   // NEXT_U_MODE
    m_view.SetProgressPos(IDC_UMT_PROGRESS, 100);
    m_env.host->RunStdSequenceB();
    m_view.ShowControl(IDC_UMT_PROGRESS, kSW_HIDE);
    m_view.ShowControl(IDC_UMT_GO, kSW_HIDE);
}

// =============================================================================================
// CDcnvPointDlg

static const PresetMsgMapEntry kDcnvEntries[] = {
    {kWM_COMMAND, 0, IDC_DCNV_SAVE, IDC_DCNV_SAVE, 0xc, 0x40ab9a, "OnSave"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kDcnvMap = {"CDialog", kDcnvEntries};
// AFX_EVENTSINKMAP_ENTRY: control 0x44e, DISPID -600 (DISPID_CLICK) -> OnClickGrid.
static const PresetMsgMapEntry kDcnvSinkEntries[] = {
    {0xfffffda8u, 0, IDC_DCNV_GRID, IDC_DCNV_GRID, 0, 0x40ac6a, "OnClickGrid"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kDcnvSinkMap = {"CDialog", kDcnvSinkEntries};

// Original: 0x40a630 CDcnvPointDlg::CDcnvPointDlg
CDcnvPointDlg::CDcnvPointDlg(const PresetDlgEnv& env, IDcnvPointView& view, DcnvShared& shared)
    : m_env(env), m_view(view), m_sh(shared) {}

// Original: 0x40ad70 CDcnvPointDlg::~CDcnvPointDlg
// Original: 0x40acd0 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CDcnvPointDlg; if (flags & 1) CObject::operator delete)
CDcnvPointDlg::~CDcnvPointDlg() = default;

// Original: 0x40a753 CDcnvPointDlg::GetMessageMap
const PresetMsgMap* CDcnvPointDlg::GetMessageMap() { return &kDcnvMap; }

// Original: 0x40a749 CDcnvPointDlg::_GetBaseMessageMap
const char* CDcnvPointDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x40ac5a CDcnvPointDlg::GetEventSinkMap
const PresetMsgMap* CDcnvPointDlg::GetEventSinkMap() { return &kDcnvSinkMap; }

// Original: 0x40ac50 CDcnvPointDlg::_GetBaseEventSinkMap
const char* CDcnvPointDlg::_GetBaseEventSinkMap() { return "CDialog"; }

// Original: 0x40a6d4 CDcnvPointDlg::DoDataExchange
const std::vector<DdxBinding>& CDcnvPointDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = {
        {IDC_DCNV_CLEAR, 0x64, "CButton"}, {IDC_DCNV_JUMP, 0xa4, "CButton"},
        {IDC_DCNV_SAVE, 0xe4, "CButton Save"}, {IDC_DCNV_GRID, 0x124, "CMSFlexGrid"},
    };
    return b;
}

bool CDcnvPointDlg::OnCommand(int id, int code) {
    if (code != 0 || id != IDC_DCNV_SAVE) return false;
    OnSave();
    return true;
}

// Original: 0x40a763 CDcnvPointDlg::OnInitDialog
int CDcnvPointDlg::OnInitDialog() {
    m_markCol = 0;
    m_markRow = 0;
    m_view.ShowControl(IDC_DCNV_SAVE, kSW_HIDE);
    m_view.ShowControl(IDC_DCNV_JUMP, kSW_HIDE);
    m_view.ShowControl(IDC_DCNV_CLEAR, kSW_HIDE);
    DrawGrid();
    return 1;
}

// Original: 0x40a7c8 CDcnvPointDlg::DrawGrid
int CDcnvPointDlg::DrawGrid() {
    const int g = IDC_DCNV_GRID;
    m_view.MoveWindow(400, 100, 400, 0x15e, true);
    m_cellW = static_cast<short>(0x12c0 / (m_sh.cols + 1));
    m_cellH = static_cast<short>(0xe10 / (m_sh.rows + 1));
    m_view.GridSetCols(g, m_sh.cols + 1);
    m_view.GridSetRows(g, m_sh.rows + 1);
    m_view.GridSetColWidth(g, 0, m_cellW);
    for (short c = 0; c < m_sh.cols + 1; ++c)
        for (short r = 0; r < m_sh.rows + 1; ++r) {
            m_view.GridSetCol(g, c);
            m_view.GridSetRow(g, r);
            m_view.GridSetCellAlignment(g, 4);
        }
    for (short c = 1; c <= m_sh.cols; ++c) {
        m_view.GridSetColWidth(g, c, m_cellW);
        m_view.GridSetRow(g, 0);
        m_view.GridSetCol(g, c);
        m_view.GridSetText(g, PFmt("%02d", c));
    }
    for (short r = 1; r <= m_sh.rows; ++r) {
        m_view.GridSetRowHeight(g, r, m_cellH);
        m_view.GridSetCol(g, 0);
        m_view.GridSetRow(g, r);
        m_view.GridSetText(g, PFmt("%c", r + 0x40));
    }
    return 1;
}

// Original: 0x40aa6e CDcnvPointDlg::MarkPoint
void CDcnvPointDlg::MarkPoint(short col, short row) {
    const int g = IDC_DCNV_GRID;
    if (m_markCol != 0 && m_markRow != 0) {
        m_view.GridSetCol(g, m_markCol);
        m_view.GridSetRow(g, m_markRow);
        m_view.GridSetText(g, "  ");
    }
    m_markCol = col;
    m_markRow = row;
    m_view.GridSetCol(g, col);
    m_view.GridSetRow(g, row);
    m_view.GridSetText(g, "**");
}

// Original: 0x40ab9a CDcnvPointDlg::OnSave
void CDcnvPointDlg::OnSave() {
    if (m_env.host->DebugMode())
        m_env.host->AfxMessageBox(PFmt("Dcnv Save ? -> %-10s done", m_env.RegName(m_sh.saveReg).c_str()));
    m_env.io->WriteReg(static_cast<WORD>(m_sh.saveReg), 0, 1);
    m_view.ShowControl(IDC_DCNV_SAVE, kSW_HIDE);
}

// Original: 0x40ac6a CDcnvPointDlg::OnClickGrid
void CDcnvPointDlg::OnClickGrid() {
    const int g = IDC_DCNV_GRID;
    m_sh.clickRow = m_view.GridGetRow(g);
    m_sh.clickCol = m_view.GridGetCol(g);
    m_sh.colsMinus1 = m_view.GridGetCols(g) - 1;
    m_view.NotifyStepDialog(kWM_USER + 0x64);
}

} // namespace windas
