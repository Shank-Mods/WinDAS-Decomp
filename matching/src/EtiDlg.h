// EtiDlg.h : header file for the CEtiDlg dialog (IDD 110, elapsed-time display)
//
// Matching source for TU #16 (tu_map.md: 0x40eb10-0x40ec7f). Layout: layouts/dlgdata.h
// L_CEtiDlg (size 0xa4). vtable 0x4506c8: slot 1 = scalar deleting dtor 0x40ec00 (COMDAT),
// 12 GetMessageMap (map 0x4506a8, no entries), 35 DoDataExchange, 49 OnInitDialog.
// No destructor is declared: the implicit one is the COMDAT 0x40ec30, emitted in this TU.
// UNSURE: names are ours ("ETI" = elapsed time indicator, from the "GET_ETI" password).

#if !defined(AFX_ETIDLG_H__WINDAS__INCLUDED_)
#define AFX_ETIDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CEtiDlg dialog

class CEtiDlg : public CDialog
{
// Construction
public:
	CEtiDlg(CWnd* pParent = NULL);   // standard constructor

	/*0x060*/ float m_fHours;		// set by CAboutDlg::PreTranslateMessage before DoModal

// Dialog Data
	//{{AFX_DATA(CEtiDlg)
	enum { IDD = IDD_ETI };
	/*0x064*/ CStatic	m_stHours;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEtiDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CEtiDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ETIDLG_H__WINDAS__INCLUDED_)
