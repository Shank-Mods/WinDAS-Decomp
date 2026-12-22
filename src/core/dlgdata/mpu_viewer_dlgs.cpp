// CMpuDlg / CViewerDlg logic.
#include "dlgdata/mpu_viewer_dlgs.h"
#include "data/chs_data.h"
#include "data/data_io.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace windas {

namespace {

const int kCommError = 0x20000001;   // CEcsBus::WriteReg result: no answer ("Check RS232C line")

std::string BlockName(const StdMpuBlock& b) { return FieldString(b.name, sizeof(b.name)); }

WORD Handle(const StdMpuBlock& b, int k)
{
    return static_cast<WORD>((static_cast<unsigned>(b.block) << 8) | b.idx[k]);
}

bool IsSpecialBlock(const std::string& name)
{
    std::string l2 = name.substr(0, 2);
    return l2 == "SP" || l2 == "sp";
}

// Left(3).Right(1), strcpy into char[4], sscanf("%d") into a short.
// DEVIATION: a failed sscanf leaves an uninitialised short in the original; here 0 (no type).
short SpecialBlockType(const std::string& name)
{
    std::string l3 = name.substr(0, 3);
    std::string r1 = l3.empty() ? std::string() : l3.substr(l3.size() - 1);
    int v = 0;
    if (std::sscanf(r1.c_str(), "%d", &v) != 1) v = 0;
    return static_cast<short>(v);
}

const char* RegName(CEcsBus* ecs, WORD h)
{
    const char* n = ecs->GetRegName(h);
    return n ? n : "";
}

const StdMpuBlock& Block(const DlgGlobals& g, int blk) { return g.std->GetData()->blocks[blk]; }

} // namespace

// ============================================================================================
// CMpuDlg
// ============================================================================================
static const DlgMsgMapEntry kMpuEntries[] = {
    {kWM_COMMAND, kBN_CLICKED, CMpuDlg::IDC_GO, CMpuDlg::IDC_GO, kAfxSig_vv, 0x4270e1, "OnGo"},
    {kWM_COMMAND, kBN_CLICKED, CMpuDlg::IDC_DISPLAY, CMpuDlg::IDC_DISPLAY, kAfxSig_vv, 0x4270f4, "OnDisplayData"},
    {kWM_CTLCOLOR, 0, 0, 0, kAfxSig_hDWw, 0x42713e, "OnCtlColor"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const DlgMsgMap kMpuMap = {"CDialog", kMpuEntries};   // 0x451940

// Original: 0x425f70 CMpuDlg::CMpuDlg
CMpuDlg::CMpuDlg(DlgGlobals& g, IMpuView& view) : m_g(g), m_view(view)
{
    // CDialog(138), 2 CButton, CProgressCtrl, CListBox; six brushes (kBrush*) in globals.
}

// Original: 0x42618c CMpuDlg::~CMpuDlg
// Original: 0x428220 (scalar deleting destructor)
CMpuDlg::~CMpuDlg() = default;

// Original: 0x42632d CMpuDlg::DoDataExchange
std::vector<int> CMpuDlg::DdxControls() { return {IDC_GO, IDC_DISPLAY, IDC_PROGRESS, IDC_LIST}; }

// Original: 0x4263ac CMpuDlg::GetMessageMap
const DlgMsgMap* CMpuDlg::GetMessageMap() { return &kMpuMap; }

// Original: 0x4263a2 CMpuDlg::_GetBaseMessageMap
const char* CMpuDlg::_GetBaseMessageMap() { return "CDialog"; }

void CMpuDlg::Log(const std::string& s) { m_view.LogAdd(IDC_LIST, s); }

std::vector<WORD> CMpuDlg::Handles(const StdMpuBlock& b) const
{
    // DEVIATION: the original fills a 30-entry stack array for n registers (n <= 255 in the file format);
    // here the vector has n entries.
    std::vector<WORD> h;
    for (int k = 0; k < m_g.regCount; ++k) h.push_back(Handle(b, k));
    return h;
}

// DEVIATION (guards): MPU_DATA page >= 20 / MPU_MODE >= 10 / indexes past the tables give 0 instead of
// reading the next fields of the model block.
short CMpuDlg::MpuData(int page, int k) const
{
    if (page < 0 || page >= 20 || k < 0 || k >= 256) return 0;
    return m_g.mdl->GetData()->mpuData[page][k];
}

short CMpuDlg::MpuMode(int mode, int row, int k) const
{
    if (mode < 0 || mode >= 10 || row < 0 || k < 0) return 0;
    int idx = row * 30 + k;   // row stride 0x3c; k >= 30 runs into the next row, as in the original
    if (idx >= 30 * 30) return 0;
    return m_g.mdl->GetData()->mpuMode[mode].grid[idx / 30][idx % 30];
}

void CMpuDlg::SelectRow(int row)
{
    for (int gi = 0; gi < m_g.groupCount; ++gi) {
        EcsGroup grp = m_g.ecs->GetGroup(gi);
        if (grp.ArgBSource() == 0) continue;
        grp.raw[0x16] = static_cast<BYTE>(row);
        m_g.ecs->SetGroup(gi, grp);
    }
}

// Original: 0x4263bc CMpuDlg::OnInitDialog
int CMpuDlg::OnInitDialog()
{
    m_g.logShown = 0;
    m_g.monitor->MonitorEnterService();
    if (m_g.bEcsLinkFailed != 0) {
        OnOK();   // vtable +0xcc
        return 1;
    }
    m_view.SetProgressRange(IDC_PROGRESS, 0, 100);
    m_view.ShowControl(IDC_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_DISPLAY, kSW_HIDE);
    m_g.blockCount = m_g.std->GetCount();
    m_g.groupCount = m_g.ecs->GetGroupCount();
    m_view.LogReset(IDC_LIST);
    Log(" === Mpu Data List ===");
    return 1;
}

// Original: 0x4270e1 CMpuDlg::OnGo
void CMpuDlg::OnGo() { MpuWriteDefaults(); }

// Original: 0x4270f4 CMpuDlg::OnDisplayData
void CMpuDlg::OnDisplayData()
{
    bool wasHidden = m_g.logShown == 0;
    m_view.ShowControl(IDC_LIST, wasHidden ? kSW_SHOW : kSW_HIDE);
    m_g.logShown = wasHidden ? 1 : 0;
}

// Original: 0x4271cb CMpuDlg::OnOK
void CMpuDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0) m_g.monitor->MonitorExitService();
    m_view.EndDialog(kIDOK);
}

