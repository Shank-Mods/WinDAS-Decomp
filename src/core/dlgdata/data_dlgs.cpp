// CSaveDataDlg / CLoadDataDlg logic. Ground truth: decomp/raw 0x43abd3..0x43d71f, 0x419970..0x41c9ed and
// the disassembly (Ghidra drops the CFile::Write/Read and CString::Format arguments; every size,
// format string and order below was read from the disassembly).
#include "dlgdata/data_dlgs.h"
#include "data/chs_data.h"
#include "data/data_io.h"
#include "data/std_data.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace windas {

namespace {

const char kSep[] = "  ";          // 0x45e12c / 0x45a328 (written/read after every value)
const char kErr[] = "=err=";       // 0x45e130 / 0x45a32c

// "%-15s" of s, cut to 15 characters (CString::Format + Left(15)), in a 16-byte NUL-terminated field.
void Field15(char (&out)[16], const std::string& s)
{
    std::string f = StrFormat("%-15s", s.c_str());
    if (f.size() > 15) f = f.substr(0, 15);
    std::memset(out, 0, sizeof(out));
    std::memcpy(out, f.data(), f.size());
}

// The std block name as the original passes it to Format: a C string in a char[20] field.
// DEVIATION: bounded to the 20-byte field (the original reads on into the next fields if there is no NUL).
std::string BlockName(const StdMpuBlock& b) { return FieldString(b.name, sizeof(b.name)); }

WORD Handle(const StdMpuBlock& b, int k)
{
    return static_cast<WORD>((static_cast<unsigned>(b.block) << 8) | b.idx[k]);
}

// "SP" / "sp" prefix test of 0x43c6db / 0x41b858 (CString::Left(2) == "SP" || == "sp").
bool IsSpecialBlock(const std::string& name)
{
    std::string l2 = name.substr(0, 2);
    return l2 == "SP" || l2 == "sp";
}

// SaveBlock / LoadBlock: Left(3).Right(1), strcpy into char[4], sscanf("%d") into a short.
// DEVIATION: if sscanf fails the original switches on an uninitialised short; we use 0 (no type).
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

// Set the group "arg B" of every group whose +0x10 field is nonzero to the row number
// (SaveFromMonitor 0x43d186.., LoadToMonitor 0x41c3d0..).
void SelectRow(DlgGlobals& g, int row)
{
    for (int gi = 0; gi < g.groupCount; ++gi) {
        EcsGroup grp = g.ecs->GetGroup(gi);
        if (grp.ArgBSource() == 0) continue;
        grp.raw[0x16] = static_cast<BYTE>(row);
        g.ecs->SetGroup(gi, grp);
    }
}

CtlColorResult DataDlgCtlColor(int nCtlColor, DWORD dlgBrush, DWORD listBrush, DWORD staticBrush)
{
    CtlColorResult r;
    if (nCtlColor == kCTLCOLOR_DLG) {
        r.custom = true; r.transparent = true; r.brushColor = dlgBrush;
    } else if (nCtlColor == kCTLCOLOR_LISTBOX) {
        r.custom = true; r.transparent = true; r.setTextColor = true; r.textColor = 0; r.brushColor = listBrush;
    } else if (nCtlColor == kCTLCOLOR_STATIC) {
        r.custom = true; r.transparent = true; r.brushColor = staticBrush;
    }
    return r;
}

// Wave 3 safety (review S3): the text shown when the strict switch is on and the selector register of a
// special block could not be read at the start, so its old value is unknown and it is not written back.
std::string SelectorNotRestoredText(CEcsBus* ecs, WORD h, int rc)
{
    return StrFormat("Selector %s (%04xH) could not be read (error %xH),\n"
                     "so it was NOT restored after the block. Check its value.",
                     RegName(ecs, h), (unsigned)h, (unsigned)rc);
}

} // namespace

// =============================================================================================
// CSaveDataDlg
// =============================================================================================

// Original: 0x43abd3 CSaveDataDlg::CSaveDataDlg
CSaveDataDlg::CSaveDataDlg(DlgGlobals& g, ISaveDataView& view, IDlgFile& file)
    : m_g(g), m_view(view), m_file(file)
{
    // CDialog(136), the five control members, CFile, and six brushes (kBrush*), stored in globals.
}

// Original: 0x43ae13 CSaveDataDlg::~CSaveDataDlg
// Original: 0x43d790 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CSaveDataDlg; if (flags & 1) CObject::operator delete)
CSaveDataDlg::~CSaveDataDlg()
{
    // ~CFile closes the file if a run stopped early and left it open.
    if (m_file.IsOpen()) m_file.Close();
}

// Original: 0x43afd8 CSaveDataDlg::DoDataExchange
std::vector<int> CSaveDataDlg::DdxControls()
{
    return {IDC_GO, IDC_DISPLAY, IDC_PROGRESS, IDC_FILENAME, IDC_LIST};
}

// Original: 0x43b07e CSaveDataDlg::OnInitDialog
int CSaveDataDlg::OnInitDialog()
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
    std::string savePath = m_g.settings->GetString("WINDAS", "SAVE_PATH", "");
    m_g.blockCount = m_g.std->GetCount();
    m_g.groupCount = m_g.ecs->GetGroupCount();
    m_view.LogReset(IDC_LIST);
    Log(StrFormat(" === Save Data List ==="));

    FileDialogRequest req;
    req.open = false;
    req.defExt = "*.dat";
    req.flags = 6;   // OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT
    req.filter = "FILE(*.dat)|*.dat|ALL FILES|*.*||";
    req.initialDir = savePath;
    req.title = "Save the data from monitor to File";
    FileDialogResult res = m_view.RunFileDialog(req);
    if (res.result == kIDOK) {
        m_g.dataFileName = res.fileName;
        m_g.dataFilePath = res.pathName;
        // Left(len(path) - len(name)): the folder, with its trailing separator.
        std::size_t keep = m_g.dataFilePath.size() >= m_g.dataFileName.size()
                               ? m_g.dataFilePath.size() - m_g.dataFileName.size() : 0;
        savePath = m_g.dataFilePath.substr(0, keep);
        m_g.settings->WriteString("WINDAS", "SAVE_PATH", savePath);
    } else {
        OnCancel();   // vtable +0xd0; the original then still sets the file label below
    }
    m_view.SetControlText(IDC_FILENAME, "Save File :" + m_g.dataFileName);
    return 1;
}

