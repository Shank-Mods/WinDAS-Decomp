// ControlSgDlg.h : interface of the CControlSgDlg class (Cont_SG dialog: timing list + pattern radios, IDD 139)
//
// Matching source for TU #8 (tu_map.md: 0x406f60-0x4087bf). File name from tu_map.csv (a guess).
// Layout: layouts/dlgpreset.h L_CControlSgDlg (size 0x160, CDialog base 0x60 in MFC 4.2).
// vtable 0x44fb58 (vtables_ordered.md): 1 scalar deleting dtor (0x408560, COMDAT), 12 GetMessageMap,
// 35 DoDataExchange, 38 PreTranslateMessage, 49 OnInitDialog, 51 OnOK.
// Message map 0x44f910 (msgmaps_ordered.md, 23 entries): OnCtlColor, OnDblclkTiming (LBN_DBLCLK 1001),
// 12 pattern radios (1063..1074), 7 colour radios (1075..1081), Normal / Invert (1082, 1083).
// The radio IDs carry the names src/ui/resource.h generated for them (from other dialogs' controls
// with the same numbers); the captions are in the comments.
// UNSURE: member and method names (tu_map.csv / NAMES.md); only decorated names depend on them.

#if !defined(AFX_CONTROLSGDLG_H__WINDAS__INCLUDED_)
#define AFX_CONTROLSGDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FactPresetDlg.h"		// shared globals (g_nCurTiming, brushes), CGlobals, CSgModeGuard, resource.h
#include "SgCtrl.h"				// CSgCtrl, SG_PATTERN, g_jobState, g_jobColorState (SgCtrl.cpp)

/////////////////////////////////////////////////////////////////////////////
// CControlSgDlg dialog

class CControlSgDlg : public CDialog
{
// Construction
public:
	CControlSgDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CControlSgDlg)
	enum { IDD = IDD_CONTROL_SG };
	/*0x060*/ CButton	m_btnOk;			// IDOK
	/*0x0a0*/ CStatic	m_stModel;			// IDC_STATIC_1051: model name
	/*0x0e0*/ CStatic	m_stSigNo;			// IDC_STATIC_1029: selected timing number
	/*0x120*/ CListBox	m_listTiming;		// IDC_COMBOBOX_1001 (a list box here)
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CControlSgDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	void ShowTimingName(int nIndex);
	virtual ~CControlSgDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CControlSgDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkTiming();
	afx_msg void OnPatternCrosshatch();
	afx_msg void OnPatternMeme();
	afx_msg void OnPatternGrayscale();
	afx_msg void OnPatternWhite();
	afx_msg void OnPatternUser1();
	afx_msg void OnPatternChecker();
	afx_msg void OnPattern4x3Hatch();
	afx_msg void OnPattern5x4Hatch();
	afx_msg void OnPatternSmallHatch();
	afx_msg void OnPatternGray30Ire();
	afx_msg void OnPatternBlack();
	afx_msg void OnPattern6PctWhite();
	afx_msg void OnColorRgb();
	afx_msg void OnColorR();
	afx_msg void OnColorG();
	afx_msg void OnColorB();
	afx_msg void OnColorRB();
	afx_msg void OnColorRG();
	afx_msg void OnColorBG();
	afx_msg void OnNormal();
	afx_msg void OnInvert();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

// ControlSgDlg.cpp global (.data 0x45f908, initial 0): &g_sgPatternState, set by the ctor through
// CSgCtrl::SgGetPatternState.
extern SG_PATTERN* g_pSgPattern;
// 0x45f8f8: PRE timing name saved by CSgModeGuard::EnterSgMode (SgMode.cpp). UNSURE: owner TU.
extern char g_savedTimingName[16];

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTROLSGDLG_H__WINDAS__INCLUDED_)