// Original: 0x42713e CMpuDlg::OnCtlColor
CtlColorResult CMpuDlg::OnCtlColor(int nCtlColor) const
{
    return DlgCtlColor3(nCtlColor, kBrushDlg, kBrushList, kBrushStatic);
}

// Original: 0x4264ea MpuWriteDefaults
// Writes the model's MPU defaults (MPU_DATA pages for single-page std blocks, MPU_MODE tables for row
// blocks, SP blocks through MpuWriteBlock) to the monitor. Order: ClearCache, std sequence A, ERASE_UMT := 0,
// per std block [pre register read, values (deferred writes, flags 0), post register := 0 + 2 s],
// handle 1 ("FRUSH") := last value (flushes the deferred write), std sequence B.
// Returns 1, or 0 after "Check RS232C line".
int CMpuDlg::MpuWriteDefaults()
{
    int pos = 0;
    int page = 0;   // local_34: next MPU_DATA page
    int mode = 0;   // local_28: next MPU_MODE block
    int last = 0;   // local_7c: last value read/written. DEVIATION: uninitialised in the original.
    m_view.SetProgressPos(IDC_PROGRESS, pos);
    m_view.ShowControl(IDC_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_PROGRESS, kSW_SHOW);
    m_g.ecs->ClearCache();
    m_g.monitor->RunStdSequenceA();
    m_g.ecs->WriteReg(static_cast<WORD>(m_g.chs->GetData()->items[CHS_ITEM_ERASE_UMT / 2]), 0, 1);
    // DEVIATION: the block loop stops at 30 (size of the std table).
    for (int blk = 0; blk < m_g.blockCount && blk < 30; ++blk) {
        pos += 4;
        m_view.SetProgressPos(IDC_PROGRESS, pos);
        const StdMpuBlock& b = Block(m_g, blk);
        m_g.regCount = b.n;
        std::string name = BlockName(b);
        Log(StrFormat("LABEL = %-15s", name.c_str()));
        if (IsSpecialBlock(name)) {
            MpuWriteBlock(static_cast<short>(blk), page, mode);
            short t = SpecialBlockType(name);
            if (t == 2) ++page;
            else if (t > 2 && t < 5) ++mode;
            continue;
        }
        m_g.rowCount = b.rows;
        m_g.ecs->ReadReg(static_cast<WORD>(b.preReg), last, 1);
        int limit = last;   // the pre register limits the number of rows written
        if (limit == 0) limit = 0xff;
        if (m_g.rowCount < 1) {
            for (int k = 0; k < m_g.regCount; ++k) {
                WORD h = Handle(b, k);
                if (b.flag[k] == -1) {
                    last = 0;
                    Log(StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h)));
                } else if (b.flag[k] == -99) {
                    last = 1;   // logged as 1, not written
                    Log(StrFormat("%3d:%-15s:%-5d", k + 1, RegName(m_g.ecs, h), last));
                } else {
                    last = MpuData(page, k);
                    int r = m_g.ecs->WriteReg(h, last, 0);
                    if (r == kCommError) {
                        m_view.MessageBox("Check RS232C line", kMB_OK);
                        return 0;
                    }
                    if (r == 1) {
                        short v = static_cast<short>(last);
                        Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h), (int)v, (int)v));
                    } else {
                        Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, h)));
                    }
                }
            }
            ++page;
        } else {
            for (int row = 0; row < m_g.rowCount && row < limit; ++row) {
                ++pos;
                m_view.SetProgressPos(IDC_PROGRESS, pos);
                Log(StrFormat("Mode = %-5d", row));   // then "=" + text into the same CString, not used
                SelectRow(row);
                for (int k = 0; k < m_g.regCount; ++k) {
                    WORD h = Handle(b, k);
                    if (b.flag[k] == -1) {
                        last = 0;
                        Log(StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h)));
                        continue;
                    }
                    last = MpuMode(mode, row, k);
                    int r = m_g.ecs->WriteReg(h, last, 0);
                    if (r == kCommError) {
                        m_view.MessageBox("Check RS232C line", kMB_OK);
                        return 0;
                    }
                    if (r == 1) {
                        short v = static_cast<short>(last);
                        Log(StrFormat("%-15s:%-5d :%4xH", RegName(m_g.ecs, h), (int)v, (int)v));
                    } else {
                        Log(StrFormat("%-15s:Write =err= ", RegName(m_g.ecs, h)));
                    }
                }
            }
            ++mode;
        }
        if (b.postReg != 0) {
            m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
    }
    m_g.ecs->WriteReg(1, last, 1);
    m_view.SetProgressPos(IDC_PROGRESS, 90);
    m_g.monitor->RunStdSequenceB();
    m_view.SetProgressPos(IDC_PROGRESS, 95);
    m_g.Sleep(100);
    m_view.SetProgressPos(IDC_PROGRESS, 100);
    m_g.Sleep(100);
    m_view.ShowControl(IDC_PROGRESS, kSW_HIDE);
    m_view.ShowControl(IDC_GO, kSW_HIDE);
    m_view.ShowControl(IDC_DISPLAY, m_g.bDebug == 0 ? kSW_HIDE : kSW_SHOW);
    return 1;
}

