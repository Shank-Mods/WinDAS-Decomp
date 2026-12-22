// WINDASDoc.h : interface of the CWINDASDoc class
//
// Matching source for TU #52 (tu_map.md: 0x444c70-0x445b8f). Layout: layouts/app.h L_CWINDASDoc
// (size 0x78). vtable 0x452500 (2 Serialize); message map 0x4524c8 (ID_FILE_OPEN).
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_WINDASDOC_H__WINDAS__INCLUDED_)
#define AFX_WINDASDOC_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CEcsMonitor;
class CMdlData;
class CChsData;
class CStdData;
class CWINDASDoc;

// Globals defined in WINDASDoc.cpp
// UNSURE: owner TU and name. g_nHaspDocCheck (0x460586) lies in Service.cpp's .bss block
// (integration.md 3.3) and is declared in Service.h now.
extern CWINDASDoc*	g_pDoc;				// 0x4607a8

class CWINDASDoc : public CDocument
{
protected: // create from serialization only
	CWINDASDoc();
	DECLARE_DYNCREATE(CWINDASDoc)

// Attributes
public:
	/*0x054*/ CEcsMonitor*	m_pEcs;
	/*0x058*/ CMdlData*		m_pMdl;
	/*0x05c*/ CChsData*		m_pChs;
	/*0x060*/ CStdData*		m_pStd;
	/*0x064*/ int			m_nUnused64;	// UNSURE: never accessed
	/*0x068*/ CString		m_strMdlFile;	// e.g. "3549.mdl"
	/*0x06c*/ CString		m_strChsFile;
	/*0x070*/ CString		m_strBusFile;
	/*0x074*/ CString		m_strStdFile;

// Operations
public:
	void ReopenEcsPort(int nPort);
	void LoadModel(CString strMdlFile);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWINDASDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWINDASDoc();

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CWINDASDoc)
	afx_msg void OnFileOpen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDASDOC_H__WINDAS__INCLUDED_)
