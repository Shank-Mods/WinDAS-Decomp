// ModelSelDb.h : interface of the CModelDb class (model database mdlsel.sel / mdlsel.ins)
//
// Matching source for TU #31 (tu_map.md: 0x424730-0x42589f, file name a guess).
// Layout: layouts/app.h L_VtableOnly (size 4); records layouts/data.h L_ModelRecord (0x80).
// vtable 0x451938: slot 0 = scalar deleting dtor (0x425870, COMDAT).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_MODELSELDB_H__WINDAS__INCLUDED_)
#define AFX_MODELSELDB_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "PassKey.h"		// CServiceKey (+ CNibbleCodec via Chassis.h)

#define MODELDB_MASTER	1	// Write(): 1 = mdlsel.sel, else mdlsel.ins

// Model database record, 0x80 bytes. The four strings are nibble-swapped on disk.
typedef struct tagMODEL_REC {
	/*0x00*/ char  szName[20];		// product name, e.g. "CPD-G520"
	/*0x14*/ short nCya;			// -> mdlsel.cya
	/*0x16*/ char  szMdlFile[10];	// .mdl base name
	/*0x20*/ char  szCatsProc[10];
	/*0x2a*/ short nCus;			// -> mdlsel.cus
	/*0x2c*/ short nComType;		// -> mdlsel.cmm (1 = ECS, 2 = ECS2)
	/*0x2e*/ short nMai;			// -> mdlsel.mai
	/*0x30*/ char  szDesc[0x50];
} MODEL_REC;

class CModelDb
{
// Construction
public:
	CModelDb();

// Operations
public:
	short GetCount(short nKind);
	short Read(MODEL_REC* pRec, short nCount, short nKind);
	short Write(MODEL_REC* pRec, short nCount, short nKind);

// Implementation
public:
	virtual ~CModelDb();		// vtable slot 0 (0x425870 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_MODELSELDB_H__WINDAS__INCLUDED_)
