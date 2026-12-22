// SaveDataDlg.h : header file for the CSaveDataDlg dialog ("Save Data to File", IDD 136)
//
// Matching source for TU #42 (tu_map.md: 0x43ab80-0x43d7bf). Layout: layouts/dlgdata.h
// L_CSaveDataDlg (size 0x1b0). vtable 0x451f20: slot 1 = scalar deleting dtor 0x43d790 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 49 OnInitDialog, 51 OnOK, 52 CDialog::OnCancel.
// Reads every register of the .std block list from the monitor and writes them to a *.dat file
// (format: 3 x 16-byte names, then per block a 16-byte "=label" and 7 bytes per value).
// UNSURE: member, local and global names are ours.

#if !defined(AFX_SAVEDATADLG_H__WINDAS__INCLUDED_)
#define AFX_SAVEDATADLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"		// src/ui/resource.h (pilot_build_dlgdata.ps1 adds /I src\ui)
#include "Service.h"		// CGlobals and the program globals (Service.cpp, TU #43)

// ECS transaction results (CEcsMonitor::ReadReg / WriteReg). UNSURE: names.
#ifndef ECS_OK
#define ECS_OK			1
#endif
#ifndef ECS_ERR_LINK
#define ECS_ERR_LINK	0x20000001		// no answer on the bus ("Check RS232C line")
#endif

/////////////////////////////////////////////////////////////////////////////
// Data-dialog globals (shared by CSaveDataDlg, CLoadDataDlg, CMpuDlg, CViewerDlg, CExpertDlg, ...)
//
// All defined in SaveDataDlg.cpp. g_strDataFileName / g_strDataFilePath and g_szSaveDataDir: their
// $E static ctor/dtor functions 0x43ab80..0x43abba are this TU's first functions; g_szSaveDataDir
// is only used here. Integration (integration.md group A + 3.3): 0x460548..0x46055b sit directly
// below them (VC6 lays out a TU's .bss in reverse definition order, see Service.cpp) and above
// QdSg's block, so they are defined here too (likely). 0x460548 was g_bDownloadListShown in
// DownloadTimingDlg (defined there) and g_bDataListShown here: one name now.

extern BOOL		g_bDataListShown;		// 0x460548  log list visible (DownloadTimingDlg.h: g_bDownloadListShown)
extern int		g_nGroupCount;			// 0x46054c  CEcsBus::GetGroupCount
extern int		g_nUserModes;			// 0x460550  rows of the current .std block (STD_BLOCK::byRows)
extern int		g_nDataRegCount;		// 0x460554  registers of the current .std block (byCount)
extern int		g_nDataBlockCount;		// 0x460558  CStdData::GetBlockCount
extern CString	g_strDataFilePath;		// 0x46055c
extern CString	g_strDataFileName;		// 0x460560
extern char		g_szSaveDataDir[8];		// 0x460564  UNSURE: type/size (8 bytes of .bss, only read as LPCTSTR)

// The dialog brushes g_pBrush56c..580 are Service.cpp's (integration.md group B): Service.h.

/////////////////////////////////////////////////////////////////////////////
// CSaveDataDlg dialog

class CSaveDataDlg : public CDialog
{
// Construction
public:
	CSaveDataDlg(CWnd* pParent = NULL);   // standard constructor
	void SaveBlockType4(short nBlock);
	void SaveBlockType3(short nBlock);
	void SaveBlockType2(short nBlock);
	void SaveBlockType1(short nBlock);
	void SaveBlock(short nBlock);
	int SaveFromMonitor();

// Dialog Data
	//{{AFX_DATA(CSaveDataDlg)
	enum { IDD = IDD_SAVE_DATA };
	/*0x060*/ CButton	m_btnGo;
	/*0x0a0*/ CButton	m_btnDisplay;
	/*0x0e0*/ CProgressCtrl	m_progress;
	/*0x120*/ CStatic	m_stFileName;
	/*0x160*/ CListBox	m_list;
	//}}AFX_DATA
	/*0x1a0*/ CFile		m_file;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSaveDataDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSaveDataDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CSaveDataDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGo();
	afx_msg void OnDisplayData();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SAVEDATADLG_H__WINDAS__INCLUDED_)