// Original: 0x427230 MpuWriteBlock
// SP block: type from the block name ("SP<t>..."), 2 -> Type2 (MPU_DATA page), 3/4 -> Type3/4 (MPU_MODE).
void CMpuDlg::MpuWriteBlock(short blk, int page, int mode)
{
    short t = SpecialBlockType(BlockName(Block(m_g, blk)));
    if (t == 2) MpuWriteBlockType2(blk, page);
    else if (t == 3) MpuWriteBlockType3(blk, mode);
    else if (t == 4) MpuWriteBlockType4(blk, mode);
}

// Original: 0x4273c7 MpuWriteBlockType2
// Register 0 is a selector: save it, write the block's flag[0] to it, power-cycle (on, 2 s, off, 2 s),
// write registers 1..n-1 from the MPU_DATA page, flush, post register, restore the selector.
void CMpuDlg::MpuWriteBlockType2(short blk, int page)
{
    const StdMpuBlock& b = Block(m_g, blk);
    std::vector<WORD> h = Handles(b);
    if (h.empty()) return;   // DEVIATION: n == 0 would use an uninitialised handle
    short sel = static_cast<short>(b.flag[0]);
    int saved = 0;
    m_g.ecs->ReadReg(h[0], saved, 1);
    m_g.ecs->WriteReg(h[0], sel, 1);
    m_g.monitor->MonitorPowerOn();
    m_g.Sleep(2000);
    m_g.monitor->MonitorPowerOff();
    m_g.Sleep(2000);
    m_g.ecs->ClearCache();
    int v = 0;   // DEVIATION: uninitialised in the original when n <= 1
    for (int k = 1; k < static_cast<int>(h.size()); ++k) {
        v = MpuData(page, k);
        // UNSURE: the original then runs sscanf(<uninitialised 8-byte stack buffer>, "%d", &v), a leftover
        // of LoadBlockType2; assumed not to parse, so v keeps the model value.
        int r = m_g.ecs->WriteReg(h[k], v, 0);
        if (r == kCommError) {
            m_view.MessageBox("Check RS232C line", kMB_OK);
            return;   // ORIGINAL BUG (kept): the selector is not restored
        }
        if (r == 1)
            Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h[k]), v, (int)static_cast<short>(v)));
        else
            Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, h[k])));
    }
    m_g.ecs->WriteReg(1, v, 1);
    if (b.postReg != 0) {
        m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
        m_g.Sleep(2000);
        Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
    }
    m_g.ecs->WriteReg(h[0], saved, 1);
}

