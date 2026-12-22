// CSaveDataDlg (IDD 136, "Save": monitor -> file) and CLoadDataDlg (IDD 137, "Load": file -> monitor).
// These back up and restore the monitor's settings memory, so they are the most safety-critical
// dialogs of the program. The file format (".dat") is documented in docs/rebuild_dlgdata.md and
// parsed independently by tools/backup_file.py.
//
// The file layout follows the CURRENT model's .std block table (not anything stored in the file):
//   header  3 x 16 bytes: "%-15s" of the model name, the .mdl file name, the chs's .std file name
//   per std block (CStdData block k):
//     name starts "SP"/"sp" -> special block type 1..4 (SaveBlockType1..4 / LoadBlockType1..4)
//     else 16-byte label "=%-14s" of the block name, then
//       rows == 0: n values
//       rows  > 0: per row a 16-byte "=Mode = %-5d" header, then n values
//   value = 5 bytes ("%5d" of the value as a short, or "=err=") + 2 bytes "  "
#pragma once
#include "dlgdata/dlg_common.h"
#include <memory>

namespace windas {

// The Load and Save views are the same set of calls.
class IDataDlgView : public IDlgView, public ILogListView, public IProgressView, public IFileDialogView {};
class ISaveDataView : public IDataDlgView {};
class ILoadDataView : public IDataDlgView {};

class CSaveDataDlg {
public:
    // Control IDs (DoDataExchange 0x43afd8: +0x60 1039, +0xa0 1040, +0xe0 1044, +0x120 1043, +0x160 1038).
    enum : int {
        IDD = 136,
        IDC_GO = 1039,          // +0x60 "Go"
        IDC_DISPLAY = 1040,     // +0xa0 "Display Data"
        IDC_PROGRESS = 1044,    // +0xe0 msctls_progress32
        IDC_FILENAME = 1043,    // +0x120 static "File Name"
        IDC_LIST = 1038,        // +0x160 list box (log)
    };
    // Brush colours created by the constructor (globals 0x460580, 0x46057c, 0x460578, 0x460574,
    // 0x460570, 0x46056c).
    static constexpr DWORD kBrushDlg = 0xdcc8dc, kBrushUnused = 0xdcb4f0, kBrushList = 0xb4ffff,
                           kBrushStatic = 0xffffc8;

    // Original: 0x43abd3 CSaveDataDlg::CSaveDataDlg
    CSaveDataDlg(DlgGlobals& g, ISaveDataView& view, IDlgFile& file);
    // Original: 0x43ae13 CSaveDataDlg::~CSaveDataDlg (deletes 5 of the 6 brushes; the CFile member
    // closes the file if it is still open)
    ~CSaveDataDlg();

    // Original: 0x43afd8 CSaveDataDlg::DoDataExchange (DDX_Control IDs, in order)
    static std::vector<int> DdxControls();
    // Original: 0x43b07e CSaveDataDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x43d635 CSaveDataDlg::OnGo
    void OnGo();
    // Original: 0x43d648 CSaveDataDlg::OnDisplayData
    void OnDisplayData();
    // Original: 0x43d71f CSaveDataDlg::OnOK
    void OnOK();
    // CDialog::OnCancel (vtable slot 52, not overridden)
    void OnCancel();
    // Original: 0x43d692 CSaveDataDlg::OnCtlColor
    CtlColorResult OnCtlColor(int nCtlColor) const;

    // Original: 0x43c6db CSaveDataDlg::SaveFromMonitor. Returns 0 after "Check RS232C line", else 1.
    int SaveFromMonitor();
    // Original: 0x43c544 CSaveDataDlg::SaveBlock (the "SPn..." blocks; n from the 3rd character)
    void SaveBlock(short block);
    // Original: 0x43c18d CSaveDataDlg::SaveBlockType1
    void SaveBlockType1(short block);
    // Original: 0x43bd2f CSaveDataDlg::SaveBlockType2
    void SaveBlockType2(short block);
    // Original: 0x43b8b5 CSaveDataDlg::SaveBlockType3
    void SaveBlockType3(short block);
    // Original: 0x43b43b CSaveDataDlg::SaveBlockType4
    void SaveBlockType4(short block);

    // Rebuild-only (wave 3 safety): true after a special-block routine stopped on a comm error while the
    // strict switch was on; SaveFromMonitor then stops instead of going on with the next block.
    bool CommAborted() const { return m_commAbort; }

private:
    void WriteValue(short value);            // "%5d" (5 bytes) + "  "
    void WriteErr();                         // "=err=" + "  "
    void Log(const std::string& s);
    // Rebuild-only: the strict-writes switch of the bus (CEcsBus::GetStrictWrites, review S1-S4).
    bool Strict() const;
    // Strict only: report a selector register that could not be read, so it is not "restored" (S3).
    void ReportSelectorNotRestored(WORD h, int rc);

