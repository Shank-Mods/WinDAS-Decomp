// WINDAS.h : main header file for the WINDAS application
//
// Matching source for TU #51 (tu_map.md: 0x443d30-0x444c6f). Layout: layouts/app.h L_CWINDASApp
// (no members of its own), layouts/ui.h. vtable 0x452328 (slot 22 = InitInstance 0x443daa).

#if !defined(AFX_WINDAS_H__WINDAS__INCLUDED_)
#define AFX_WINDAS_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

// Globals defined in WINDAS.cpp
// UNSURE: owner TU of g_nAboutSwitchBits (.bss 0x4607a4, used only by CAboutDlg).
extern short g_nAboutSwitchBits;		// 0x4607a4 bit 0 / bit 1: hidden SW1 / SW2 areas right-clicked
// g_bExpert: Service.h.

/////////////////////////////////////////////////////////////////////////////
// CWINDASApp:
// See WINDAS.cpp for the implementation of this class
//

class CWINDASApp : public CWinApp
{
public:
	CWINDASApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWINDASApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CWINDASApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

extern CWINDASApp theApp;				// 0x4606e0

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDAS_H__WINDAS__INCLUDED_)
