// WINDASDoc.cpp : implementation of the CWINDASDoc class
//
// Matching source, TU #52 (0x444c70-0x445b8f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "hasp_pass.h"		// HASP_PASS1/2: written by build_vc6.py from the owner's windas.exe, never committed
#include "resource.h"
#include "Service.h"
#include "SgCtrl.h"
#include "WINDAS.h"

#include "WINDASDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CWINDASDoc*	g_pDoc;
// g_nHaspDocCheck (0x460586): defined in Service.cpp now (integration.md 3.3).

/////////////////////////////////////////////////////////////////////////////
// CWINDASDoc

IMPLEMENT_DYNCREATE(CWINDASDoc, CDocument)

BEGIN_MESSAGE_MAP(CWINDASDoc, CDocument)
	//{{AFX_MSG_MAP(CWINDASDoc)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// IMPLEMENT_DYNCREATE above (CRuntimeClass classCWINDASDoc 0x4524b0) emits, at its position:
// Original: 0x444c70 100 CWINDASDoc::CreateObject (IMPLEMENT_DYNCREATE)
// Original: 0x444cd4 10  CWINDASDoc::_GetBaseClass (IMPLEMENT_DYNCREATE)
// Original: 0x444cde 16  CWINDASDoc::GetRuntimeClass (IMPLEMENT_DYNCREATE)
// The message map above (msgmap 0x4524c8, entries 0x4524d0) emits, at its position:
// Original: 0x444cee 10  CWINDASDoc::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x444cf8 16  CWINDASDoc::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CWINDASDoc construction/destruction

// Original: 0x444d08 1189
// Reads the port / generator settings (first run: writes the defaults), creates the ECS port and
// the data objects, opens the signal generator, reloads the last model and checks the HASP key.
CWINDASDoc::CWINDASDoc()
{
	// TODO: add one-time construction code here
	g_pDoc = this;

	int ecsModel;						// [ebp-0x38]
	int ComPort;						// [ebp-0x4c]
	int nSgKind;						// [ebp-0x54]
	int nSgPort;						// [ebp-0x2c]
	int nSgIsaNo;						// [ebp-0x10]
	CWinApp* pApp;						// [ebp-0x48]
	// frame temporaries: GetProfileString result [ebp-0x58], new-expression pointers
	// [ebp-0x60]..[ebp-0x78] (EH states 4..7) and their results [ebp-0x8c]..[ebp-0x98]

	ecsModel = 1;
	ComPort = 1;
	nSgKind = 0;
	nSgPort = 0;
	nSgIsaNo = 0;
	CString strSection3("WINDAS");		// [ebp-0x14]  EH state 1..
	pApp = AfxGetApp();
	CString strValue;					// [ebp-0x34]
	strValue = pApp->GetProfileString(strSection3, "INIT", NULL);
	if (strValue != "INIT_OK") {
		pApp->WriteProfileString(strSection3, "INIT", "INIT_OK");
		pApp->WriteProfileInt("WINDAS", "ECS_TYPE", 1);
		pApp->WriteProfileInt(strSection3, "ECS_PORT", 1);
		pApp->WriteProfileInt(strSection3, "SG_NAME", 0);
		pApp->WriteProfileInt(strSection3, "SG_PORT", 0);
		pApp->WriteProfileInt(strSection3, "SG_ISANO", 0);
	} else {
		ComPort = pApp->GetProfileInt(strSection3, "ECS_PORT", 0);
		nSgKind = pApp->GetProfileInt(strSection3, "SG_NAME", 0);
		nSgPort = pApp->GetProfileInt(strSection3, "SG_PORT", 0);
		nSgIsaNo = pApp->GetProfileInt(strSection3, "SG_ISANO", 0);
		ecsModel = pApp->GetProfileInt(strSection3, "ECS_TYPE", 0);
	}

	m_pEcs = new CEcsMonitor(ComPort);
	m_pStd = new CStdData;
	m_pChs = new CChsData;
	m_pMdl = new CMdlData;
	if (ecsModel == 1)
		m_pEcs->SetType(1);
	else
		m_pEcs->SetType(2);

	g_bProcOpen = 0;
	CSgCtrl sg;							// [ebp-0x40]
	sg.SetSgName(nSgKind);
	sg.SetSgPort(nSgPort);
	sg.SetSgIsaNo(nSgIsaNo);
	sg.SgOpen();
	sg.SgReset();

	CGlobals globals;					// [ebp-0x24]
	globals.LoadPrevModelFromRegistry();
	LoadModel(m_strMdlFile);			// argument copy [ebp-0x7c]

	// HASP key check (service 5 = READMEMO)
	int pass1;							// [ebp-0x18]
	int pass2;							// [ebp-0x1c]
	int LptNum;						// [ebp-0x50]
	int p1;							// [ebp-0x28]
	int p2;							// [ebp-0x30]
	int p3;							// [ebp-0x3c]
	int p4;							// [ebp-0x44]
	pass1 = HASP_PASS1;
	pass2 = HASP_PASS2;
	LptNum = 0;
	hasp(5, 0x929, LptNum, pass1, pass2, &p1, &p2, &p3, &p4);
	g_nHaspDocCheck = 0x7f - p1 - p2;
}