// Original: 0x427843 MpuWriteBlockType3
// Register 0 selects the row 1..rows, register 1 is cleared after the post register; registers 2..n-1 get
// MPU_MODE row (row-1).
void CMpuDlg::MpuWriteBlockType3(short blk, int mode)
{
    const StdMpuBlock& b = Block(m_g, blk);
    std::vector<WORD> h = Handles(b);
    if (h.size() < 2) return;   // DEVIATION: fewer than 2 registers would use uninitialised handles
    m_g.rowCount = b.rows;
    int saved = 0;
    m_g.ecs->ReadReg(h[0], saved, 1);
    m_g.ecs->ClearCache();
    int v = 0;   // DEVIATION: uninitialised in the original if no register was written yet
    for (int row = 1; row <= m_g.rowCount; ++row) {
        m_g.ecs->WriteReg(h[0], row, 1);
        for (int k = 2; k < static_cast<int>(h.size()); ++k) {
            v = MpuMode(mode, row - 1, k);   // (sscanf leftover as in Type2, UNSURE)
            int r = m_g.ecs->WriteReg(h[k], v, 0);
            if (r == kCommError) {
                m_view.MessageBox("Check RS232C line", kMB_OK);
                return;
            }
            if (r == 1)
                Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h[k]), v, (int)static_cast<short>(v)));
            else
                Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, h[k])));
        }
        m_g.ecs->WriteReg(1, v, 1);
        if (b.postReg != 0) {
            m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
            m_g.Sleep(1000);
            m_g.ecs->WriteReg(h[1], 0, 1);
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, h[1])));
        }
    }
    m_g.ecs->WriteReg(h[0], saved, 1);
}

// Original: 0x427d6f MpuWriteBlockType4
// Register 0 selects the row 0..rows-1; registers 1..n-1 get MPU_MODE row `row`.
void CMpuDlg::MpuWriteBlockType4(short blk, int mode)
{
    const StdMpuBlock& b = Block(m_g, blk);
    std::vector<WORD> h = Handles(b);
    if (h.empty()) return;
    m_g.rowCount = b.rows;
    int saved = 0;
    m_g.ecs->ReadReg(h[0], saved, 1);
    m_g.ecs->ClearCache();
    int v = 0;
    for (int row = 0; row < m_g.rowCount; ++row) {
        m_g.ecs->WriteReg(h[0], row, 1);
        for (int k = 1; k < static_cast<int>(h.size()); ++k) {
            v = MpuMode(mode, row, k);
            int r = m_g.ecs->WriteReg(h[k], v, 0);
            if (r == kCommError) {
                m_view.MessageBox("Check RS232C line", kMB_OK);
                return;
            }
            if (r == 1)
                Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h[k]), v, (int)static_cast<short>(v)));
            else
                Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, h[k])));
        }
        m_g.ecs->WriteReg(1, v, 1);
        if (b.postReg != 0) {
            m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
    }
    m_g.ecs->WriteReg(h[0], saved, 1);
}

