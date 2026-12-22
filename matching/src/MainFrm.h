// MainFrm.h : interface of the CMainFrame class
//
// Matching source for TU #23 (tu_map.md: 0x41cb00-0x41dbbf). Layout: layouts/ui.h L_CMainFrame
// (size 0x1ec). vtable 0x451440 (25 PreCreateWindow); message map 0x4511f8 (23 entries).
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__WINDAS__INCLUDED_)
#define AFX_MAINFRM_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Help.h"

// g_nHaspFrameCheck (0x460588, also read by CConfigDlg::OnInitDialog 0x406327) lies in Service.cpp's
// .bss block (integration.md 3.3) and is declared in Service.h now.

class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:
	/*0x0c0*/ HELP_REC*		m_pHelpRecs;	// dashlp.txt records (calloc), NULL when there are none
	/*0x0c4*/ CHelpTextFile	m_helpFile;
	/*0x0c8*/ short			m_nHelpCount;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();

protected:  // control bar embedded members
	/*0x0cc*/ CStatusBar  m_wndStatusBar;	// never created
	/*0x14c*/ CToolBar    m_wndToolBar;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnModelSel();
	afx_msg void OnConfig();
	afx_msg void OnFactPreset();
	afx_msg void OnContSg();
	afx_msg void OnFailure();
	afx_msg void OnMaintenance();
	afx_msg void OnProcedure();
	afx_msg void OnTouchUp();
	afx_msg void OnLoadData();
	afx_msg void OnSaveData();
	afx_msg void OnViewer();
	afx_msg void OnMpu();
	afx_msg void OnExpert();
	afx_msg void OnUpdateExpert(CCmdUI* pCmdUI);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnDcnv();
	afx_msg void OnUpdateDcnv(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFailure(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFactPreset(CCmdUI* pCmdUI);
	afx_msg void OnUpdateMaintenance(CCmdUI* pCmdUI);
	afx_msg void OnUmtInit();
	afx_msg void OnUpdateUmtInit(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__WINDAS__INCLUDED_)
