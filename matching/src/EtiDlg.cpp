// EtiDlg.cpp : implementation file (CEtiDlg)
//
// Matching source, TU #16 (0x40eb10-0x40ec7f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "EtiDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEtiDlg dialog


// Original: 0x40eb10 95
CEtiDlg::CEtiDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CEtiDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CEtiDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


// Original: 0x40eb6f 46
void CEtiDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEtiDlg)
	DDX_Control(pDX, IDC_STATIC_1109, m_stHours);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEtiDlg, CDialog)
	//{{AFX_MSG_MAP(CEtiDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x4506a8, no entries) emits, at its position:
// Original: 0x40eb9d 10  CEtiDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x40eba7 16  CEtiDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CEtiDlg message handlers

// Original: 0x40ebb7 71
BOOL CEtiDlg::OnInitDialog()
{
	char szBuf[12];						// [ebp-0xc]  UNSURE: size (slots 0xc..0x1 free; 10 chars + NUL needed)

	CDialog::OnInitDialog();

	sprintf(szBuf, "%-10.1f", m_fHours);
	m_stHours.SetWindowText(szBuf);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x40ec00 43  CEtiDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x40ec30 75  CEtiDlg::~CEtiDlg (implicit, COMDAT)