// ============================================================================================
// CViewerDlg
// ============================================================================================
static const DlgMsgMapEntry kViewerEntries[] = {
    {kWM_COMMAND, kLBN_DBLCLK, CViewerDlg::IDC_BLOCKS, CViewerDlg::IDC_BLOCKS, kAfxSig_vv, 0x442784, "OnDblclkList"},
    {kWM_CTLCOLOR, 0, 0, 0, kAfxSig_hDWw, 0x443c6f, "OnCtlColor"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const DlgMsgMap kViewerMap = {"CDialog", kViewerEntries};   // 0x452130

// Original: 0x442060 CViewerDlg::CViewerDlg
CViewerDlg::CViewerDlg(DlgGlobals& g, ViewerGlobals& vg, IViewerView& view, IDlgFile& file)
    : m_g(g), m_vg(vg), m_view(view), m_file(file)
{
    // CDialog(140), 2 CListBox, CStatic, CFile (+0x120); six brushes (kBrush*) in globals.
}

// Original: 0x44227c CViewerDlg::~CViewerDlg
// Original: 0x443d00 (scalar deleting destructor)
CViewerDlg::~CViewerDlg()
{
    if (m_file.IsOpen()) m_file.Close();   // ~CFile closes a file an early return left open
}

// Original: 0x44241d CViewerDlg::DoDataExchange
std::vector<int> CViewerDlg::DdxControls() { return {IDC_BLOCKS, IDC_DATA, IDC_FILENAME}; }

// Original: 0x442484 CViewerDlg::GetMessageMap
const DlgMsgMap* CViewerDlg::GetMessageMap() { return &kViewerMap; }

// Original: 0x44247a CViewerDlg::_GetBaseMessageMap
const char* CViewerDlg::_GetBaseMessageMap() { return "CDialog"; }

void CViewerDlg::Log(const std::string& s) { m_view.LogAdd(IDC_DATA, s); }

// CFile::Read of n bytes into buf; DEVIATION: buf is NUL-terminated after the bytes read (the original
// compares and atoi's buffers with no terminator after the 5 value bytes).
bool CViewerDlg::Read(char* buf, unsigned n)
{
    unsigned got = m_file.Read(buf, n);
    buf[got] = 0;
    return got == n;
}

// Original: 0x442494 CViewerDlg::OnInitDialog
int CViewerDlg::OnInitDialog()
{
    m_vg.modelAsked = 0;
    // UNSURE: GetProfileString default pushed as NULL (treated as "").
    std::string savePath = m_g.settings ? m_g.settings->GetString("WINDAS", "SAVE_PATH", "") : std::string();
    m_g.blockCount = m_g.std->GetCount();
    m_g.groupCount = m_g.ecs->GetGroupCount();
    m_view.LogReset(IDC_BLOCKS);
    m_view.LogAdd(IDC_BLOCKS, " === Viewer List === ");
    FileDialogRequest req;
    req.open = true;
    req.defExt = "*.dat";
    req.flags = 0x1004;   // OFN_HIDEREADONLY | OFN_FILEMUSTEXIST
    req.filter = "FILE(*.dat)|*.dat|ALL FILES|*.*||";
    req.initialDir = savePath;
    FileDialogResult res = m_view.RunFileDialog(req);
    if (res.result == kIDOK) {
        m_g.dataFileName = res.fileName;
        m_g.dataFilePath = res.pathName;
        for (int i = 0; i < m_g.blockCount && i < 30; ++i)
            m_view.LogAdd(IDC_BLOCKS, StrFormat("%2d:%-20s", i + 1, BlockName(Block(m_g, i)).c_str()));
    } else {
        OnCancel();   // vtable +0xd0
    }
    m_view.SetControlText(IDC_FILENAME, m_g.dataFileName);
    return 1;
}

// Original: 0x442784 CViewerDlg::OnDblclkList
void CViewerDlg::OnDblclkList()
{
    m_view.LogReset(IDC_DATA);
    Log(" === Data List === ");
    m_vg.selLine = m_view.ListGetCurSel(IDC_BLOCKS);
    ViewFile();
}

// Original: 0x443c5c CViewerDlg::OnCancel
void CViewerDlg::OnCancel() { m_view.EndDialog(kIDCANCEL); }

// Original: 0x443c6f CViewerDlg::OnCtlColor
CtlColorResult CViewerDlg::OnCtlColor(int nCtlColor) const
{
    return DlgCtlColor3(nCtlColor, kBrushDlg, kBrushList, kBrushStatic);
}

// Original: 0x4430bc CViewerDlg::ViewFile
// Reads the whole .dat file in std block order (as CLoadDataDlg does) and lists the values of the selected
// block (list line selLine = block selLine-1; line 0 is the title). SP blocks are listed always (ViewBlock).
// Returns 1, or 0 when the header check stops it.
int CViewerDlg::ViewFile()
{
    if (m_file.Open(m_g.dataFilePath, IDlgFile::modeRead) == 0) return 1;
    char model[17], mdl[17], stdf[17];
    Read(model, 16);
    Read(mdl, 16);
    Read(stdf, 16);
    std::string now = StrFormat("%-15s", m_g.modelName.c_str());
    if (now.size() > 15) now = now.substr(0, 15);
    if (std::strcmp(model, now.c_str()) != 0 && m_vg.modelAsked == 0) {
        std::string msg = StrFormat("Now  model = %-15s\nSave model = %-15s\n\nViewer OK?", now.c_str(), model);
        if (m_view.MessageBox(msg, kMB_YESNO) == kIDNO) return 0;   // ORIGINAL BUG: the file stays open
        m_vg.modelAsked = 1;
    }
    std::string nowStd = StrFormat("%-15s", m_g.chs->StdFile().c_str());
    if (std::strcmp(stdf, nowStd.c_str()) != 0) {
        m_view.MessageBox(StrFormat("Now using std = %-15s\nSave data std  = %-15s\n\nSave format is different !",
                                    nowStd.c_str(), stdf), kMB_OK);
        return 0;   // ORIGINAL BUG: the file stays open
    }
    const int sel = m_vg.selLine - 1;
    char label[17], val[8], sep[8];
    for (int blk = 0; blk < m_g.blockCount && blk < 30; ++blk) {
        const StdMpuBlock& b = Block(m_g, blk);
        m_g.regCount = b.n;
        std::string name = BlockName(b);
        if (IsSpecialBlock(name)) {
            ViewBlock(static_cast<short>(blk));
            continue;
        }
        if (blk == sel) Log(StrFormat("LABEL = %-15s", name.c_str()));
        Read(label, 16);
        m_g.rowCount = b.rows;
        if (m_g.rowCount == 0) {
            for (int k = 0; k < m_g.regCount; ++k) {
                WORD h = Handle(b, k);
                Read(val, 5);
                Read(sep, 2);
                if (blk != sel) continue;
                if (b.flag[k] == -1) {
                    Log(StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h)));
                } else if (b.flag[k] == -99) {
                    Log(StrFormat("%3d:%-15s:%-5d", k + 1, RegName(m_g.ecs, h), 1));
                } else {
                    int v = std::atoi(val);
                    if (std::strcmp(val, "=err=") == 0)
                        Log(StrFormat("%3d:%-15s:=err= Pass", k + 1, RegName(m_g.ecs, h)));
                    else if (m_g.bDebug != 0)
                        Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h), v, (int)static_cast<short>(v)));
                    else
                        Log(StrFormat("%3d:%-15s:%-5d ", k + 1, RegName(m_g.ecs, h), v));
                }
            }
        } else {
            for (int row = 0; row < m_g.rowCount; ++row) {
                if (blk == sel) Log(StrFormat("Mode = %-5d", row));   // then "=" + text, not used
                Read(label, 16);
                for (int k = 0; k < m_g.regCount; ++k) {
                    WORD h = Handle(b, k);
                    Read(val, 5);
                    Read(sep, 2);
                    if (blk != sel) continue;
                    if (std::strcmp(val, "=err=") == 0) {
                        Log(StrFormat("%-15s:=err= Pass", RegName(m_g.ecs, h)));
                    } else if (b.flag[k] == -1) {
                        Log(StrFormat("%-15s:SKIP", RegName(m_g.ecs, h)));
                    } else {
                        int v = std::atoi(val);
                        if (m_g.bDebug != 0)
                            Log(StrFormat("%-15s:%-5d :%4xH", RegName(m_g.ecs, h), v, (int)static_cast<short>(v)));
                        else
                            Log(StrFormat("%-15s:%-5d", RegName(m_g.ecs, h), v));
                    }
                }
            }
        }
    }
    m_file.Close();
    return 1;
}