// Original: 0x43d635 CSaveDataDlg::OnGo
void CSaveDataDlg::OnGo()
{
    SaveFromMonitor();
}

// Original: 0x43d648 CSaveDataDlg::OnDisplayData
void CSaveDataDlg::OnDisplayData()
{
    bool show = (m_g.logShown == 0);
    m_view.ShowControl(IDC_LIST, show ? kSW_SHOW : kSW_HIDE);
    m_g.logShown = show ? 1 : 0;
}

// Original: 0x43d71f CSaveDataDlg::OnOK
void CSaveDataDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0) m_g.monitor->MonitorExitService();
    m_view.EndDialog(kIDOK);
}

void CSaveDataDlg::OnCancel()
{
    m_view.EndDialog(kIDCANCEL);
}

// Original: 0x43d692 CSaveDataDlg::OnCtlColor
CtlColorResult CSaveDataDlg::OnCtlColor(int nCtlColor) const
{
    return DataDlgCtlColor(nCtlColor, kBrushDlg, kBrushList, kBrushStatic);
}

void CSaveDataDlg::Log(const std::string& s) { m_view.LogAdd(IDC_LIST, s); }

void CSaveDataDlg::WriteValue(short value)
{
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%5d", (int)value);
    // ORIGINAL BUG (reproduced): only 5 bytes are written, so a value that prints as 6 characters
    // (a 16-bit register value 0x8000..0xD8F0, i.e. -32768..-10000 as a short) loses its last digit.
    m_file.Write(buf, 5);
    m_file.Write(kSep, 2);
}

void CSaveDataDlg::WriteErr()
{
    m_file.Write(kErr, 5);
    m_file.Write(kSep, 2);
}

bool CSaveDataDlg::Strict() const { return m_g.ecs != nullptr && m_g.ecs->GetStrictWrites(); }

void CSaveDataDlg::ReportSelectorNotRestored(WORD h, int rc)
{
    std::string t = SelectorNotRestoredText(m_g.ecs, h, rc);
    Log(StrFormat("%s:Read =err= : NOT restored", RegName(m_g.ecs, h)));
    m_view.MessageBox(t, kMB_OK);
}

// Original: 0x43c6db CSaveDataDlg::SaveFromMonitor
int CSaveDataDlg::SaveFromMonitor()
{
    int progress = 0;
    m_commAbort = false;
    m_view.SetProgressPos(IDC_PROGRESS, progress);
    if (m_file.Open(m_g.dataFilePath, IDlgFile::modeCreate | IDlgFile::modeWrite | IDlgFile::shareDenyWrite) == 0)
        return 1;   // the original returns 1 without a message when the file can't be created

    m_g.monitor->RunStdSequenceA();

    char model[16], mdl[16], stdName[16];
    Field15(model, m_g.modelName);
    Field15(mdl, m_g.mdlFile);
    Field15(stdName, m_g.chs->StdFile());
    m_file.Write(model, 16);
    m_file.Write(mdl, 16);
    m_file.Write(stdName, 16);
    m_view.ShowControl(IDC_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_PROGRESS, kSW_SHOW);

    const StdBlock* sd = m_g.std->GetData();
    // The last value read: the final FRUSH write passes it. DEVIATION: uninitialised in the original
    // when no register was read (an empty std); the value is never sent (FRUSH has command 0).
    int value = 0;

    for (int blk = 0; blk < m_g.blockCount; ++blk) {
        if (blk >= 30) break;   // DEVIATION: the std block table holds 30 entries
        const StdMpuBlock& b = sd->blocks[blk];
        progress += 4;
        if (progress > 0x50) progress = 0x50;
        m_view.SetProgressPos(IDC_PROGRESS, progress);
        m_g.regCount = b.n;
        std::string name = BlockName(b);
        Log(StrFormat("LABEL = %-15s", name.c_str()));

        if (IsSpecialBlock(name)) {
            SaveBlock(static_cast<short>(blk));
            // ORIGINAL BUG (kept when the strict switch is off): after a comm error inside a special block
            // the original goes on with the next block (and its selector writes), and the special block
            // left the file short. DEVIATION (SAFETY SWITCH): when strict, stop here, as the normal blocks do.
            if (m_commAbort) return 0;   // only ever set when strict; the file stays open, as on that path
            continue;
        }

        BoundedStrcpy(m_labelBuf, sizeof(m_labelBuf), StrFormat("=%-14s", name.c_str()));
        m_file.Write(m_labelBuf, 16);
        m_g.rowCount = b.rows;
        m_g.ecs->ClearCache();

        if (m_g.rowCount < 1) {
            for (int k = 0; k < m_g.regCount; ++k) {
                WORD h = Handle(b, k);
                signed char flag = b.flag[k];
                if (flag == -1) {
                    value = 0;
                    std::string line = StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h));
                    WriteValue(static_cast<short>(value));
                    Log(line);
                } else if (flag == -99) {
                    value = 1;
                    std::string line = StrFormat("%3d:%-15s:%-5d ", k + 1, RegName(m_g.ecs, h), value);
                    WriteValue(static_cast<short>(value));
                    Log(line);
                } else {
                    int rc = m_g.ecs->ReadReg(h, value, 0);
                    if (rc == ECS_ERR_COMM) {
                        m_view.MessageBox("Check RS232C line", kMB_OK);
                        return 0;   // the file stays open (closed by ~CFile)
                    }
                    if (rc == ECS_OK) {
                        std::string line = StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h), value,
                                                     (int)static_cast<short>(value));
                        WriteValue(static_cast<short>(value));
                        Log(line);
                    } else {
                        std::string line = StrFormat("%3d:%-15s:Read =err= ", k + 1, RegName(m_g.ecs, h));
                        WriteErr();
                        Log(line);
                    }
                }
            }
        } else {
            for (int row = 0; row < m_g.rowCount; ++row) {
                ++progress;
                if (progress > 0x50) progress = 0x50;
                m_view.SetProgressPos(IDC_PROGRESS, progress);
                std::string mode = StrFormat("Mode = %-5d", row);
                Log(mode);
                mode = "=" + mode;
                // strcpy into the label buffer: bytes after the NUL keep the label's bytes.
                BoundedStrcpy(m_labelBuf, sizeof(m_labelBuf), mode);
                m_file.Write(m_labelBuf, 16);
                SelectRow(m_g, row);
                for (int k = 0; k < m_g.regCount; ++k) {
                    WORD h = Handle(b, k);
                    if (b.flag[k] == -1) {
                        value = 0;
                        std::string line = StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h));
                        WriteValue(static_cast<short>(value));
                        Log(line);
                        continue;
                    }
                    int rc = m_g.ecs->ReadReg(h, value, 0);
                    if (rc == ECS_ERR_COMM) {
                        m_view.MessageBox("Check RS232C line", kMB_OK);
                        return 0;
                    }
                    if (rc == ECS_OK) {
                        Log(StrFormat("%-15s:%-5d :%4xH", RegName(m_g.ecs, h), value, (int)static_cast<short>(value)));
                        WriteValue(static_cast<short>(value));
                    } else if (Strict()) {
                        // DEVIATION (SAFETY SWITCH, review S2): write the "=err=" entry the single-page
                        // path writes, so the file stays aligned; Load passes over it ("=err= Pass").
                        Log(StrFormat("%-15s:Read =err= ", RegName(m_g.ecs, h)));
                        WriteErr();
                    } else {
                        // ORIGINAL BUG (reproduced, strict switch off): a failed read in a row block writes
                        // NOTHING to the file, so the rest of the file is shifted by 7 bytes and Load then
                        // reads every later value into the wrong register (or stops at the next header check).
                        Log(StrFormat("%-15s:Read =err= ", RegName(m_g.ecs, h)));
                    }
                }
            }
        }
    }

    m_g.ecs->WriteReg(1, value, 1);   // handle 0x0001 = "FRUSH": sends any write still pending
    m_view.SetProgressPos(IDC_PROGRESS, 0x5a);
    m_file.Close();
    m_g.monitor->RunStdSequenceB();
    m_view.SetProgressPos(IDC_PROGRESS, 0x5f);
    m_g.Sleep(100);
    m_view.SetProgressPos(IDC_PROGRESS, 100);
    m_g.Sleep(100);
    m_view.ShowControl(IDC_PROGRESS, kSW_HIDE);
    m_view.ShowControl(IDC_GO, kSW_HIDE);
    m_view.ShowControl(IDC_DISPLAY, m_g.bDebug ? kSW_SHOW : kSW_HIDE);
    return 1;
}

