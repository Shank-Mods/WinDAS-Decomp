// CWINDASDoc: the MFC document (ctor 0x444d08, vtable 0x452500). It owns the four loaded objects
// (CEcsMonitor at +0x54, CMdlData +0x58, CChsData +0x5c, CStdData +0x60) and the four file-name
// CStrings (+0x68 mdl, +0x6c chs, +0x70 bus, +0x74 std).
//
// Rebuild: the COM port is opened through a TransportFactory (the original's CEcsMonitor(int portNo)
// opens "COM<n>" itself), the pattern generator through the SG layer, messages and the registry through
// g_app.host / g_app.settings. UpdateAllViews is a callback.
#pragma once
#include "app/app_globals.h"
#include "common/interfaces.h"
#include "sg/sg_ctrl.h"
#include <functional>
#include <memory>
#include <string>

namespace windas {

// Opens the monitor link for registry ECS_PORT n (the original: CreateFileA("COM<n>") in 0x4052f7).
using TransportFactory = std::function<std::unique_ptr<ITransport>(int portNo)>;

struct DocEnv {
    TransportFactory makeTransport;   // required
    SgState*   sgState = nullptr;     // SG globals (required)
    ISgDriver* sgDriver = nullptr;    // generator DLLs (required; RecordingSgDriver in tests)
    ISgHost*   sgHost = nullptr;      // required
    std::function<void()> updateAllViews;   // CDocument::UpdateAllViews(NULL, 0, NULL); may be empty
};

class CWINDASDoc {
public:
    // Original: 0x444d08 CWINDASDoc::CWINDASDoc
    // Needs g_app.settings and g_app.host. Reads/initialises the WINDAS registry values, opens the port,
    // sets the ECS type, opens and initialises the SG, restores the previous model and loads it.
    explicit CWINDASDoc(const DocEnv& env);
    // Original: 0x4451ad FUN_004451ad (CWINDASDoc::~CWINDASDoc): deletes the four objects, SgClose.
    ~CWINDASDoc();

    CWINDASDoc(const CWINDASDoc&) = delete;
    CWINDASDoc& operator=(const CWINDASDoc&) = delete;

    // Original: 0x44559e CWINDASDoc::LoadModel(CString mdlFile)
    // <exe dir>\data\: mdl -> chs -> std -> bus/ec2 (CEcsBus::LoadFile), each failure shows its box and
    // stops; on success UpdateAllViews.
    void LoadModel(const std::string& mdlFile);

    // Original: 0x445308 FUN_00445308 (proposed CWINDASDoc::ReopenEcsPort(int portNo))
    // Called by CConfigDlg::OnOK 0x406b22 after the registry is written.
    void ReopenEcsPort(int portNo);

    // Original: 0x4453cd CWINDASDoc::OnNewDocument (CDocument::OnNewDocument != 0)
    // `base` is the result of CDocument::OnNewDocument (supplied by the MFC shell).
    int OnNewDocument(int base = 1);

    // Original: 0x4453ed CWINDASDoc::Serialize: only ar.IsStoring() (nothing is read or written).
    void Serialize(bool isStoring);

    // Original: 0x445402 CWINDASDoc::OnFileOpen (after the "*.mdl" CFileDialog; the shell shows it)
    // ok = DoModal() == IDOK, fileTitle = GetFileTitle(). Sets doc+0x68 = title + ".mdl", LoadModel.
    void OnFileOpen(bool ok, const std::string& fileTitle);

    // CFileDialog arguments of 0x445402 (for the MFC shell).
    static constexpr const char* kOpenDefExt = "*.mdl";
    static constexpr const char* kOpenFilter = "Model FILE(*.mdl)|*.mdl|ALL FILES|*.*||";
    static constexpr unsigned kOpenFlags = 6;   // OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT

    // ---- members (offsets in the original object) ----
    CEcsMonitor* Ecs() { return m_pEcs.get(); }   // +0x54
    CMdlData* Mdl() { return m_pMdl.get(); }      // +0x58
    CChsData* Chs() { return m_pChs.get(); }      // +0x5c
    CStdData* Std() { return m_pStd.get(); }      // +0x60
    std::string m_mdlFile;   // +0x68 e.g. "3549.mdl"
    std::string m_chsFile;   // +0x6c
    std::string m_busFile;   // +0x70
    std::string m_stdFile;   // +0x74

    int UpdateAllViewsCount() const { return m_updateCount; }

private:
    void UpdateAllViews();
    CSgCtrl Sg();

    DocEnv m_env;
    std::unique_ptr<ITransport> m_transport;   // closed after the monitor object is deleted
    std::unique_ptr<CEcsMonitor> m_pEcs;
    std::unique_ptr<CStdData> m_pStd;
    std::unique_ptr<CChsData> m_pChs;
    std::unique_ptr<CMdlData> m_pMdl;
    int m_updateCount = 0;
};

} // namespace windas
