// CWINDASDoc (CDocument; ctor 0x444d08, dtor 0x4451ad, vtable 0x452500, message map 0x4524c8).
// All logic is windas::CWINDASDoc (src/core/app); this class is the MFC document around it.
#pragma once
#include "winhost.h"
#include <memory>

class CWINDASDoc : public CDocument {
protected:
    CWINDASDoc();
    DECLARE_DYNCREATE(CWINDASDoc)

public:
    ~CWINDASDoc() override;
    BOOL OnNewDocument() override;
    void Serialize(CArchive& ar) override;

    windas::CWINDASDoc& Core() { return *m_core; }

    afx_msg void OnFileOpen();
    DECLARE_MESSAGE_MAP()

private:
    std::unique_ptr<windas::CWINDASDoc> m_core;
};
