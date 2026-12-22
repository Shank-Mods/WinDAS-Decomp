// LoadDataDlg.h : header file for the CLoadDataDlg dialog ("Load Data to Set", IDD 137)
//
// Matching source for TU #23 (tu_map.md: 0x419970-0x41cb1f). Layout: layouts/dlgdata.h
// L_CLoadDataDlg (size 0x1b0). vtable 0x451108: slot 1 = scalar deleting dtor 0x41ca60 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 49 OnInitDialog, 51 OnOK, 52 OnCancel.
// Writes a *.dat file made by CSaveDataDlg back to the monitor.
// The data-dialog globals (g_strDataFilePath, g_nDataRegCount, the brushes, ...) are declared in
// SaveDataDlg.h (that TU defines the file-name CStrings).
// UNSURE: member, local and global names are ours.

#if !defined(AFX_LOADDATADLG_H__WINDAS__INCLUDED_)
#define AFX_LOADDATADLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SaveDataDlg.h"	// shared data-dialog globals, Service.h, resource.h

/////////////////////////////////////////////////////////////////////////////
// CLoadDataDlg dialog

class CLoadDataDlg : public CDialog
{
// Construction
public:
	CLoadDataDlg(CWnd* pParent = NULL);   // standard constructor
	void LoadBlockType4(short nBlock);
	void LoadBlockType3(short nBlock);
	void LoadBlockType2(short nBlock);
	void LoadBlockType1(short nBlock);
	void LoadBlock(short nBlock);
	int LoadToMonitor();

// Dialog Data
	//{{AFX_DATA(CLoadDataDlg)
	enum { IDD = IDD_LOAD_DATA };
	/*0x060*/ CButton	m_btnGo;
	/*0x0a0*/ CButton	m_btnDisplay;
	/*0x0e0*/ CStatic	m_stFileName;
	/*0x120*/ CProgressCtrl	m_progress;
	/*0x160*/ CListBox	m_list;
	//}}AFX_DATA
	/*0x1a0*/ CFile		m_file;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLoadDataDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLoadDataDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CLoadDataDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGo();
	virtual void OnCancel();
	afx_msg void OnDisplayData();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOADDATADLG_H__WINDAS__INCLUDED_)
