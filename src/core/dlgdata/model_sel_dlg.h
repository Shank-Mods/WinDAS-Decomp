// CModelSelDlg (IDD 130 "Model Sel"): the model list (mdlsel.ins / .sel) in an MSFlexGrid; header click
// sorts, double-click (or Enter on the grid) selects the model: ECS type, registry, model name / .mdl file,
// reload. Ground truth: decomp/raw 0x422a55..0x424700 and the disassembly (grid calls and their arguments).
#pragma once
#include "data/model_db.h"
#include "dlgdata/dlg_common.h"
#include <string>
#include <vector>

namespace windas {

class IModelSelView : public IDlgView {
public:
    // CMSFlexGrid wrapper calls, in the order the original makes them.
    virtual void GridSetCols(int n) = 0;                 // 0x428348
    virtual void GridSetRows(int n) = 0;                 // 0x4282f6
    virtual void GridSetColWidth(int col, int w) = 0;    // 0x429a9f
    virtual void GridSetRowHeight(int row, int h) = 0;   // 0x429afe
    virtual void GridSetRow(int row) = 0;                // 0x4285b4
    virtual void GridSetCol(int col) = 0;                // 0x428606
    virtual void GridSetCellAlignment(int a) = 0;        // 0x429371
    virtual void GridSetText(const std::string& s) = 0;  // 0x428753
    virtual void GridSetRedraw(bool on) = 0;             // 0x428f46
    virtual int  GridGetRow() = 0;                       // 0x42858c
    virtual int  GridGetCol() = 0;                       // 0x4285de
    virtual int  GridGetRowSel() = 0;                    // 0x428630
    virtual void GridSetFocus() = 0;                     // CWnd::SetFocus on the grid
    virtual bool GridHasFocus() = 0;                     // CWnd::GetFocus() == &m_grid
};

// What the selection does in other areas (app: monitor_ops / app_files; ecs: EcsSetType).
class IModelSelOps {
public:
    virtual ~IModelSelOps() = default;
    virtual void EcsSetType(short comType) = 0;       // EcsSetType(record +0x2c)
    virtual void SaveLastModelToRegistry() = 0;       // 0x43e828 (PREV_KV / PREV_file)
    virtual void ReloadCurrentModel() = 0;            // 0x43e7f9 -> CWINDASDoc::LoadModel(g_strMdlFile)
    // SaveLookups writers (CMdlSel* Write 0x40479a / 0x40a48a / 0x40599a / 0x4227ba).
    virtual void WriteCya(std::vector<LookupRecord>& recs, short n) { (void)recs; (void)n; }
    virtual void WriteCus(std::vector<CustomerRecord>& recs, short n) { (void)recs; (void)n; }
    virtual void WriteCmm(std::vector<LookupRecord>& recs, short n) { (void)recs; (void)n; }
    virtual void WriteMai(std::vector<LookupRecord>& recs, short n) { (void)recs; (void)n; }
};

class CModelSelDlg {
public:
    enum { IDD = 130, IDC_MODEL = 1047, IDC_LIST = 1046, IDC_GRID = 1102 };
    // Brushes (globals 0x460580/7c/78/74/70/6c).
    static const DWORD kBrushDlg = 0xe6dcc8, kBrush7c = 0xdcb4f0, kBrush78 = 0xdcb4f0, kBrush74 = 0xdcb4f0,
                       kBrushList = 0xb4f0ff, kBrushStatic = 0xb4c8ff;

    // Original: 0x422a55 CModelSelDlg::CModelSelDlg
    CModelSelDlg(DlgGlobals& g, IModelSelView& view, IModelSelOps& ops, const ModelDbContext& db);
    // Original: 0x422dd3 CModelSelDlg::~CModelSelDlg
    // Original: 0x424700 (scalar deleting destructor, vtable slot 1)
    ~CModelSelDlg();
    // Original: 0x423018 DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x423082 CModelSelDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x423078 CModelSelDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x423c45 CModelSelDlg::GetEventSinkMap
    static const DlgEventSinkMap* GetEventSinkMap();
    // Original: 0x423c3b CModelSelDlg::_GetBaseEventSinkMap
    static const char* _GetBaseEventSinkMap();

    int OnInitDialog();
    void FillGrid(short resort, short count);
    void LoadLookups(short which);
    void SaveLookups(short which);
    void SortByName();
    void SortByChassis();
    void SortByCustomer();
    void OnClickGrid();
    void SelectModelRow();   // 0x4244b8 (named "ECS_TYPE" in decomp/raw): grid DblClick / Enter
    int PreTranslateMessage(int message, int wParam);
    void OnOK();
    void OnCancel();
    CtlColorResult OnCtlColor(int nCtlColor) const;

    // State (original offsets in layouts/dlgdata.h).
    const std::vector<ModelRecord>& Models() const { return m_models; }
    const std::vector<ModelDisplayRow>& Display() const { return m_display; }
    const std::vector<short>& Order() const { return m_order; }
    short DisplayCount() const { return m_nDisplay; }

private:
    template <class KeyFn> void SortBy(KeyFn key);
    DlgGlobals& m_g;
    IModelSelView& m_view;
    IModelSelOps& m_ops;
    ModelDbContext m_db;
    std::vector<ModelRecord> m_models;      // +0x60 calloc(n, 0x80), decoded
    short m_nModels = 0;                    // +0x6a
    std::vector<LookupRecord> m_cya;        // +0x6c (count + 10 records)
    short m_nCya = 0;                       // +0x70
    std::vector<CustomerRecord> m_cus;      // +0x74
    short m_nCus = 0;                       // +0x78
    std::vector<LookupRecord> m_cmm;        // +0x7c
    short m_nCmm = 0;                       // +0x80
    std::vector<LookupRecord> m_mai;        // +0x84
    short m_nMai = 0;                       // +0x88
    short m_nRows = 0;                      // +0x90
    // (+0x92: an unused 2-byte member in the original, see layouts/dlgdata.h; nothing here depends on it.)
    short m_nDisplay = 0;                   // +0x94 rows in the display table
    std::vector<short> m_order;             // +0x98 / +0x9c: 1..n, permuted with the rows by the sorts
    // DEVIATION: the display table is the global 0x45feec (and 0x45fee8 the header row count) in the
    // original; here they are members.
    std::vector<ModelDisplayRow> m_display;
    short m_headerRows = 0;                 // 0x45fee8
};

} // namespace windas
