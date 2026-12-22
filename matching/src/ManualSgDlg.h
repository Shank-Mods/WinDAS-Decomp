// ManualSgDlg.h : header file for the CManualSgDlg dialog ("Manual SG" information grid, IDD 141)
//
// Matching source for TU #25 (tu_map.md: 0x41dbc0-0x41ea6f). Layout: layouts/dlgpreset.h
// L_CManualSgDlg (size 0xa0). vtable 0x451560: slot 1 = scalar deleting dtor 0x41ea40 (COMDAT),
// 12 GetMessageMap (map 0x451540, no entries), 35 DoDataExchange, 49 OnInitDialog.
// No destructor is declared: the implicit one is the COMDAT 0x415370, which the linker kept from
// FactPresetDlg.obj (the first object that instantiates it).
// UNSURE: names are ours.

#if !defined(AFX_MANUALSGDLG_H__WINDAS__INCLUDED_)
#define AFX_MANUALSGDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Globals defined in ManualSgDlg.cpp (also used by CStepDlg::ExecStep 0x4302e2)
extern CString	g_manualSgLabels[29][3];	// 0x45fc40 {label, value, unit} per grid row
extern short	g_bManualSgInfo;			// 0x45fc3c 1 = show the "Information" row
extern CString	g_manualSgText[5];			// 0x45fc28 [0] = information text

//{{AFX_INCLUDES()
#include "msflexgrid.h"
//}}AFX_INCLUDES

/////////////////////////////////////////////////////////////////////////////
// CManualSgDlg dialog

class CManualSgDlg : public CDialog
{
// Construction
public:
	CManualSgDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CManualSgDlg)
	enum { IDD = IDD_MANUAL_SG };
	/*0x060*/ CMSFlexGrid	m_grid;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CManualSgDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CManualSgDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MANUALSGDLG_H__WINDAS__INCLUDED_)
