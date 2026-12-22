// PasswordDlg.cpp : implementation file (CPasswordDlg)
//
// Matching source, TU #36 (0x42a4e0-0x42a6df). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "PasswordDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg dialog


// Original: 0x42a4e0 95
CPasswordDlg::CPasswordDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPasswordDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPasswordDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

// Original: 0x42a53f 84
CPasswordDlg::~CPasswordDlg()
{
}


// Original: 0x42a593 46
void CPasswordDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPasswordDlg)
	DDX_Control(pDX, IDC_EDIT_1108, m_edit);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPasswordDlg, CDialog)
	//{{AFX_MSG_MAP(CPasswordDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x451aa0, no entries) emits, at its position:
// Original: 0x42a5c1 10  CPasswordDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x42a5cb 16  CPasswordDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg message handlers

// Original: 0x42a5db 142
void CPasswordDlg::OnOK()
{
	CString strPass;					// [ebp-0x10]  EH state 0

	strPass = "";
	m_edit.GetWindowText(strPass);
	// operator==(LPCTSTR, const CString&) (COMDAT 0x42a6c0): the literal is the left operand.
	if ("GET_ETI" == strPass)
		m_bOk = 1;

	CDialog::OnOK();
}

// Original: 0x42a669 28
void CPasswordDlg::OnCancel()
{
	m_bOk = 0;

	CDialog::OnCancel();
}

// Original: 0x42a690 43  CPasswordDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x42a6c0 24  operator==(LPCTSTR, const CString&) (MFC 4.2 afx.inl inline, COMDAT)
