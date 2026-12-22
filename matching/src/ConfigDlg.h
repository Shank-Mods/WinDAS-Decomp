// ConfigDlg.h : header file for the CConfigDlg dialog ("Configuration", IDD 131)
//
// Matching source for TU #7 (tu_map.md: 0x405b40-0x406f5f). Layout: layouts/dlgdata.h L_CConfigDlg
// (size 0x160). vtable 0x44f768: slot 1 = scalar deleting dtor 0x406d00 (COMDAT), 12 GetMessageMap,
// 35 DoDataExchange, 49 OnInitDialog, 51 OnOK, 52 OnCancel.
// ECS port / SG name / SG port / SG ISA number, kept in the registry (WINDAS\ECS_PORT ...).
// Cancel with ECS port "NON", SG "QD-801_232" and SG port "NON" unlocks expert mode.
// UNSURE: member and global names are ours.

#if !defined(AFX_CONFIGDLG_H__WINDAS__INCLUDED_)
#define AFX_CONFIGDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "Service.h"		// CGlobals, hasp(), g_bExpert, HASP check words, brushes
#include "WINDASDoc.h"		// CWINDASDoc::ReopenEcsPort

// Globals defined in ConfigDlg.cpp (layouts/globals.h; .bss in reverse definition order)
extern CString	g_sgNames[15];			// 0x45f888  "VG-819" .. "VG-802_PCI", "END"
extern CString	g_sgPortNames[10];		// 0x45f860  "NON", "COM1".."COM5", "END"
extern CString	g_sgIsaNames[10];		// 0x45f838  "NON", "ISA1", "Default", "ISA3", "ISA4", "END"
extern CString	g_ecsPortNames[10];		// 0x45f810  "NON", "COM1".."COM5", "END"
extern int		g_nEcsPort;				// 0x45f80c  registry values
extern int		g_nSgName;				// 0x45f808
extern int		g_nSgPort;				// 0x45f804
extern int		g_nSgIsaNo;				// 0x45f800
extern int		g_nEcsPortSel;			// 0x45f7fc  current combo selections
extern int		g_nSgNameSel;			// 0x45f7f8
extern int		g_nSgPortSel;			// 0x45f7f4
extern int		g_nSgIsaNoSel;			// 0x45f7f0

// The HASP check words g_nHaspKeyCheck..g_nHaspViewCheck and the dialog brushes g_pBrush56c..580
// are Service.cpp's (integration.md group B): Service.h.

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog

class CConfigDlg : public CDialog
{
// Construction
public:
	CConfigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CConfigDlg)
	enum { IDD = IDD_CONFIG };
	/*0x060*/ CComboBox	m_cbSgName;
	/*0x0a0*/ CComboBox	m_cbSgPort;
	/*0x0e0*/ CComboBox	m_cbSgIsaNo;
	/*0x120*/ CComboBox	m_cbEcsPort;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CConfigDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CConfigDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeEcsPort();
	afx_msg void OnSelchangeSgName();
	afx_msg void OnSelchangeSgPort();
	afx_msg void OnSelchangeSgIsaNo();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONFIGDLG_H__WINDAS__INCLUDED_)