// Original: 0x43c544 CSaveDataDlg::SaveBlock
void CSaveDataDlg::SaveBlock(short block)
{
    std::string name = BlockName(m_g.std->GetData()->blocks[block]);
    switch (SpecialBlockType(name)) {
    case 1: SaveBlockType1(block); break;
    case 2: SaveBlockType2(block); break;
    case 3: SaveBlockType3(block); break;
    case 4: SaveBlockType4(block); break;
    default: break;
    }
}

namespace {
// Collect the handles of a special block. The originals copy them into fixed stack arrays: 10 entries
// in type 1 (ebp-0x3c), 30 in types 2..4 (ebp-0x8c). DEVIATION: we keep all n; the original
// overflows its stack array for n > 10 / 30.
std::vector<int> SpHandles(const StdMpuBlock& b, int n)
{
    std::vector<int> h(n > 0 ? n : 0);
    for (int k = 0; k < n; ++k) h[k] = Handle(b, k);
    return h;
}
} // namespace

// Original: 0x43c18d CSaveDataDlg::SaveBlockType1
// Two nested selector registers (handles 0 and 1, counted 0..flag[0] and 0..flag[1] inclusive), then
// read registers 2..n-1 for every combination.
void CSaveDataDlg::SaveBlockType1(short block)
{
    if (m_g.regCount <= 0) return;
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    BoundedStrcpy(label, sizeof(label), StrFormat("=%-14s", BlockName(b).c_str()));
    m_file.Write(label, 16);
    std::vector<int> h = SpHandles(b, m_g.regCount);
    short max0 = b.flag[0];
    short max1 = b.flag[1];
    for (short i = 0; i <= max0; ++i) {
        m_g.ecs->ClearCache();
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), i, 1);
        if (strict && src == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH): the original ignores it
            m_view.MessageBox("Check RS232C line", kMB_OK);
            m_commAbort = true;
            return;
        }
        m_g.Sleep(3000);
        for (short j = 0; j <= max1; ++j) {
            m_g.ecs->ClearCache();
            src = m_g.ecs->WriteReg(static_cast<WORD>(h.size() > 1 ? h[1] : 0), j, 1);
            if (strict && src == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH)
                m_view.MessageBox("Check RS232C line", kMB_OK);
                m_commAbort = true;
                return;
            }
            for (short k = 2; k < m_g.regCount; ++k) {
                m_g.ecs->ClearCache();
                int v = 0;
                int rc = m_g.ecs->ReadReg(static_cast<WORD>(h[k]), v, 0);
                if (rc == ECS_ERR_COMM) {
                    m_view.MessageBox("Check RS232C line", kMB_OK);
                    if (strict) m_commAbort = true;   // DEVIATION (SAFETY SWITCH): SaveFromMonitor stops
                    return;
                }
                if (rc == ECS_OK) {
                    WriteValue(static_cast<short>(v));
                } else {
                    std::string line = StrFormat("%3d:%-15s:Read =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])));
                    WriteErr();
                    Log(line);
                }
            }
        }
    }
}

