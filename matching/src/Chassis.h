// Chassis.h : interface of the CMdlSelCya class (mdlsel.cya, chassis-family lookup table)
//
// Matching source for TU #2 (tu_map.md: 0x404330-0x40494f, file name a guess).
// Layout: layouts/app.h L_VtableOnly (size 4). vtable 0x44f6b8: slot 0 = scalar deleting dtor
// (0x404910, COMDAT). The class has no data members; GetCount/Read/Write are thiscall members
// that never touch 'this'.
// The same class is repeated for mdlsel.cmm (ComType.cpp), mdlsel.cus (Customer.cpp) and
// mdlsel.mai (MiconVer.cpp); those headers include this one for LOOKUP_REC and CNibbleCodec.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_CHASSIS_H__WINDAS__INCLUDED_)
#define AFX_CHASSIS_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// mdlsel.cya / .cmm / .mai record, 0x0c bytes. The text is nibble-swapped on disk.
typedef struct tagLOOKUP_REC {
	/*0x0*/ short nId;
	/*0x2*/ char  szText[10];
} LOOKUP_REC;

#include "Codec.h"		// CNibbleCodec (TU #4, 0x4050c0-0x4052df)

class CMdlSelCya
{
// Construction
public:
	CMdlSelCya();

// Operations
public:
	short GetCount();
	short Read(LOOKUP_REC* pRec, short nCount);
	short Write(LOOKUP_REC* pRec, short nCount);

// Implementation
public:
	virtual ~CMdlSelCya();		// vtable slot 0 (0x404910 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_CHASSIS_H__WINDAS__INCLUDED_)
