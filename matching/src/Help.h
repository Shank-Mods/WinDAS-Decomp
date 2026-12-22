// Help.h : interface of the CHelpTextFile class (dashlp.txt / catshlp.txt)
//
// Matching source for TU #22 (tu_map.md: 0x4192f0-0x41996f, file name a guess).
// Layout: layouts/app.h L_VtableOnly (size 4); a member of CMainFrame at +0xc4.
// vtable 0x451060: slot 0 = scalar deleting dtor (0x4197e0, COMDAT).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_HELP_H__WINDAS__INCLUDED_)
#define AFX_HELP_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define HELP_KIND_DAS	1		// dashlp.txt; anything else = catshlp.txt

// Help text record, 0x96 bytes.
typedef struct tagHELP_REC {
	/*0x00*/ short nKind;			// 0x15 = Factory Preset help (OnFactPreset 0x41cf98)
	/*0x02*/ char  szModel[20];
	/*0x16*/ char  szText[128];
} HELP_REC;

class CHelpTextFile
{
// Construction
public:
	CHelpTextFile();

// Operations
public:
	void Read(HELP_REC* pRec, short nCount, short nKind);
	short GetCount(short nKind);

// Implementation
public:
	virtual ~CHelpTextFile();		// vtable slot 0 (0x4197e0 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_HELP_H__WINDAS__INCLUDED_)