// Original: 0x43bd2f CSaveDataDlg::SaveBlockType2
// Handle 0 is set to flag[0] (its old value is restored at the end), the monitor is power cycled,
// then registers 1..n-1 are read once.
void CSaveDataDlg::SaveBlockType2(short block)
{
    if (m_g.regCount <= 0) return;
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    BoundedStrcpy(label, sizeof(label), StrFormat("=%-14s", BlockName(b).c_str()));
    m_file.Write(label, 16);
    std::vector<int> h = SpHandles(b, m_g.regCount);
    short sel = b.flag[0];
    int saved = 0;   // DEVIATION: uninitialised in the original if the read fails
    m_g.ecs->ClearCache();
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);
    if (strict && selRc == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH): stop before any write
        m_view.MessageBox("Check RS232C line", kMB_OK);
        m_commAbort = true;
        return;
    }
    m_g.ecs->ClearCache();
    int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), sel, 1);
    if (strict && src == ECS_ERR_COMM) {     // DEVIATION (SAFETY SWITCH)
        m_view.MessageBox("Check RS232C line", kMB_OK);
        m_commAbort = true;
        return;
    }
    m_g.Sleep(3000);
    m_g.monitor->MonitorPowerOn();
    m_g.Sleep(2000);
    m_g.monitor->MonitorPowerOff();
    m_g.Sleep(2000);
    for (short k = 1; k < m_g.regCount; ++k) {
        m_g.ecs->ClearCache();
        int v = 0;
        int rc = m_g.ecs->ReadReg(static_cast<WORD>(h[k]), v, 1);
        if (rc == ECS_ERR_COMM) {
            m_view.MessageBox("Check RS232C line", kMB_OK);
            if (strict) m_commAbort = true;   // DEVIATION (SAFETY SWITCH): SaveFromMonitor stops
            return;   // handle 0 is NOT restored on this path (as in the original)
        }
        if (rc == ECS_OK) {
            WriteValue(static_cast<short>(v));
        } else {
            std::string line = StrFormat("%3d:%-15s:Read =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])));
            WriteErr();
            Log(line);
        }
    }
    if (strict && selRc != ECS_OK) {
        // DEVIATION (SAFETY SWITCH, review S3): `saved` is not the selector's value; don't write it.
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): the selector is "restored" even when the read above failed
    // (with whatever ReadRegRaw left in the shadow buffer; 0 here when nothing was stored).
    m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
}

// Original: 0x43b8b5 CSaveDataDlg::SaveBlockType3
// Handle 0 selects rows 1..rows (inclusive); registers 2..n-1 are read per row (handle 1 is not used).
void CSaveDataDlg::SaveBlockType3(short block)
{
    if (m_g.regCount <= 0) return;
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    BoundedStrcpy(label, sizeof(label), StrFormat("=%-14s", BlockName(b).c_str()));
    m_file.Write(label, 16);
    std::vector<int> h = SpHandles(b, m_g.regCount);
    // flag[0] is loaded into a local here but never used (as in the original).
    int saved = 0;
    m_g.ecs->ClearCache();
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);
    if (strict && selRc == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH): stop before any write
        m_view.MessageBox("Check RS232C line", kMB_OK);
        m_commAbort = true;
        return;
    }
    m_g.rowCount = b.rows;
    for (short m = 1; m <= m_g.rowCount; ++m) {
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), m, 1);
        if (strict && src == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH)
            m_view.MessageBox("Check RS232C line", kMB_OK);
            m_commAbort = true;
            return;
        }
        m_g.Sleep(2000);
        for (short k = 2; k < m_g.regCount; ++k) {
            m_g.ecs->ClearCache();
            int v = 0;
            int rc = m_g.ecs->ReadReg(static_cast<WORD>(h[k]), v, 1);
            if (rc == ECS_ERR_COMM) {
                m_view.MessageBox("Check RS232C line", kMB_OK);
                if (strict) m_commAbort = true;   // DEVIATION (SAFETY SWITCH): SaveFromMonitor stops
                return;
            }
            if (rc == ECS_OK) {
                WriteValue(static_cast<short>(v));
            } else {
                std::string line = StrFormat("%3d:%-15s:Read =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])));
                WriteErr();
                Log(line);
            }
        }
    }
    if (strict && selRc != ECS_OK) {   // DEVIATION (SAFETY SWITCH, review S3)
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): restored even when the read above failed.
    m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
}

// Original: 0x43b43b CSaveDataDlg::SaveBlockType4
// Handle 0 selects rows 0..rows-1; registers 1..n-1 are read per row.
void CSaveDataDlg::SaveBlockType4(short block)
{
    if (m_g.regCount <= 0) return;
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    BoundedStrcpy(label, sizeof(label), StrFormat("=%-14s", BlockName(b).c_str()));
    m_file.Write(label, 16);
    std::vector<int> h = SpHandles(b, m_g.regCount);
    int saved = 0;
    m_g.ecs->ClearCache();
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);
    if (strict && selRc == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH): stop before any write
        m_view.MessageBox("Check RS232C line", kMB_OK);
        m_commAbort = true;
        return;
    }
    m_g.rowCount = b.rows;
    for (short m = 0; m < m_g.rowCount; ++m) {
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), m, 1);
        if (strict && src == ECS_ERR_COMM) {   // DEVIATION (SAFETY SWITCH)
            m_view.MessageBox("Check RS232C line", kMB_OK);
            m_commAbort = true;
            return;
        }
        m_g.Sleep(2000);
        for (short k = 1; k < m_g.regCount; ++k) {
            m_g.ecs->ClearCache();
            int v = 0;
            int rc = m_g.ecs->ReadReg(static_cast<WORD>(h[k]), v, 1);
            if (rc == ECS_ERR_COMM) {
                m_view.MessageBox("Check RS232C line", kMB_OK);
                if (strict) m_commAbort = true;   // DEVIATION (SAFETY SWITCH): SaveFromMonitor stops
                return;
            }
            if (rc == ECS_OK) {
                WriteValue(static_cast<short>(v));
            } else {
                std::string line = StrFormat("%3d:%-15s:Read =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])));
                WriteErr();
                Log(line);
            }
        }
    }
    if (strict && selRc != ECS_OK) {   // DEVIATION (SAFETY SWITCH, review S3)
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): restored even when the read above failed.
    m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
}

