// MiconVer.h : interface of the CMdlSelMai class (mdlsel.mai lookup table)
//
// Matching source for TU #29 (tu_map.md: 0x422350-0x42295f, file name a guess). Same code as
// CMdlSelCya (Chassis.h) with another file name, messages.
// vtable 0x45179c: slot 0 = scalar deleting dtor (0x422930, COMDAT). No data members.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_MICONVER_H__WINDAS__INCLUDED_)
#define AFX_MICONVER_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Chassis.h"		// LOOKUP_REC, CNibbleCodec

class CMdlSelMai
{
// Construction
public:
	CMdlSelMai();

// Operations
public:
	short GetCount();
	short Read(LOOKUP_REC* pRec, short nCount);
	short Write(LOOKUP_REC* pRec, short nCount);

// Implementation
public:
	virtual ~CMdlSelMai();		// vtable slot 0 (0x422930 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_MICONVER_H__WINDAS__INCLUDED_)
