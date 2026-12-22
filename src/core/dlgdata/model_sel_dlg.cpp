// CModelSelDlg logic.
#include "dlgdata/model_sel_dlg.h"
#include <cstring>
#include <utility>

namespace windas {

namespace {
std::string Fld(const char* p, std::size_t n)
{
    std::size_t k = 0;
    while (k < n && p[k]) ++k;
    return std::string(p, k);
}
} // namespace

static const DlgMsgMapEntry kModelSelEntries[] = {
    {kWM_CTLCOLOR, 0, 0, 0, kAfxSig_hDWw, 0x423769, "OnCtlColor"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const DlgMsgMap kModelSelMap = {"CDialog", kModelSelEntries};   // 0x4517a0

static const DlgEventSinkEntry kModelSelSink[] = {
    {CModelSelDlg::IDC_GRID, kDISPID_CLICK, "", 0x4243bd, "OnClickGrid"},
    {CModelSelDlg::IDC_GRID, kDISPID_DBLCLICK, "", 0x4244b8, "SelectModelRow"},
    {0, 0, nullptr, 0, nullptr},
};
static const DlgEventSinkMap kModelSelSinkMap = {"CDialog", kModelSelSink};   // 0x4517d8

// Original: 0x422a55 CModelSelDlg::CModelSelDlg
CModelSelDlg::CModelSelDlg(DlgGlobals& g, IModelSelView& view, IModelSelOps& ops, const ModelDbContext& db)
    : m_g(g), m_view(view), m_ops(ops), m_db(db)
{
    // ModelDb_GetCount -> +0x6a, calloc(n, 0x80) -> +0x60, calloc(n, 2) -> +0x98 (copied to +0x9c), n -> +0x90,
    // ModelDb_Read, decode (name 0x13, mdlFile 9, catsProc 9, desc 0x27), order[i] = i + 1, LoadLookups(0).
    m_nModels = ModelDb_GetCount(m_db);
    if (m_nModels > 0) {
        m_models.assign(static_cast<std::size_t>(m_nModels), ModelRecord{});
        ModelDb_Read(m_db, m_models.data(), m_nModels);
        for (ModelRecord& r : m_models) ModelDb_DecodeRecord(r);
    } else {
        m_nModels = 0;   // DEVIATION: GetCount -1 (no file) would calloc(-1); here an empty list
    }
    m_nRows = m_nModels;
    for (short i = 0; i < m_nModels; ++i) m_order.push_back(static_cast<short>(i + 1));
    LoadLookups(0);
}

// Original: 0x422dd3 CModelSelDlg::~CModelSelDlg
// Original: 0x424700 (scalar deleting destructor)
CModelSelDlg::~CModelSelDlg() = default;   // frees the arrays, ModelDb_FreeDisplayTable, deletes the brushes

// Original: 0x423018 DoDataExchange
std::vector<int> CModelSelDlg::DdxControls() { return {IDC_MODEL, IDC_LIST, IDC_GRID}; }

// Original: 0x423082 CModelSelDlg::GetMessageMap
const DlgMsgMap* CModelSelDlg::GetMessageMap() { return &kModelSelMap; }

// Original: 0x423078 CModelSelDlg::_GetBaseMessageMap
const char* CModelSelDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x423c45 CModelSelDlg::GetEventSinkMap
const DlgEventSinkMap* CModelSelDlg::GetEventSinkMap() { return &kModelSelSinkMap; }

// Original: 0x423c3b CModelSelDlg::_GetBaseEventSinkMap
const char* CModelSelDlg::_GetBaseEventSinkMap() { return "CDialog"; }

// Original: 0x423092 CModelSelDlg::OnInitDialog
int CModelSelDlg::OnInitDialog()
{
    FillGrid(0, 0);
    m_view.GridSetRow(1);
    m_view.GridSetCol(1);
    m_view.GridSetFocus();
    return 0;   // focus set explicitly
}

// Original: 0x42312f CModelSelDlg::FillGrid
// resort == 0: set the grid up (9 columns, row numbers, headers) and build the display table;
// else count = rows already in the table (after a sort). Then one grid row per display row.
void CModelSelDlg::FillGrid(short resort, short count)
{
    if (resort == 0) {
        // The grid is sized from the record count (+0x6a), not from `count` (0 from OnInitDialog).
        m_view.GridSetCols(9);
        m_view.GridSetRows(m_nModels + 1);
        if (m_nModels < 20) m_view.GridSetRows(0x15);
        static const int kWidths[9] = {0x258, 0x960, 0x384, 0, 0, 0x690, 0, 0x384, 0x122a};
        for (int c = 0; c < 9; ++c) m_view.GridSetColWidth(c, kWidths[c]);
        m_view.GridSetCol(0);
        m_headerRows = m_nModels < 20 ? 20 : m_nModels;
        for (int r = 1; r <= m_headerRows; ++r) {
            m_view.GridSetRowHeight(r, 0x12c);
            m_view.GridSetRow(r);
            m_view.GridSetText(StrFormat("%d", r));
        }
        m_view.GridSetRow(0);
        static const char* const kHeaders[8] = {"MODEL NAME", "CH", "MODEL FILE", "CATS PROC",
                                                "CUSTOMER", "COM TYPE", " VER ", "DESCRIPTION"};
        for (int c = 1; c <= 8; ++c) {
            m_view.GridSetCol(c);
            m_view.GridSetCellAlignment(4);   // flexAlignCenterCenter
            m_view.GridSetText(kHeaders[c - 1]);
        }
        m_nDisplay = ModelDb_BuildDisplayTable(m_db, m_display);
        if (m_nDisplay < 0) m_nDisplay = 0;   // DEVIATION: -1 (no file) gives an empty grid
    } else {
        m_nDisplay = count;
    }
    m_view.GridSetRedraw(false);
    // ORIGINAL BUG: the original loops i = 0..count inclusive, reading one row past the display table
    // and calling SetRow(count + 1) (an error box from the grid when count + 1 >= Rows).
    // DEVIATION: stop at count - 1. UNSURE: whether the grid's extra empty rows hid this.
    for (int i = 0; i < m_nDisplay && i < static_cast<int>(m_display.size()); ++i) {
        const ModelDisplayRow& d = m_display[static_cast<std::size_t>(i)];
        m_view.GridSetRow(i + 1);
        const std::string fields[8] = {Fld(d.name, sizeof d.name),         Fld(d.chassis, sizeof d.chassis),
                                       Fld(d.mdlFile, sizeof d.mdlFile),   Fld(d.catsProc, sizeof d.catsProc),
                                       Fld(d.customer, sizeof d.customer), Fld(d.comType, sizeof d.comType),
                                       Fld(d.version, sizeof d.version),   Fld(d.desc, sizeof d.desc)};
        for (int c = 1; c <= 8; ++c) {
            m_view.GridSetCol(c);
            m_view.GridSetCellAlignment(1);   // flexAlignLeftCenter
            m_view.GridSetText(fields[c - 1]);
        }
    }
    m_view.GridSetRedraw(true);
}

// Original: 0x423769 CModelSelDlg::OnCtlColor
CtlColorResult CModelSelDlg::OnCtlColor(int nCtlColor) const
{
    return DlgCtlColor3(nCtlColor, kBrushDlg, kBrushList, kBrushStatic);
}

// Original: 0x4237f6 CModelSelDlg::OnCancel
void CModelSelDlg::OnCancel() { m_view.EndDialog(kIDCANCEL); }

// Original: 0x423809 CModelSelDlg::OnOK
void CModelSelDlg::OnOK() { m_view.EndDialog(kIDOK); }

// Original: 0x42381c CModelSelDlg::LoadLookups
// which: 0 = all, 1 = chassis (cya), 2 = customer (cus), 3 = COM type (cmm), 4 = version (mai).
// Each table gets count + 10 records (10 when the count is < 1) and is read when count >= 1.
void CModelSelDlg::LoadLookups(short which)
{
    if (which == 0 || which == 1) {
        m_nCya = CyaDb_GetCount(m_db.exeDir);
        m_cya.assign(static_cast<std::size_t>(m_nCya < 1 ? 10 : m_nCya + 10), LookupRecord{});
        if (m_nCya >= 1) CyaDb_Read(m_db.exeDir, m_cya.data(), m_nCya);
    }
    if (which == 0 || which == 2) {
        m_nCus = CusDb_GetCount(m_db.exeDir);
        m_cus.assign(static_cast<std::size_t>(m_nCus < 1 ? 10 : m_nCus + 10), CustomerRecord{});
        if (m_nCus >= 1) CusDb_Read(m_db.exeDir, m_cus.data(), m_nCus);
    }
    if (which == 0 || which == 3) {
        m_nCmm = CmmDb_GetCount(m_db.exeDir);
        m_cmm.assign(static_cast<std::size_t>(m_nCmm < 1 ? 10 : m_nCmm + 10), LookupRecord{});
        if (m_nCmm >= 1) CmmDb_Read(m_db.exeDir, m_cmm.data(), m_nCmm);
    }
    if (which == 0 || which == 4) {
        m_nMai = MaiDb_GetCount(m_db.exeDir);
        m_mai.assign(static_cast<std::size_t>(m_nMai < 1 ? 10 : m_nMai + 10), LookupRecord{});
        if (m_nMai >= 1) MaiDb_Read(m_db.exeDir, m_mai.data(), m_nMai);
    }
}

// Original: 0x423acc CModelSelDlg::SaveLookups (no callers in the original)
void CModelSelDlg::SaveLookups(short which)
{
    if ((which == 0 || which == 1) && m_nCya > 0) m_ops.WriteCya(m_cya, m_nCya);
    if ((which == 0 || which == 2) && m_nCus > 0) m_ops.WriteCus(m_cus, m_nCus);
    if ((which == 0 || which == 3) && m_nCmm > 0) m_ops.WriteCmm(m_cmm, m_nCmm);
    if ((which == 0 || which == 4) && m_nMai > 0) m_ops.WriteMai(m_mai, m_nMai);
}

// Exchange sort on one display column; rows, model records and order[] move together.
template <class KeyFn> void CModelSelDlg::SortBy(KeyFn key)
{
    const int n = m_nDisplay;
    const int lim = static_cast<int>(m_display.size() < m_models.size() ? m_display.size() : m_models.size());
    for (int i = 0; i < n - 1 && i < lim; ++i) {
        for (int j = i + 1; j < n && j < lim; ++j) {
            if (std::strcmp(key(m_display[i]).c_str(), key(m_display[j]).c_str()) > 0) {
                std::swap(m_display[i], m_display[j]);
                std::swap(m_models[i], m_models[j]);
                if (j < static_cast<int>(m_order.size())) std::swap(m_order[i], m_order[j]);
            }
        }
    }
    FillGrid(1, m_nDisplay);
}

// Original: 0x423c55 CModelSelDlg::SortByName
void CModelSelDlg::SortByName()
{
    SortBy([](const ModelDisplayRow& d) { return Fld(d.name, sizeof d.name); });
}

// Original: 0x423ecb CModelSelDlg::SortByChassis
void CModelSelDlg::SortByChassis()
{
    SortBy([](const ModelDisplayRow& d) { return Fld(d.chassis, sizeof d.chassis); });
}

// Original: 0x424144 CModelSelDlg::SortByCustomer
void CModelSelDlg::SortByCustomer()
{
    SortBy([](const ModelDisplayRow& d) { return Fld(d.customer, sizeof d.customer); });
}

// Original: 0x4243bd CModelSelDlg::OnClickGrid
// A click on the first data row with the header selected (row 1, RowSel > 1) sorts by the column:
// MODEL NAME, CH or CUSTOMER.
void CModelSelDlg::OnClickGrid()
{
    int row = m_view.GridGetRow();
    int col = m_view.GridGetCol();
    int rowSel = m_view.GridGetRowSel();
    if (row != 1 || rowSel - 1 <= 0) return;
    if (col == 1) SortByName();
    else if (col == 2) SortByChassis();
    else if (col == 5) SortByCustomer();
}

// Original: 0x4244b8 ECS_TYPE
// Selects the model of the current grid row: EcsSetType(COM type), registry ECS_TYPE, title static,
// g_strModelName / g_strMdlFile (".mdl" added), PREV_* registry values, reload the model. The dialog stays
// open.
void CModelSelDlg::SelectModelRow()
{
    int i = m_view.GridGetRow() - 1;
    // UNSURE: the original accepts i == -1 (header row) and indexes record -1; guarded here.
    if (i < 0 || i >= m_nModels || i >= static_cast<int>(m_display.size())) return;
    const ModelRecord& rec = m_models[static_cast<std::size_t>(i)];
    const ModelDisplayRow& d = m_display[static_cast<std::size_t>(i)];
    m_ops.EcsSetType(rec.comType);
    if (m_g.settings) m_g.settings->WriteInt("WINDAS", "ECS_TYPE", rec.comType);
    std::string name = Fld(d.name, sizeof d.name);
    m_view.SetControlText(IDC_MODEL, name);
    m_g.modelName = name;
    m_g.mdlFile = Fld(d.mdlFile, sizeof d.mdlFile) + ".mdl";
    m_ops.SaveLastModelToRegistry();
    m_ops.ReloadCurrentModel();
}

// Original: 0x42460c CModelSelDlg::PreTranslateMessage
// Grid navigation keys go to the grid; Enter on the grid selects, elsewhere OK; Esc cancels; End, Home and
// every other key are swallowed. Returns 1 = handled, 0 = CDialog::PreTranslateMessage.
int CModelSelDlg::PreTranslateMessage(int message, int wParam)
{
    if (message != kWM_KEYDOWN) return 0;
    switch (wParam) {
    case kVK_TAB:
    case kVK_PRIOR:
    case kVK_NEXT:
    case kVK_UP:
    case kVK_DOWN:
        return 0;
    case kVK_RETURN:
        if (m_view.GridHasFocus()) SelectModelRow();
        else OnOK();
        return 1;
    case kVK_ESCAPE:
        OnCancel();
        return 1;
    default:
        return 1;
    }
}

} // namespace windas
