// ComType.h : interface of the CMdlSelCmm class (mdlsel.cmm lookup table)
//
// Matching source for TU #6 (tu_map.md: 0x405530-0x405b3f, file name a guess). Same code as
// CMdlSelCya (Chassis.h) with another file name, messages.
// vtable 0x44f6c8: slot 0 = scalar deleting dtor (0x405b10, COMDAT). No data members.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_COMTYPE_H__WINDAS__INCLUDED_)
#define AFX_COMTYPE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Chassis.h"		// LOOKUP_REC, CNibbleCodec

class CMdlSelCmm
{
// Construction
public:
	CMdlSelCmm();

// Operations
public:
	short GetCount();
	short Read(LOOKUP_REC* pRec, short nCount);
	short Write(LOOKUP_REC* pRec, short nCount);

// Implementation
public:
	virtual ~CMdlSelCmm();		// vtable slot 0 (0x405b10 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_COMTYPE_H__WINDAS__INCLUDED_)
