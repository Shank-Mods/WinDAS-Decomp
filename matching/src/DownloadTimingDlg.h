// DownloadTimingDlg.h : header file for the CDownloadTimingDlg dialog ("Download Timing Data", IDD 144)
//
// Matching source for TU #12 (tu_map.md: 0x40ae80-0x40b86f). Layout: layouts/dlgpreset.h
// L_CDownloadTimingDlg (size 0x160). vtable 0x4504f0: slot 1 = scalar deleting dtor 0x40b6f0
// (COMDAT), 12 GetMessageMap, 35 DoDataExchange, 49 OnInitDialog, 51 OnOK.
// No destructor is declared: the implicit one is the COMDAT 0x40b720, emitted in this TU.
// UNSURE: member names; DownloadPresetTimings / GetMpuData are members (__thiscall on the dialog,
// ecx = this), names from names.tsv.

#if !defined(AFX_DOWNLOADTIMINGDLG_H__WINDAS__INCLUDED_)
#define AFX_DOWNLOADTIMINGDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// g_bDataListShown (0x460548, was g_bDownloadListShown) and g_nGroupCount (0x46054c) were defined
// in DownloadTimingDlg.cpp; integration.md 3.3 moves them to SaveDataDlg.cpp (SaveDataDlg.h).

/////////////////////////////////////////////////////////////////////////////
// CDownloadTimingDlg dialog

class CDownloadTimingDlg : public CDialog
{
// Construction
public:
	CDownloadTimingDlg(CWnd* pParent = NULL);   // standard constructor
	int DownloadPresetTimings();
	short GetMpuData();					// 0x40b616, no callers

// Dialog Data
	//{{AFX_DATA(CDownloadTimingDlg)
	enum { IDD = IDD_DOWNLOAD_TIMING };
	/*0x060*/ CProgressCtrl	m_progress;
	/*0x0a0*/ CListBox	m_list;
	/*0x0e0*/ CButton	m_btnDisplay;
	/*0x120*/ CButton	m_btnGo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDownloadTimingDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDownloadTimingDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGo();
	afx_msg void OnDisplayData();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOWNLOADTIMINGDLG_H__WINDAS__INCLUDED_)