// =============================================================================================
// CLoadDataDlg
// =============================================================================================

// Original: 0x419970 CLoadDataDlg::CLoadDataDlg
CLoadDataDlg::CLoadDataDlg(DlgGlobals& g, ILoadDataView& view, IDlgFile& file)
    : m_g(g), m_view(view), m_file(file)
{
}

// Original: 0x419bb0 CLoadDataDlg::~CLoadDataDlg
// Original: 0x41ca60 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CLoadDataDlg; if (flags & 1) CObject::operator delete)
CLoadDataDlg::~CLoadDataDlg()
{
    if (m_file.IsOpen()) m_file.Close();
}

// Original: 0x419d75 CLoadDataDlg::DoDataExchange
std::vector<int> CLoadDataDlg::DdxControls()
{
    return {IDC_GO, IDC_DISPLAY, IDC_FILENAME, IDC_PROGRESS, IDC_LIST};
}

// Original: 0x419e1b CLoadDataDlg::OnInitDialog
int CLoadDataDlg::OnInitDialog()
{
    m_g.logShown = 0;
    m_g.monitor->MonitorEnterService();
    if (m_g.bEcsLinkFailed != 0) {
        OnOK();
        return 1;
    }
    m_view.SetProgressRange(IDC_PROGRESS, 0, 100);
    m_view.ShowControl(IDC_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_DISPLAY, kSW_HIDE);
    std::string savePath = m_g.settings->GetString("WINDAS", "SAVE_PATH", "");
    m_g.blockCount = m_g.std->GetCount();
    m_g.groupCount = m_g.ecs->GetGroupCount();
    m_view.LogReset(IDC_LIST);
    Log(StrFormat(" === Load Data List ==="));

    FileDialogRequest req;
    req.open = true;
    req.defExt = "*.dat";
    req.flags = 0x1004;   // OFN_FILEMUSTEXIST | OFN_HIDEREADONLY
    req.filter = "FILE(*.dat)|*.dat|ALL FILES|*.*||";
    req.initialDir = savePath;
    req.title = "Load the data from File to monitor";
    FileDialogResult res = m_view.RunFileDialog(req);
    if (res.result == kIDOK) {
        m_g.dataFileName = res.fileName;
        m_g.dataFilePath = res.pathName;
        std::size_t keep = m_g.dataFilePath.size() >= m_g.dataFileName.size()
                               ? m_g.dataFilePath.size() - m_g.dataFileName.size() : 0;
        savePath = m_g.dataFilePath.substr(0, keep);
        m_g.settings->WriteString("WINDAS", "SAVE_PATH", savePath);
    } else {
        OnCancel();
    }
    m_view.SetControlText(IDC_FILENAME, "Load File :" + m_g.dataFileName);
    return 1;
}

// Original: 0x41c8f0 CLoadDataDlg::OnGo
void CLoadDataDlg::OnGo()
{
    LoadToMonitor();
}

// Original: 0x41c916 CLoadDataDlg::OnDisplayData
void CLoadDataDlg::OnDisplayData()
{
    bool show = (m_g.logShown == 0);
    m_view.ShowControl(IDC_LIST, show ? kSW_SHOW : kSW_HIDE);
    m_g.logShown = show ? 1 : 0;
}

// Original: 0x41c9ed CLoadDataDlg::OnOK
void CLoadDataDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0) m_g.monitor->MonitorExitService();
    m_view.EndDialog(kIDOK);
}

// Original: 0x41c903 CLoadDataDlg::OnCancel
void CLoadDataDlg::OnCancel()
{
    m_view.EndDialog(kIDCANCEL);
}

// Original: 0x41c960 CLoadDataDlg::OnCtlColor
CtlColorResult CLoadDataDlg::OnCtlColor(int nCtlColor) const
{
    return DataDlgCtlColor(nCtlColor, kBrushDlg, kBrushList, kBrushStatic);
}

void CLoadDataDlg::Log(const std::string& s) { m_view.LogAdd(IDC_LIST, s); }

// Read(5) into the value buffer and Read(2) into the separator buffer.
// DEVIATION: the original's value buffer (char[8] at ebp-0x1c / ebp-0x48 / ebp-0x94) is not
// initialised, so byte 5 (after the 5 bytes read) is whatever was on the stack, and strcmp / atoi /
// sscanf read on into it. We zero it, so the 5 bytes are always read as a C string. For the files
// Save writes this gives the intended result.
void CLoadDataDlg::ReadValue(char (&val)[8], char (&sep)[8])
{
    std::memset(val, 0, sizeof(val));
    std::memset(sep, 0, sizeof(sep));
    m_file.Read(val, 5);
    m_file.Read(sep, 2);
}

bool CLoadDataDlg::ReadLabel(char (&label)[24])
{
    std::memset(label, 0, sizeof(label));
    m_file.Read(label, 16);
    return std::strncmp(label, "=", 1) == 0;
}

