// FailureDlg.h : header file for the CFailureDlg dialog ("Failure", IDD 132)
//
// Matching source for TU #17 (tu_map.md: 0x4186c0-0x41906f). Layout: layouts/dlgdata.h
// L_CFailureDlg (size 0x120). vtable 0x450f88: 1 scalar deleting dtor 0x419040 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 38 PreTranslateMessage, 49 OnInitDialog, 51 OnOK.
// UNSURE: member names; m_st0e0 has no DDX entry.

#if !defined(AFX_FAILUREDLG_H__WINDAS__INCLUDED_)
#define AFX_FAILUREDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Globals used here (brushes, g_bProcOpen, g_bEcsLinkFailed, g_pMdl): Service.h.

/////////////////////////////////////////////////////////////////////////////
// CFailureDlg dialog

class CFailureDlg : public CDialog
{
// Construction
public:
	void ClearFailures();
	void ReadFailures();
	CFailureDlg(CWnd* pParent = NULL);   // standard constructor
	~CFailureDlg();

// Dialog Data
	//{{AFX_DATA(CFailureDlg)
	enum { IDD = IDD_FAILURE };
	/*0x060*/ CStatic	m_stTitle;
	/*0x0a0*/ CListBox	m_list;
	//}}AFX_DATA
	/*0x0e0*/ CStatic	m_st0e0;		// UNSURE: never used


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFailureDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFailureDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnRefresh();
	virtual void OnOK();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FAILUREDLG_H__WINDAS__INCLUDED_)
