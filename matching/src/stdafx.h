// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
// Matching-source pilot: this is the VC6 AppWizard (MFC, dynamic DLL) stdafx.h.
// UNSURE: the original's exact stdafx.h is unknown; the include list below is the AppWizard
// default for an MFC dialog/doc-view exe with ActiveX controls (MSFlexGrid is used). Header
// content does not change code bytes of these TUs unless it changes a declaration they use.

#if !defined(AFX_STDAFX_H__WINDAS__INCLUDED_)
#define AFX_STDAFX_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// ---- Modern-compiler shims (MSVC 14.x check builds only; VC6 skips this block) -------------
#if _MSC_VER > 1200
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501            // MFC 14 needs at least XP headers
#endif
#define NO_WARN_MBCS_MFC_DEPRECATION    // MBCS MFC still builds, but warns by default
#define _CRT_SECURE_NO_WARNINGS         // strcpy / _itoa as in 2002
#pragma warning(disable: 4996)          // deprecated CRT names
#endif
// ---------------------------------------------------------------------------------------------

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__WINDAS__INCLUDED_)