// Original: 0x41b858 CLoadDataDlg::LoadToMonitor
int CLoadDataDlg::LoadToMonitor()
{
    int progress = 0;
    m_commAbort = false;
    m_view.SetProgressPos(IDC_PROGRESS, progress);
    if (m_file.Open(m_g.dataFilePath, IDlgFile::modeRead) == 0)
        return 1;   // no message, as in the original

    m_g.monitor->RunStdSequenceA();

    // DEVIATION: one extra byte so the strcmp below always stops (the original compares 16-byte
    // stack buffers and relies on the file having a NUL in each field, which Save always writes).
    char fModel[17] = {}, fMdl[17] = {}, fStd[17] = {};
    m_file.Read(fModel, 16);
    m_file.Read(fMdl, 16);   // read, never checked
    m_file.Read(fStd, 16);
    (void)fMdl;

    char now[16];
    Field15(now, m_g.modelName);
    if (std::strcmp(fModel, now) != 0) {
        std::string q = StrFormat("Now  model = %-15s\nSave model = %-15s\n\nLoad OK?", now, fModel);
        if (m_view.MessageBox(q, kMB_YESNO) == kIDNO)
            return 0;   // the file stays open (closed by ~CFile or the next Open)
    }
    Field15(now, m_g.chs->StdFile());
    if (std::strcmp(fStd, now) != 0) {
        m_view.MessageBox(StrFormat("Now using std = %-15s\nSave data std = %-15s\n\nSave format is different !", now, fStd),
                          kMB_OK);
        return 0;
    }
    m_view.ShowControl(IDC_LIST, kSW_HIDE);
    m_view.ShowControl(IDC_PROGRESS, kSW_SHOW);

    const StdBlock* sd = m_g.std->GetData();
    int value = 0;   // last value written; passed to the final FRUSH write (DEVIATION: uninitialised
                     // in the original if nothing was written; FRUSH sends nothing anyway)
    char label[24];
    char val[8], sep[8];

    for (int blk = 0; blk < m_g.blockCount; ++blk) {
        if (blk >= 30) break;   // DEVIATION: table size
        const StdMpuBlock& b = sd->blocks[blk];
        progress += 4;
        if (progress > 0x50) progress = 0x50;
        m_view.SetProgressPos(IDC_PROGRESS, progress);
        m_g.regCount = b.n;
        std::string name = BlockName(b);
        Log(StrFormat("LABEL = %-15s", name.c_str()));

        if (IsSpecialBlock(name)) {
            LoadBlock(static_cast<short>(blk));
            // ORIGINAL BUG (kept when the strict switch is off): after a comm error inside a special block
            // the original goes on with the next block (more writes, its Service Save, FRUSH, sequence B).
            // DEVIATION (SAFETY SWITCH): when strict, stop here; CommError has said so.
            if (m_commAbort) return 0;   // only ever set when strict
            continue;
        }

        // Only the first character of the label is checked; the block name in the file is not compared.
        if (!ReadLabel(label)) {
            Log("Label data different");
            m_view.MessageBox("Label data different", kMB_OK);
            return 0;
        }
        m_g.rowCount = b.rows;
        if (m_g.rowCount == 0) {
            for (int k = 0; k < m_g.regCount; ++k) {
                WORD h = Handle(b, k);
                signed char flag = b.flag[k];
                if (flag == -1) {
                    ReadValue(val, sep);
                    value = 0;
                    Log(StrFormat("%3d:%-15s:SKIP", k + 1, RegName(m_g.ecs, h)));
                } else if (flag == -99) {
                    ReadValue(val, sep);
                    value = 1;
                    Log(StrFormat("%3d:%-15s:%-5d", k + 1, RegName(m_g.ecs, h), value));
                } else {
                    ReadValue(val, sep);
                    if (std::strcmp(val, kErr) == 0) {
                        Log(StrFormat("%3d:%-15s:=err= Pass", k + 1, RegName(m_g.ecs, h)));
                        continue;
                    }
                    value = std::atoi(val);
                    int rc = m_g.ecs->WriteReg(h, value, 0);   // deferred: merged into block writes
                    if (rc == ECS_ERR_COMM) {
                        CommError();   // "Check RS232C line" (strict: the longer stop message)
                        return 0;
                    }
                    if (rc == ECS_OK)
                        Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, h), value,
                                      (int)static_cast<short>(value)));
                    else
                        Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, h)));
                }
            }
        } else {
            for (int row = 0; row < m_g.rowCount; ++row) {
                ++progress;
                if (progress > 0x50) progress = 0x50;
                m_view.SetProgressPos(IDC_PROGRESS, progress);
                std::string mode = StrFormat("Mode = %-5d", row);
                Log(mode);
                mode = "=" + mode;
                std::memset(label, 0, sizeof(label));
                m_file.Read(label, 16);
                // Only the first 4 characters ("=Mod") are compared.
                if (std::strncmp(label, mode.c_str(), 4) != 0) {
                    Log("Mode data different");
                    m_view.MessageBox("Mode data different", kMB_OK);
                    return 0;
                }
                SelectRow(m_g, row);
                for (int k = 0; k < m_g.regCount; ++k) {
                    WORD h = Handle(b, k);
                    ReadValue(val, sep);
                    if (std::strcmp(val, kErr) == 0) {
                        Log(StrFormat("%-15s:=err= Pass", RegName(m_g.ecs, h)));
                    } else if (b.flag[k] == -1) {
                        value = 0;
                        Log(StrFormat("%-15s:SKIP", RegName(m_g.ecs, h)));
                    } else {
                        value = std::atoi(val);
                        int rc = m_g.ecs->WriteReg(h, value, 0);
                        if (rc == ECS_ERR_COMM) {
                            CommError();
                            return 0;
                        }
                        if (rc == ECS_OK)
                            Log(StrFormat("%-15s:%-5d :%4xH", RegName(m_g.ecs, h), value, (int)static_cast<short>(value)));
                        else
                            Log(StrFormat("%-15s:Write =err= ", RegName(m_g.ecs, h)));
                    }
                }
            }
        }
        if (b.postReg != 0) {
            int prc = m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);   // e.g. CR1 UMT: Restore, Reg_16_1: Service Save
            // DEVIATION (SAFETY SWITCH): a comm error here (it can also come from the pending deferred
            // write this flushes) stops the load; the original ignores the result and goes on.
            if (StrictCommStop(prc)) return 0;
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
    }

    int frc = m_g.ecs->WriteReg(1, value, 1);   // "FRUSH": sends the last deferred write
    // DEVIATION (SAFETY SWITCH): stop before RunStdSequenceB when the flush hit a comm error.
    if (StrictCommStop(frc)) return 0;
    m_g.ecs->ClearCache();
    m_view.SetProgressPos(IDC_PROGRESS, 0x5a);
    m_file.Close();
    m_g.monitor->RunStdSequenceB();
    m_view.SetProgressPos(IDC_PROGRESS, 0x5f);
    m_g.Sleep(100);
    m_view.SetProgressPos(IDC_PROGRESS, 100);
    m_g.Sleep(100);
    m_view.ShowControl(IDC_PROGRESS, kSW_HIDE);
    m_view.ShowControl(IDC_GO, kSW_HIDE);
    m_view.ShowControl(IDC_DISPLAY, m_g.bDebug ? kSW_SHOW : kSW_HIDE);
    return 1;
}

