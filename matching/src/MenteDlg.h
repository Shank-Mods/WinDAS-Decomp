// MenteDlg.h : header file for the CMaintenanceDlg dialog ("Maintenance", IDD 134)
//
// Matching source for TU #26 (tu_map.md: 0x420510-0x4215af). Layout: layouts/dlgdata.h
// L_CMaintenanceDlg (size 0x1e0). vtable 0x4516c0: 1 scalar deleting dtor 0x421580 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 38 PreTranslateMessage, 49 OnInitDialog, 51 OnOK.
// UNSURE: member names.

#if !defined(AFX_MENTEDLG_H__WINDAS__INCLUDED_)
#define AFX_MENTEDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Globals defined in MenteDlg.cpp (.data, initialised to 0)
extern CBrush*	g_pMenteBrush7c;		// 0x45fe7c
extern CBrush*	g_pMenteBrush78;		// 0x45fe78
extern CBrush*	g_pMenteBrush74;		// 0x45fe74
extern CBrush*	g_pMenteBrush70;		// 0x45fe70
extern CBrush*	g_pMenteBrush6c;		// 0x45fe6c
extern CBrush*	g_pMenteBrush68;		// 0x45fe68
extern int		g_nPowerState;			// 0x45fe64
extern int		g_nAgingState;			// 0x45fe60

// g_bEcsLinkFailed, g_pMdl: Service.h.

/////////////////////////////////////////////////////////////////////////////
// CMaintenanceDlg dialog

class CMaintenanceDlg : public CDialog
{
// Construction
public:
	CMaintenanceDlg(CWnd* pParent = NULL);   // standard constructor
	~CMaintenanceDlg();

// Dialog Data
	//{{AFX_DATA(CMaintenanceDlg)
	enum { IDD = IDD_MAINTENANCE };
	/*0x060*/ CStatic	m_stWarning;
	/*0x0a0*/ CStatic	m_stFactoryId;
	/*0x0e0*/ CStatic	m_stMonitorId;
	/*0x120*/ CButton	m_btnAging;
	/*0x160*/ CButton	m_btnDegauss;
	/*0x1a0*/ CButton	m_btnPower;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMaintenanceDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMaintenanceDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDegauss();
	afx_msg void OnPower();
	afx_msg void OnAging();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MENTEDLG_H__WINDAS__INCLUDED_)
