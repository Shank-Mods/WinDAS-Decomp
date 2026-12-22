// ExpertDlg.h : header file for the CExpertDlg dialog (expert tools, IDD 143)
//
// Matching source for TU #17 (tu_map.md: 0x40ec80-0x410b5f). Layout: layouts/dlgdata.h L_CExpertDlg
// (size 0x320). vtable 0x4509a8: slot 1 = scalar deleting dtor 0x4109f0 (COMDAT), 12 GetMessageMap,
// 17 GetEventSinkMap, 35 DoDataExchange, 49 OnInitDialog, 51 OnOK. The destructor is implicit
// (COMDAT 0x410a20).
// Viewer / Down timing / Release Ver / Timing Edit (per-mode table of the 5 timing registers
// SYNC, Hp, Vp, HFRE, VFRE in a FlexGrid, edited and written back).
// UNSURE: member, method and global names are ours (tu_map.csv where it has them).

#if !defined(AFX_EXPERTDLG_H__WINDAS__INCLUDED_)
#define AFX_EXPERTDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "Service.h"			// CGlobals, g_pEcs, g_chsBlock, g_chsItems
#include "msflexgrid.h"

// Globals defined in ExpertDlg.cpp (.bss in reverse definition order)
extern int		g_nExpertMode;			// 0x45fb98  selected mode (grid row - 1), -1 = none
extern int		g_expertTable[5][30];	// 0x45f940  [register][mode]: SYNC, Hp, Vp, HFRE, VFRE
extern short	g_nGridKey;				// 0x45f93c  last key code / ascii
extern int		g_nGridCol;				// 0x45f938
extern int		g_nGridRow;				// 0x45f934
extern int		g_nSyncCount;			// 0x459b24  (.data, -1) counted by OnSync, never read

// g_nGroupCount / g_nUserModes: SaveDataDlg.h (their owner).

/////////////////////////////////////////////////////////////////////////////
// CExpertDlg dialog

class CExpertDlg : public CDialog
{
// Construction
public:
	CExpertDlg(CWnd* pParent = NULL);   // standard constructor
	void HideTimingEdit();
	void ShowTimingEdit();
	void ShowGrid();

// Dialog Data
	//{{AFX_DATA(CExpertDlg)
	enum { IDD = IDD_EXPERT };
	/*0x060*/ CStatic	m_stMode;
	/*0x0a0*/ CButton	m_btnWrite;
	/*0x0e0*/ CButton	m_btnVP;
	/*0x120*/ CButton	m_btnVMinus;
	/*0x160*/ CButton	m_btnVPlus;
	/*0x1a0*/ CButton	m_btnSync;
	/*0x1e0*/ CButton	m_btnHP;
	/*0x220*/ CButton	m_btnHMinus;
	/*0x260*/ CButton	m_btnHPlus;
	/*0x2a0*/ CButton	m_btnRead;
	/*0x2e0*/ CMSFlexGrid	m_grid;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CExpertDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CExpertDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnViewer();
	afx_msg void OnDownTiming();
	afx_msg void OnReleaseVer();
	afx_msg void OnTimingEdit();
	virtual void OnOK();
	afx_msg void OnClickGrid();
	afx_msg void OnRead();
	afx_msg void OnWrite();
	afx_msg void OnHPlus();
	afx_msg void OnHMinus();
	afx_msg void OnVPlus();
	afx_msg void OnVMinus();
	afx_msg void OnHPolarity();
	afx_msg void OnVPolarity();
	afx_msg void OnSync();
	afx_msg void OnKeyDownGrid(short FAR* KeyCode, short Shift);
	afx_msg void OnKeyPressGrid(short FAR* KeyAscii);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EXPERTDLG_H__WINDAS__INCLUDED_)