// Original: 0x41b600 CLoadDataDlg::LoadBlock
void CLoadDataDlg::LoadBlock(short block)
{
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    switch (SpecialBlockType(BlockName(b))) {
    case 1:
        LoadBlockType1(block);
        // DEVIATION (SAFETY SWITCH): after a strict comm stop, no post register (Service Save) is written.
        // ORIGINAL BUG (strict off): it is written even after LoadBlockType1 stopped on a comm error.
        if (m_commAbort) break;
        if (b.postReg != 0) {
            int rc = m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            if (StrictCommStop(rc)) break;
            m_g.Sleep(2000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
        break;
    case 2: LoadBlockType2(block); break;
    case 3: LoadBlockType3(block); break;
    case 4: LoadBlockType4(block); break;
    default: break;
    }
}

namespace {
// sscanf("%d") into the function's value local. If it fails ("=err=" in the file) the local keeps the
// previous register's value, which is then WRITTEN to this register.
// ORIGINAL BUG (reproduced, strict switch off): the special-block loaders never check for "=err="
// (review S4; with the switch on, StrictSkipValue skips such an entry first).
// DEVIATION: the local starts at 0 (uninitialised in the original).
void ScanValue(const char* val, int& v)
{
    int t;
    if (std::sscanf(val, "%d", &t) == 1) v = t;
}
} // namespace

const char* const CLoadDataDlg::kStrictCommStopText =
    "Check RS232C line\n\n"
    "Load stopped at this communication error.\n"
    "Nothing more was written to the monitor and no Service Save was sent after it.\n"
    "The monitor may hold a partly loaded setting: load the file again.";

bool CLoadDataDlg::Strict() const { return m_g.ecs != nullptr && m_g.ecs->GetStrictWrites(); }

void CLoadDataDlg::CommError()
{
    if (!Strict()) {
        m_view.MessageBox("Check RS232C line", kMB_OK);
        return;
    }
    // DEVIATION (SAFETY SWITCH): stop the whole load here and say so.
    m_commAbort = true;
    Log("Load stopped: communication error");
    m_view.MessageBox(kStrictCommStopText, kMB_OK);
}

bool CLoadDataDlg::StrictCommStop(int rc)
{
    if (rc != ECS_ERR_COMM || !Strict()) return false;
    CommError();
    return true;
}

void CLoadDataDlg::ReportSelectorNotRestored(WORD h, int rc)
{
    std::string t = SelectorNotRestoredText(m_g.ecs, h, rc);
    Log(StrFormat("%s:Read =err= : NOT restored", RegName(m_g.ecs, h)));
    m_view.MessageBox(t, kMB_OK);
}

bool CLoadDataDlg::StrictSkipValue(const char* val, short k, WORD h)
{
    if (!Strict()) return false;
    int t;
    if (std::strcmp(val, kErr) != 0 && std::sscanf(val, "%d", &t) == 1) return false;
    // DEVIATION (SAFETY SWITCH, review S4): as the normal-block loader does for "=err=".
    Log(StrFormat("%3d:%-15s:=err= Pass", k + 1, RegName(m_g.ecs, h)));
    return true;
}

// Original: 0x41b224 CLoadDataDlg::LoadBlockType1
void CLoadDataDlg::LoadBlockType1(short block)
{
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    if (!ReadLabel(label)) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<int> h = SpHandles(b, m_g.regCount);
    if (h.empty()) h.resize(2, 0);   // DEVIATION: the original reads its uninitialised array
    if (h.size() < 2) h.resize(2, 0);
    short max0 = b.flag[0];
    short max1 = b.flag[1];
    int v = 0;
    char val[8], sep[8];
    for (short i = 0; i <= max0; ++i) {
        m_g.ecs->ClearCache();
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), i, 1);
        if (StrictCommStop(src)) return;   // DEVIATION (SAFETY SWITCH): the original ignores the result
        m_g.Sleep(3000);
        for (short j = 0; j <= max1; ++j) {
            m_g.ecs->ClearCache();
            src = m_g.ecs->WriteReg(static_cast<WORD>(h[1]), j, 1);
            if (StrictCommStop(src)) return;
            for (short k = 2; k < m_g.regCount; ++k) {
                m_g.ecs->ClearCache();
                ReadValue(val, sep);
                if (StrictSkipValue(val, k, static_cast<WORD>(h[k]))) continue;
                ScanValue(val, v);
                m_g.ecs->ClearCache();
                int rc = m_g.ecs->WriteReg(static_cast<WORD>(h[k]), v, 1);
                if (rc == ECS_ERR_COMM) {
                    CommError();
                    return;
                }
                if (rc == ECS_OK)
                    Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])), v,
                                  (int)static_cast<short>(v)));
                else
                    Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k]))));
            }
        }
    }
}

