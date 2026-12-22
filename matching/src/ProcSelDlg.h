// ProcSelDlg.h : header file for the CProcSelDlg dialog (procedure / touch-up / DCnv list, IDD 142)
//
// Matching source for TU #38 (tu_map.md: 0x42a7b0-0x42d30f). Layout: layouts/dlgdata.h L_CProcSelDlg
// (size 0xa0). vtable 0x451be8: slot 1 = scalar deleting dtor 0x42d2e0 (COMDAT), 12 GetMessageMap,
// 35 DoDataExchange, 49 OnInitDialog, 51 OnOK, 52 OnCancel.
// Lists the model's .prc files (g_nProcMode 1 = procedures, 2 = touch-ups except dcnv.PRC,
// 3 = dcnv.PRC only); a double click runs one in CStepDlg and moves it to "Adjusted".
// UNSURE: member, method and global names are ours (tu_map.csv where it has them).

#if !defined(AFX_PROCSELDLG_H__WINDAS__INCLUDED_)
#define AFX_PROCSELDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "Service.h"		// CGlobals, g_mdlBlock, g_strPrcDir, g_strPrcPath, g_nProcMode


// Globals defined in ProcSelDlg.cpp
extern int		g_nPrcStatus[30];		// 0x45ffac  per .prc: 0 listed, -1 file missing, 1 adjusted
extern int		g_nPrcIndex[35];		// 0x45ff20  list row -> .prc index (-1 = text row)
extern CFont	g_fontProcSel;			// 0x460040  Courier 15/3
extern CBrush*	g_pBrushPs038;			// 0x460038  dialog
extern CBrush*	g_pBrushPs034;			// 0x460034  (unused)
extern CBrush*	g_pBrushPs030;			// 0x460030  (unused)
extern CBrush*	g_pBrushPs02c;			// 0x46002c  (unused)
extern CBrush*	g_pBrushPs028;			// 0x460028  list box
extern CBrush*	g_pBrushPs024;			// 0x460024  statics

/////////////////////////////////////////////////////////////////////////////
// CProcSelDlg dialog

class CProcSelDlg : public CDialog
{
// Construction
public:
	CProcSelDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CProcSelDlg)
	enum { IDD = IDD_PROC_SEL };
	/*0x060*/ CListBox	m_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProcSelDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CProcSelDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CProcSelDlg)
	virtual BOOL OnInitDialog();
	afx_msg void RunSelectedProcedure();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROCSELDLG_H__WINDAS__INCLUDED_)
