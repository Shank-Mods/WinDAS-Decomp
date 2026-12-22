// ContSgPatternDlg.h : interface of the CContSgPatternDlg class (Cont_SG pattern buttons, IDD 102)
//
// Matching source for TU #9 (0x4087c0-0x40a01f). File name from tu_map.csv (a guess).
// Layout: layouts/dlgpreset.h L_CContSgPatternDlg (size 0x7e0): 30 CButtons from this+0x60.
// vtable 0x450180: 1 scalar deleting dtor (0x409d90, COMDAT), 12 GetMessageMap, 35 DoDataExchange,
// 49 OnInitDialog. No destructor is declared: ~CContSgPatternDlg (0x409dc0) is a COMDAT, i.e.
// compiler-generated.
// Message map 0x44fe90: 30 ON_BN_CLICKED entries, sorted by handler name (ClassWizard order:
// OnPatn1, OnPatn10..19, OnPatn2, ...). The handlers are in the same order in the code.
// The button with ID 129 has the resource.h name IDC_BUTTON_129 (IDR_WINDASTYPE has the same number).
// UNSURE: member names (m_btnPatnN after the button caption "PatnN").

#if !defined(AFX_CONTSGPATTERNDLG_H__WINDAS__INCLUDED_)
#define AFX_CONTSGPATTERNDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FactPresetDlg.h"		// g_chsThunkRegs, g_pEcs (via Service.h), CGlobals, resource.h

/////////////////////////////////////////////////////////////////////////////
// CContSgPatternDlg dialog

class CContSgPatternDlg : public CDialog
{
// Construction
public:
	CContSgPatternDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CContSgPatternDlg)
	enum { IDD = IDD_CONT_SG_PATTERN };
	/*0x060*/ CButton	m_btnPatn4;		// IDC_PATN4
	/*0x0a0*/ CButton	m_btnPatn9;		// IDC_PATN9
	/*0x0e0*/ CButton	m_btnPatn8;		// IDC_PATN8
	/*0x120*/ CButton	m_btnPatn7;		// IDC_PATN7
	/*0x160*/ CButton	m_btnPatn6;		// IDC_PATN6
	/*0x1a0*/ CButton	m_btnPatn5;		// IDC_PATN5
	/*0x1e0*/ CButton	m_btnPatn30;		// IDC_PATN30
	/*0x220*/ CButton	m_btnPatn3;		// IDC_PATN3
	/*0x260*/ CButton	m_btnPatn29;		// IDC_PATN29
	/*0x2a0*/ CButton	m_btnPatn28;		// IDC_PATN28
	/*0x2e0*/ CButton	m_btnPatn27;		// IDC_PATN27
	/*0x320*/ CButton	m_btnPatn26;		// IDC_PATN26
	/*0x360*/ CButton	m_btnPatn25;		// IDC_PATN25
	/*0x3a0*/ CButton	m_btnPatn24;		// IDC_PATN24
	/*0x3e0*/ CButton	m_btnPatn23;		// IDC_PATN23
	/*0x420*/ CButton	m_btnPatn22;		// IDC_PATN22
	/*0x460*/ CButton	m_btnPatn21;		// IDC_PATN21
	/*0x4a0*/ CButton	m_btnPatn20;		// IDC_PATN20
	/*0x4e0*/ CButton	m_btnPatn2;		// IDC_PATN2
	/*0x520*/ CButton	m_btnPatn19;		// IDC_PATN19
	/*0x560*/ CButton	m_btnPatn18;		// IDC_PATN18
	/*0x5a0*/ CButton	m_btnPatn17;		// IDC_PATN17
	/*0x5e0*/ CButton	m_btnPatn16;		// IDC_PATN16
	/*0x620*/ CButton	m_btnPatn15;		// IDC_PATN15
	/*0x660*/ CButton	m_btnPatn14;		// IDC_PATN14
	/*0x6a0*/ CButton	m_btnPatn13;		// IDC_PATN13
	/*0x6e0*/ CButton	m_btnPatn12;		// IDC_PATN12
	/*0x720*/ CButton	m_btnPatn11;		// IDC_PATN11
	/*0x760*/ CButton	m_btnPatn10;		// IDC_PATN10
	/*0x7a0*/ CButton	m_btnPatn1;		// IDC_BUTTON_129
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CContSgPatternDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CContSgPatternDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPatn1();
	afx_msg void OnPatn10();
	afx_msg void OnPatn11();
	afx_msg void OnPatn12();
	afx_msg void OnPatn13();
	afx_msg void OnPatn14();
	afx_msg void OnPatn15();
	afx_msg void OnPatn16();
	afx_msg void OnPatn17();
	afx_msg void OnPatn18();
	afx_msg void OnPatn19();
	afx_msg void OnPatn2();
	afx_msg void OnPatn20();
	afx_msg void OnPatn21();
	afx_msg void OnPatn22();
	afx_msg void OnPatn23();
	afx_msg void OnPatn24();
	afx_msg void OnPatn25();
	afx_msg void OnPatn26();
	afx_msg void OnPatn27();
	afx_msg void OnPatn28();
	afx_msg void OnPatn29();
	afx_msg void OnPatn3();
	afx_msg void OnPatn30();
	afx_msg void OnPatn4();
	afx_msg void OnPatn5();
	afx_msg void OnPatn6();
	afx_msg void OnPatn7();
	afx_msg void OnPatn8();
	afx_msg void OnPatn9();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTSGPATTERNDLG_H__WINDAS__INCLUDED_)
