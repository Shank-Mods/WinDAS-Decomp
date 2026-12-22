// ModelSelDisp.h : interface of the CModelDisplayTable class (model list for CModelSelDlg)
//
// Matching source for TU #32 (tu_map.md: 0x4258a0-0x425f6f, file name a guess).
// Layout: layouts/app.h L_VtableOnly (size 4); rows layouts/data.h L_ModelDisplayRow (0xaa).
// vtable 0x45193c: slot 0 = scalar deleting dtor (0x425f40, COMDAT).
// One static instance lives in ModelSelDlg.cpp (TU #30, $E functions 0x422a16..0x422a46).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_MODELSELDISP_H__WINDAS__INCLUDED_)
#define AFX_MODELSELDISP_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Chassis.h"
#include "ComType.h"
#include "Customer.h"
#include "MiconVer.h"
#include "ModelSelDb.h"

// Display row, 0xaa bytes: a model record with its ids resolved to the lookup texts.
typedef struct tagMODEL_ROW {
	/*0x00*/ char szName[20];
	/*0x14*/ char szChassis[10];	// mdlsel.cya text
	/*0x1e*/ char szMdlFile[10];
	/*0x28*/ char szCatsProc[10];
	/*0x32*/ char szCustomer[20];	// mdlsel.cus text
	/*0x46*/ char szComType[10];	// mdlsel.cmm text
	/*0x50*/ char szVersion[10];	// mdlsel.mai text
	/*0x5a*/ char szDesc[0x50];		// strncpy 0x27 (not terminated by the copy; calloc'd)
} MODEL_ROW;

class CModelDisplayTable
{
// Construction
public:
	CModelDisplayTable();

// Operations
public:
	void FreeTable(MODEL_ROW* pRow);
	short BuildTable(MODEL_ROW** ppRow, short nKind);

// Implementation
public:
	virtual ~CModelDisplayTable();		// vtable slot 0 (0x425f40 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_MODELSELDISP_H__WINDAS__INCLUDED_)
