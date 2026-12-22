#include "app/windas_doc.h"
#include "app/monitor_ops.h"
#include "data/load_chain.h"

namespace windas {

namespace {
const char kSection[] = "WINDAS";
} // namespace

CSgCtrl CWINDASDoc::Sg() {
    return CSgCtrl(*m_env.sgState, *m_env.sgDriver, *m_env.sgHost);
}

// Original: 0x444d08 CWINDASDoc::CWINDASDoc
CWINDASDoc::CWINDASDoc(const DocEnv& env) : m_env(env) {
    int ecsType = 1;    // local_3c
    int ecsPort = 1;    // local_50
    int sgName = 0;     // local_58
    int sgPort = 0;     // local_30
    int sgIsaNo = 0;    // local_14
    g_app.pDoc = this;

    ISettingsStore* reg = g_app.settings;
    if (reg) {
        // First run: "INIT" is not yet "INIT_OK". Write the defaults and use them.
        if (reg->GetString(kSection, "INIT", "") != "INIT_OK") {
            reg->WriteString(kSection, "INIT", "INIT_OK");
            reg->WriteInt(kSection, "ECS_TYPE", 1);
            reg->WriteInt(kSection, "ECS_PORT", 1);
            reg->WriteInt(kSection, "SG_NAME", 0);
            reg->WriteInt(kSection, "SG_PORT", 0);
            reg->WriteInt(kSection, "SG_ISANO", 0);
        } else {
            ecsPort = reg->GetInt(kSection, "ECS_PORT", 0);
            sgName = reg->GetInt(kSection, "SG_NAME", 0);
            sgPort = reg->GetInt(kSection, "SG_PORT", 0);
            sgIsaNo = reg->GetInt(kSection, "SG_ISANO", 0);
            ecsType = reg->GetInt(kSection, "ECS_TYPE", 0);
        }
    }

    // new CEcsMonitor(ECS_PORT): opens COM<port> and configures 9600 8N1, 3000 ms.
    if (m_env.makeTransport) m_transport = m_env.makeTransport(ecsPort);
    m_pEcs.reset(new CEcsMonitor(m_transport.get()));
    m_pStd.reset(new CStdData());
    m_pChs.reset(new CChsData());
    m_pMdl.reset(new CMdlData());

    // Any stored type other than 1 becomes ECS2.
    EcsSetType(ecsType == 1 ? 1 : 2);
    g_app.unrelatedStateFlag = 0;

    {
        CSgCtrl sg = Sg();
        sg.SetSgName(sgName);
        sg.SetSgPort(sgPort);
        sg.SetSgIsaNo(sgIsaNo);
        sg.SgOpen();
        sg.SgInit();
    }
    {
        CGlobals g;
        LoadPrevModelFromRegistry();
        LoadModel(m_mdlFile);
        // The original ends with a HASP call (query 0x929) that only stores DAT_00460586 for the
        // startup key check. Removed with the dongle code (docs/notes_license_logging.md).
    }
}

// Original: 0x4451ad FUN_004451ad
// Original: 0x445b00 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CWINDASDoc; if (flags & 1) CObject::operator delete)
CWINDASDoc::~CWINDASDoc() {
    // Deleted in the original's order: monitor, std, chs, mdl.
    if (g_app.pEcs == m_pEcs.get()) g_app.pEcs = nullptr;
    m_pEcs.reset();
    m_transport.reset();
    m_pStd.reset();
    m_pChs.reset();
    m_pMdl.reset();
    {
        CSgCtrl sg = Sg();
        sg.SgClose();
    }
    if (g_app.pDoc == this) g_app.pDoc = nullptr;
}

void CWINDASDoc::UpdateAllViews() {
    ++m_updateCount;
    if (m_env.updateAllViews) m_env.updateAllViews();
}

// Original: 0x44559e CWINDASDoc::LoadModel
void CWINDASDoc::LoadModel(const std::string& mdlFile) {
    // GetModuleFileNameA folder + "\data\" + name, through the data layer's load chain (which shows
    // "No mdl Files" / "No chs Files " / "No std Files " and clears the names as the original does).
    const std::string root = g_app.host ? g_app.host->ModuleDir() : std::string(".");
    ModelFiles files;
    files.chsFile = m_chsFile;
    files.stdFile = m_stdFile;
    files.busFile = m_busFile;
    std::string busPath;
    const int st = LoadModelData(root, mdlFile, *m_pMdl, *m_pChs, *m_pStd, files, busPath);
    switch (st) {
    case LOAD_MODEL_NO_MDL:
        m_mdlFile.clear();       // doc+0x68 = ""
        m_chsFile.clear();       // doc+0x6c = ""
        return;
    case LOAD_MODEL_NO_CHS:
        m_chsFile.clear();
        return;
    case LOAD_MODEL_NO_STD:
        m_chsFile = files.chsFile;
        m_stdFile.clear();
        return;
    default:
        break;
    }
    m_chsFile = files.chsFile;
    m_stdFile = files.stdFile;
    m_busFile = files.busFile;
    if (m_pEcs->LoadFile(busPath) == 0) {
        DataMessageBox("No bus Files");
        m_busFile.clear();
        return;
    }
    UpdateAllViews();
}

// Original: 0x445308 FUN_00445308
void CWINDASDoc::ReopenEcsPort(int portNo) {
    const bool wasGlobal = (g_app.pEcs == m_pEcs.get());
    m_pEcs.reset();
    m_transport.reset();
    if (m_env.makeTransport) m_transport = m_env.makeTransport(portNo);
    m_pEcs.reset(new CEcsMonitor(m_transport.get()));
    // DEVIATION: the original does not update g_pEcs here (only CWINDASView::OnInitialUpdate sets it), so
    // g_pEcs keeps pointing at the freed object. It works there only because the heap hands the same
    // 0x85c-byte block to the new object. We point g_pEcs at the new object.
    if (wasGlobal) g_app.pEcs = m_pEcs.get();
    LoadModel(m_mdlFile);
}

// Original: 0x4453cd CWINDASDoc::OnNewDocument
int CWINDASDoc::OnNewDocument(int base) {
    return base != 0 ? 1 : 0;
}

// Original: 0x4453ed CWINDASDoc::Serialize
void CWINDASDoc::Serialize(bool isStoring) {
    (void)isStoring;   // ar.IsStoring() is called and its result ignored: nothing is stored or loaded
}

// Original: 0x445402 CWINDASDoc::OnFileOpen
void CWINDASDoc::OnFileOpen(bool ok, const std::string& fileTitle) {
    if (!ok) return;
    m_mdlFile = fileTitle + ".mdl";
    // Note: g_strMdlFile and the registry are not updated here (only the model-select grid does that).
    LoadModel(m_mdlFile);
}

} // namespace windas