// Original: 0x41acfc CLoadDataDlg::LoadBlockType2
void CLoadDataDlg::LoadBlockType2(short block)
{
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    if (!ReadLabel(label)) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<int> h = SpHandles(b, m_g.regCount);
    if (h.empty()) h.resize(1, 0);   // DEVIATION: as above
    short sel = b.flag[0];
    int saved = 0;
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);   // no ClearCache before it (as in the original)
    if (StrictCommStop(selRc)) return;   // DEVIATION (SAFETY SWITCH): stop before any write
    int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), sel, 1);
    if (StrictCommStop(src)) return;
    m_g.Sleep(3000);
    m_g.monitor->MonitorPowerOn();
    m_g.Sleep(2000);
    m_g.monitor->MonitorPowerOff();
    m_g.Sleep(2000);
    int v = 0;
    char val[8], sep[8];
    for (short k = 1; k < m_g.regCount; ++k) {
        ReadValue(val, sep);
        if (StrictSkipValue(val, k, static_cast<WORD>(h[k]))) continue;
        ScanValue(val, v);
        m_g.ecs->ClearCache();
        int rc = m_g.ecs->WriteReg(static_cast<WORD>(h[k]), v, 1);
        if (rc == ECS_ERR_COMM) {
            CommError();
            return;
        }
        if (rc == ECS_OK)
            Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])), v,
                          (int)static_cast<short>(v)));
        else
            Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k]))));
    }
    if (b.postReg != 0) {
        int prc = m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
        if (StrictCommStop(prc)) return;
        m_g.Sleep(2000);
        Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
    }
    if (strict && selRc != ECS_OK) {
        // DEVIATION (SAFETY SWITCH, review S3): `saved` is not the selector's value; don't write it.
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): the selector is "restored" even when the read above failed.
    int rrc = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
    StrictCommStop(rrc);
}

// Original: 0x41a735 CLoadDataDlg::LoadBlockType3
void CLoadDataDlg::LoadBlockType3(short block)
{
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    if (!ReadLabel(label)) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<int> h = SpHandles(b, m_g.regCount);
    if (h.size() < 2) h.resize(2, 0);   // DEVIATION: as above
    int saved = 0;
    m_g.ecs->ClearCache();
    m_g.rowCount = b.rows;
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);
    if (StrictCommStop(selRc)) return;   // DEVIATION (SAFETY SWITCH): stop before any write
    int v = 0;
    char val[8], sep[8];
    for (short m = 1; m <= m_g.rowCount; ++m) {
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), m, 1);
        if (StrictCommStop(src)) return;
        m_g.Sleep(1000);
        for (short k = 2; k < m_g.regCount; ++k) {
            ReadValue(val, sep);
            if (StrictSkipValue(val, k, static_cast<WORD>(h[k]))) continue;
            ScanValue(val, v);
            m_g.ecs->ClearCache();
            int rc = m_g.ecs->WriteReg(static_cast<WORD>(h[k]), v, 1);
            if (rc == ECS_ERR_COMM) {
                CommError();
                return;
            }
            if (rc == ECS_OK)
                Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])), v,
                              (int)static_cast<short>(v)));
            else
                Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k]))));
        }
        if (b.postReg != 0) {
            int prc = m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            if (StrictCommStop(prc)) return;
            m_g.Sleep(1000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
        int h1rc = m_g.ecs->WriteReg(static_cast<WORD>(h[1]), 0, 1);
        if (StrictCommStop(h1rc)) return;
        m_g.Sleep(1000);
        Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(h[1]))));
    }
    if (strict && selRc != ECS_OK) {   // DEVIATION (SAFETY SWITCH, review S3)
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): restored even when the read above failed.
    int rrc = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
    StrictCommStop(rrc);
}

// Original: 0x41a1db CLoadDataDlg::LoadBlockType4
void CLoadDataDlg::LoadBlockType4(short block)
{
    const bool strict = Strict();
    const StdMpuBlock& b = m_g.std->GetData()->blocks[block];
    char label[24];
    if (!ReadLabel(label)) {
        Log("Label data different");
        m_view.MessageBox("Label data different", kMB_OK);
        return;
    }
    std::vector<int> h = SpHandles(b, m_g.regCount);
    if (h.empty()) h.resize(1, 0);   // DEVIATION: as above
    int saved = 0;
    m_g.ecs->ClearCache();
    m_g.rowCount = b.rows;
    int selRc = m_g.ecs->ReadReg(static_cast<WORD>(h[0]), saved, 1);
    if (StrictCommStop(selRc)) return;   // DEVIATION (SAFETY SWITCH): stop before any write
    int v = 0;
    char val[8], sep[8];
    for (short m = 0; m < m_g.rowCount; ++m) {
        int src = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), m, 1);
        if (StrictCommStop(src)) return;
        m_g.Sleep(1000);
        for (short k = 1; k < m_g.regCount; ++k) {
            ReadValue(val, sep);
            if (StrictSkipValue(val, k, static_cast<WORD>(h[k]))) continue;
            ScanValue(val, v);
            m_g.ecs->ClearCache();
            int rc = m_g.ecs->WriteReg(static_cast<WORD>(h[k]), v, 1);
            if (rc == ECS_ERR_COMM) {
                CommError();
                return;
            }
            if (rc == ECS_OK)
                Log(StrFormat("%3d:%-15s:%-5d :%4xH", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k])), v,
                              (int)static_cast<short>(v)));
            else
                Log(StrFormat("%3d:%-15s:Write =err= ", k + 1, RegName(m_g.ecs, static_cast<WORD>(h[k]))));
        }
        if (b.postReg != 0) {
            int prc = m_g.ecs->WriteReg(static_cast<WORD>(b.postReg), 0, 1);
            if (StrictCommStop(prc)) return;
            m_g.Sleep(1000);
            Log(StrFormat("===== %s =====", RegName(m_g.ecs, static_cast<WORD>(b.postReg))));
        }
    }
    if (strict && selRc != ECS_OK) {   // DEVIATION (SAFETY SWITCH, review S3)
        ReportSelectorNotRestored(static_cast<WORD>(h[0]), selRc);
        return;
    }
    // ORIGINAL BUG (strict switch off): restored even when the read above failed.
    int rrc = m_g.ecs->WriteReg(static_cast<WORD>(h[0]), saved, 1);
    StrictCommStop(rrc);
}

} // namespace windas