// Original: 0x4451ad 347
CWINDASDoc::~CWINDASDoc()
{
	delete m_pEcs;
	delete m_pStd;
	delete m_pChs;
	delete m_pMdl;

	CSgCtrl sg;							// [ebp-0x10]
	sg.SgClose();
}

// Original: 0x445308 197
// Replaces the ECS port object (new COM port) and reloads the model with it.
void CWINDASDoc::ReopenEcsPort(int nPort)
{
	delete m_pEcs;
	m_pEcs = new CEcsMonitor(nPort);	// new temporaries [ebp-0x1c]/[ebp-0x18], EH state 0
	LoadModel(m_strMdlFile);			// argument copy [ebp-0x20]
}

// Original: 0x4453cd 32
BOOL CWINDASDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CWINDASDoc serialization

// Original: 0x4453ed 21
void CWINDASDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CWINDASDoc diagnostics

#ifdef _DEBUG
void CWINDASDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CWINDASDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWINDASDoc commands

// Original: 0x445402 412
void CWINDASDoc::OnFileOpen() 
{
	CString strName;						// [ebp-0x210] EH state 0  UNSURE: never used
	CString strPath;						// [ebp-0x20c] EH state 1  UNSURE: never used
	CString strTitle;					// [ebp-0x214] EH state 2
	CFileDialog cfd(TRUE, "*.mdl", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		"Model FILE(*.mdl)|*.mdl|ALL FILES|*.*||", NULL);	// [ebp-0x208] EH state 3
	// frame temporaries: GetFileTitle result [ebp-0x218], operator+ result [ebp-0x21c],
	// argument copy [ebp-0x220]

	if (cfd.DoModal() == IDOK) {
		strTitle = cfd.GetFileTitle();
		m_strMdlFile = strTitle + ".mdl";
		LoadModel(m_strMdlFile);
	}
}

// Original: 0x44559e 1364
// Loads <exe dir>\data\<model>.mdl, then the .chs, .std and .bus files it names.
void CWINDASDoc::LoadModel(CString strMdlFile)
{
	CString strFile;						// [ebp-0x118] UNSURE: never used
	CString strRet;					// [ebp-0x22c]
	CString str1;						// [ebp-0x10]  UNSURE: never used
	CString strSlash;						// [ebp-0x228] UNSURE: never used
	char szExeName[256];					// [ebp-0x21c]
	char szBuf[256];					// [ebp-0x114]
	char* pYen;						// [ebp-0x220]
	short nLen;							// [ebp-0x224]
	MDL_DATA* mdl;						// [ebp-0x14]
	CHS_DATA* pChs;						// [ebp-0x230]
	STD_DATA* pStd;						// [ebp-0x11c]
	// frame temporaries: argument copies [ebp-0x234]..[ebp-0x24c], CString temporaries
	// [ebp-0x238]/[ebp-0x240]/[ebp-0x248], results [ebp-0x254]..[ebp-0x288]

	GetModuleFileName(NULL, szExeName, 255);
	pYen = strrchr(szExeName, '\\');
	nLen = pYen - szExeName;
	strncpy(szBuf, szExeName, nLen);
	szBuf[nLen] = 0;
	strcat(szBuf, "\\data\\");
	strRet = szBuf;

	if (!m_pMdl->Load(strRet + strMdlFile)) {
		AfxMessageBox("No mdl Files");
		m_strMdlFile = "";
		m_strChsFile = "";
		return;
	}
	mdl = m_pMdl->GetData();
	m_strChsFile = (CString)mdl->szChsName;

	if (!m_pChs->Load(strRet + m_strChsFile)) {
		AfxMessageBox("No chs Files ");
		m_strChsFile = "";
		return;
	}
	pChs = m_pChs->GetData();
	m_strStdFile = (CString)pChs->szStdName;

	if (!m_pStd->Load(strRet + m_strStdFile)) {
		AfxMessageBox("No std Files ");
		m_strStdFile = "";
		return;
	}
	pStd = m_pStd->GetData();
	m_strBusFile = (CString)pStd->szBusName;

	if (!m_pEcs->LoadFile(strRet + m_strBusFile)) {
		AfxMessageBox("No bus Files");
		m_strBusFile = "";
		return;
	}

	UpdateAllViews(NULL);
}

// Original: 0x445b00 43  CWINDASDoc::`scalar deleting destructor' (COMDAT)
// Original: 0x445b30 25  CArchive::IsStoring (afx.inl inline, COMDAT)
// Original: 0x445b50 17  CDocument::IsModified (afxwin2.inl inline, COMDAT)
// Original: 0x445b70 22  CDocument::SetModifiedFlag (afxwin2.inl inline, COMDAT)
