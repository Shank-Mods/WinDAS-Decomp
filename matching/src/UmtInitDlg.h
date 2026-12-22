// UmtInitDlg.h : header file for the CUmtInitDlg dialog ("UMT Init", IDD 111)
//
// Matching source for TU #47 (tu_map.md: 0x43fec0-0x44047f). Layout: layouts/dlgpreset.h
// L_CUmtInitDlg (size 0xe0). vtable 0x452050: slot 1 = scalar deleting dtor 0x440450 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange; OnInitDialog/OnOK are CDialog's.
// No destructor is declared: the implicit one is the COMDAT 0x41da60, which the linker kept from
// MainFrm.obj (the first object that instantiates it).
// UNSURE: member names are ours.

#if !defined(AFX_UMTINITDLG_H__WINDAS__INCLUDED_)
#define AFX_UMTINITDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CUmtInitDlg dialog

class CUmtInitDlg : public CDialog
{
// Construction
public:
	CUmtInitDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CUmtInitDlg)
	enum { IDD = IDD_UMT_INIT };
	/*0x060*/ CButton	m_btnGo;
	/*0x0a0*/ CProgressCtrl	m_progress;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUmtInitDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CUmtInitDlg)
	afx_msg void OnGo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UMTINITDLG_H__WINDAS__INCLUDED_)
