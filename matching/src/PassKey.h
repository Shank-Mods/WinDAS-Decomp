// PassKey.h : interface of the CServiceKey class (srvkey.key finder)
//
// Matching source for TU #35 (tu_map.md: 0x42a140-0x42a4df, file name a guess; it must sort
// between msflexgrid and PasswordDlg). Layout: layouts/app.h L_VtableOnly (size 4).
// vtable 0x451a98: slot 0 = scalar deleting dtor (0x42a4b0, COMDAT).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_PASSKEY_H__WINDAS__INCLUDED_)
#define AFX_PASSKEY_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Chassis.h"		// CNibbleCodec (declaration only; see there)

class CServiceKey
{
// Construction
public:
	CServiceKey();

// Operations
public:
	short FindKeyFile(char* pKey);

// Implementation
public:
	virtual ~CServiceKey();		// vtable slot 0 (0x42a4b0 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_PASSKEY_H__WINDAS__INCLUDED_)
