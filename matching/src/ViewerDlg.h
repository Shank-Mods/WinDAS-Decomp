// ViewerDlg.h : header file for the CViewerDlg dialog (backup .dat viewer, IDD 140)
//
// Matching source for TU #49 (tu_map.md: 0x442060-0x443d2f). Layout: layouts/dlgdata.h
// L_CViewerDlg (size 0x130). vtable 0x452180: 1 scalar deleting dtor 0x443d00 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 49 OnInitDialog, 52 OnCancel.
// Message map 0x452130: ON_LBN_DBLCLK(1057) OnDblclkList, ON_WM_CTLCOLOR.
// Lists the .std blocks of a backup file (left list) and shows one block's saved values (right list).
// UNSURE: member and method names are ours (tu_map.csv / NAMES.md where they exist).

#if !defined(AFX_VIEWERDLG_H__WINDAS__INCLUDED_)
#define AFX_VIEWERDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Globals used here: SaveDataDlg.h (data-dialog globals) and Service.h (brushes).

// Globals defined in ViewerDlg.cpp. UNSURE: names.
extern int		g_nViewerSel;			// 0x4606dc  left-list selection (block index + 1 is shown)
extern int		g_bViewerModelOk;		// 0x4606d8  "Viewer OK?" answered for a different model

/////////////////////////////////////////////////////////////////////////////
// CViewerDlg dialog

class CViewerDlg : public CDialog
{
// Construction
public:
	BOOL ViewFile();
	void ViewBlock(short nBlock);
	void ViewBlockType1(short nBlock);
	void ViewBlockType3(short nBlock);
	CViewerDlg(CWnd* pParent = NULL);   // standard constructor
	~CViewerDlg();

// Dialog Data
	//{{AFX_DATA(CViewerDlg)
	enum { IDD = IDD_VIEWER };
	/*0x060*/ CListBox	m_listBlocks;
	/*0x0a0*/ CListBox	m_listData;
	/*0x0e0*/ CStatic	m_stFileName;
	//}}AFX_DATA
	/*0x120*/ CFile		m_file;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CViewerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CViewerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkList();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIEWERDLG_H__WINDAS__INCLUDED_)