// Original: 0x442f04 CViewerDlg::ViewBlock
// ORIGINAL BUG (kept): only SP types 1 and 3 are read; an SP2/SP4 block reads nothing from the file, so
// every later block is shown from the wrong offset.
void CViewerDlg::ViewBlock(short blk)
{
    std::string name = BlockName(Block(m_g, blk));
    short t = SpecialBlockType(name);
    Log(StrFormat("LABEL = %-15s", name.c_str()));
    if (t == 1) ViewBlockType1(blk);
    else if (t == 3) ViewBlockType3(blk);
}

// Original: 0x442b92 CViewerDlg::ViewBlockType1
// Two selector registers (0 and 1) looped 0..flag[0] and 0..flag[1]; registers 2..n-1 per combination.
void CViewerDlg::ViewBlockType1(short blk)
{
    const StdMpuBlock& b = Block(m_g, blk);
    char label[17], val[8], sep[8];
    Read(label, 16);
    if (std::strncmp(label, "=", 1) != 0) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<WORD> h;
    for (int k = 0; k < m_g.regCount; ++k) h.push_back(Handle(b, k));
    if (h.size() < 2) return;   // DEVIATION: handles 0/1 would be uninitialised stack words
    short outer = static_cast<short>(b.flag[0]);
    short inner = static_cast<short>(b.flag[1]);
    int count = 0;
    int v = 0;   // DEVIATION: the sscanf target starts uninitialised; a failed sscanf keeps the last value
    for (int i = 0; i <= outer; ++i) {
        Log(StrFormat("%-15s:%-5d", RegName(m_g.ecs, h[0]), i));
        for (int j = 0; j <= inner; ++j) {
            Log(StrFormat("%-15s:%-5d", RegName(m_g.ecs, h[1]), j));
            for (int k = 2; k < static_cast<int>(h.size()); ++k) {
                m_g.ecs->ClearCache();
                Read(val, 5);
                Read(sep, 2);
                ++count;
                std::sscanf(val, "%d", &v);
                Log(StrFormat("%3d:%-15s:%-5d", count, RegName(m_g.ecs, h[k]), v));
            }
        }
    }
}

// Original: 0x44281e CViewerDlg::ViewBlockType3
// Register 0 selects the row 1..rows; registers 2..n-1 per row.
void CViewerDlg::ViewBlockType3(short blk)
{
    const StdMpuBlock& b = Block(m_g, blk);
    char label[17], val[8], sep[8];
    Read(label, 16);
    if (std::strncmp(label, "=", 1) != 0) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<WORD> h;
    for (int k = 0; k < m_g.regCount; ++k) h.push_back(Handle(b, k));
    if (h.empty()) return;
    m_g.rowCount = b.rows;
    int count = 0;
    int v = 0;
    for (int row = 1; row <= m_g.rowCount; ++row) {
        Log(StrFormat("%-15s:%-5d", RegName(m_g.ecs, h[0]), row));
        for (int k = 2; k < static_cast<int>(h.size()); ++k) {
            m_g.ecs->ClearCache();
            Read(val, 5);
            Read(sep, 2);
            ++count;
            std::sscanf(val, "%d", &v);
            Log(StrFormat("%3d:%-15s:%-5d", count, RegName(m_g.ecs, h[k]), v));
        }
    }
}

} // namespace windas