    DlgGlobals& m_g;
    ISaveDataView& m_view;
    IDlgFile& m_file;                        // CFile member at +0x1a0
    char m_labelBuf[24] = {};                // SaveFromMonitor's 16-byte write buffer (ebp-0x6c), kept
                                             // between blocks: the row header copies its stale bytes
    bool m_commAbort = false;                // rebuild-only, not in the original layout
};

class CLoadDataDlg {
public:
    // Control IDs (DoDataExchange 0x419d75: +0x60 1039, +0xa0 1040, +0xe0 1042, +0x120 1041, +0x160 1038).
    enum : int {
        IDD = 137,
        IDC_GO = 1039,          // +0x60
        IDC_DISPLAY = 1040,     // +0xa0
        IDC_FILENAME = 1042,    // +0xe0 static "File Name"
        IDC_PROGRESS = 1041,    // +0x120 msctls_progress32
        IDC_LIST = 1038,        // +0x160
    };
    static constexpr DWORD kBrushDlg = 0xc8e6c8, kBrushUnused = 0xdcb4f0, kBrushList = 0xb4ffff,
                           kBrushStatic = 0xffffc8;

    // Original: 0x419970 CLoadDataDlg::CLoadDataDlg
    CLoadDataDlg(DlgGlobals& g, ILoadDataView& view, IDlgFile& file);
    // Original: 0x419bb0 CLoadDataDlg::~CLoadDataDlg
    ~CLoadDataDlg();

    // Original: 0x419d75 CLoadDataDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x419e1b CLoadDataDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x41c8f0 CLoadDataDlg::OnGo
    void OnGo();
    // Original: 0x41c916 CLoadDataDlg::OnDisplayData
    void OnDisplayData();
    // Original: 0x41c9ed CLoadDataDlg::OnOK
    void OnOK();
    // Original: 0x41c903 CLoadDataDlg::OnCancel (just CDialog::OnCancel)
    void OnCancel();
    // Original: 0x41c960 CLoadDataDlg::OnCtlColor
    CtlColorResult OnCtlColor(int nCtlColor) const;

    // Original: 0x41b858 CLoadDataDlg::LoadToMonitor. Returns 0 when it stops early (model refused,
    // std mismatch, bad label/mode header, "Check RS232C line"), else 1.
    int LoadToMonitor();
    // Original: 0x41b600 CLoadDataDlg::LoadBlock
    void LoadBlock(short block);
    // Original: 0x41b224 CLoadDataDlg::LoadBlockType1
    void LoadBlockType1(short block);
    // Original: 0x41acfc CLoadDataDlg::LoadBlockType2
    void LoadBlockType2(short block);
    // Original: 0x41a735 CLoadDataDlg::LoadBlockType3
    void LoadBlockType3(short block);
    // Original: 0x41a1db CLoadDataDlg::LoadBlockType4
    void LoadBlockType4(short block);

    // Rebuild-only (wave 3 safety): true after a comm error stopped the load while the strict switch was
    // on (nothing was written after it, no further Service Save was sent).
    bool CommAborted() const { return m_commAbort; }
    // The message box text of that strict stop.
    static const char* const kStrictCommStopText;

private:
    void ReadValue(char (&val)[8], char (&sep)[8]);   // Read(5) + Read(2)
    bool ReadLabel(char (&label)[24]);                // Read(16); true if it starts with '='
    void Log(const std::string& s);
    // Rebuild-only: the strict-writes switch of the bus (CEcsBus::GetStrictWrites, review S1-S4).
    bool Strict() const;
    // "Check RS232C line" (original) or, when strict, kStrictCommStopText and m_commAbort = true.
    void CommError();
    // Strict only: rc == ECS_ERR_COMM -> CommError() and true (caller stops before any further write).
    bool StrictCommStop(int rc);
    // Strict only: report a selector register that could not be read, so it is not "restored" (S3).
    void ReportSelectorNotRestored(WORD h, int rc);
    // Strict only: a special-block value that does not parse ("=err=") is logged and not written (S4).
    bool StrictSkipValue(const char* val, short k, WORD h);

    DlgGlobals& m_g;
    ILoadDataView& m_view;
    IDlgFile& m_file;
    bool m_commAbort = false;                         // rebuild-only, not in the original layout
};

} // namespace windas
