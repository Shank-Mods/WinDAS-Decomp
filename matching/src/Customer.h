// Customer.h : interface of the CMdlSelCus class (mdlsel.cus lookup table)
//
// Matching source for TU #10 (tu_map.md: 0x40a020-0x40a62f, file name a guess). Same code as
// CMdlSelCya (Chassis.h) with another file name, messages and record size.
// vtable 0x450258: slot 0 = scalar deleting dtor (0x40a600, COMDAT). No data members.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_CUSTOMER_H__WINDAS__INCLUDED_)
#define AFX_CUSTOMER_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Chassis.h"		// LOOKUP_REC, CNibbleCodec

// mdlsel.cus record, 0x16 bytes. The text (0x13 bytes) is nibble-swapped on disk.
typedef struct tagCUSTOMER_REC {
	/*0x00*/ short nId;
	/*0x02*/ char  szText[20];
} CUSTOMER_REC;

class CMdlSelCus
{
// Construction
public:
	CMdlSelCus();

// Operations
public:
	short GetCount();
	short Read(CUSTOMER_REC* pRec, short nCount);
	short Write(CUSTOMER_REC* pRec, short nCount);

// Implementation
public:
	virtual ~CMdlSelCus();		// vtable slot 0 (0x40a600 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_CUSTOMER_H__WINDAS__INCLUDED_)
