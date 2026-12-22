// PasswordDlg.h : header file for the CPasswordDlg dialog (IDD 109)
//
// Matching source for TU #36 (tu_map.md: 0x42a4e0-0x42a6df). Layout: layouts/dlgdata.h
// L_CPasswordDlg (size 0xa4). vtable 0x451ac0: slot 1 = scalar deleting dtor 0x42a690 (COMDAT),
// 12 GetMessageMap (map 0x451aa0, no entries), 35 DoDataExchange, 51 OnOK, 52 OnCancel.
// Opened from the About box (right-click on the icon, CAboutDlg::PreTranslateMessage 0x44459e);
// "GET_ETI" sets m_bOk, which then opens CEtiDlg.
// UNSURE: member names are ours.

#if !defined(AFX_PASSWORDDLG_H__WINDAS__INCLUDED_)
#define AFX_PASSWORDDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg dialog

class CPasswordDlg : public CDialog
{
// Construction
public:
	CPasswordDlg(CWnd* pParent = NULL);   // standard constructor
	~CPasswordDlg();					// explicit, non-virtual body at 0x42a53f (declared virtual by CObject)

	/*0x060*/ short m_bOk;			// 1 after OK with "GET_ETI", 0 after Cancel; not set by the ctor

// Dialog Data
	//{{AFX_DATA(CPasswordDlg)
	enum { IDD = IDD_PASSWORD };
	/*0x064*/ CEdit	m_edit;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPasswordDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPasswordDlg)
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSWORDDLG_H__WINDAS__INCLUDED_)
