#include "stdafx.h"
#include "WINDASDoc.h"
#include "WINDAS.h"

// Original: 0x444c70 CWINDASDoc::CreateObject
// Original: 0x444cde CWINDASDoc::GetRuntimeClass
// Original: 0x444cd4 CWINDASDoc::_GetBaseClass
IMPLEMENT_DYNCREATE(CWINDASDoc, CDocument)

// Message map 0x4524c8
// Original: 0x444cf8 CWINDASDoc::GetMessageMap
// Original: 0x444cee CWINDASDoc::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CWINDASDoc, CDocument)
    ON_COMMAND(ID_FILE_OPEN, &CWINDASDoc::OnFileOpen)   // 0xE101 -> 0x445402
END_MESSAGE_MAP()

// Original: 0x444d08 CWINDASDoc::CWINDASDoc
CWINDASDoc::CWINDASDoc() {
    // Registry defaults, new CEcsMonitor(ECS_PORT) (opens COM<n>, sends nothing), SG open/init,
    // previous model reload: all in windas::CWINDASDoc.
    windas::DocEnv env;
    env.makeTransport = &MakeEcsTransport;
    env.sgState = &theApp.m_sgState;
    env.sgDriver = &theApp.m_sgDriver;
    env.sgHost = AsSgHost(theApp.m_sgHost);
    env.updateAllViews = [this]() { UpdateAllViews(NULL); };
    m_core.reset(new windas::CWINDASDoc(env));
}

// Original: 0x4451ad CWINDASDoc::~CWINDASDoc
CWINDASDoc::~CWINDASDoc() {
    m_core.reset();
}

// Original: 0x4453cd CWINDASDoc::OnNewDocument
BOOL CWINDASDoc::OnNewDocument() {
    return m_core->OnNewDocument(CDocument::OnNewDocument());
}

// Original: 0x4453ed CWINDASDoc::Serialize
void CWINDASDoc::Serialize(CArchive& ar) {
    m_core->Serialize(ar.IsStoring() != FALSE);
}

// Original: 0x445402 CWINDASDoc::OnFileOpen
void CWINDASDoc::OnFileOpen() {
    CFileDialog dlg(TRUE, windas::CWINDASDoc::kOpenDefExt, NULL, windas::CWINDASDoc::kOpenFlags,
                    windas::CWINDASDoc::kOpenFilter);
    const bool ok = dlg.DoModal() == IDOK;
    m_core->OnFileOpen(ok, std::string((LPCSTR)dlg.GetFileTitle()));
}
