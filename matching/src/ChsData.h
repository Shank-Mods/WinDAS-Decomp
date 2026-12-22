// ChsData.h : interface of the CChsData class (the chassis file, *.chs)
//
// Matching source for TU #3 (tu_map.md: 0x404950-0x4050bf). Layout: layouts/data.h
// L_CChsData (size 8), L_ChsBlock (0x974), L_ChsTimingTable (0x118), L_ChsFailure (0x82),
// L_ChsRegList (0x2c). vtable 0x44f6bc: slot 0 = scalar deleting dtor (0x405090, COMDAT).
// The sub-records are structs (not plain arrays) because SetDefaults assigns them whole
// (rep movsd struct copies from stack locals).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_CHSDATA_H__WINDAS__INCLUDED_)
#define AFX_CHSDATA_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Timing / slider table, 0x118 bytes (chs+0x14 and chs+0x85c).
typedef struct tagCHS_TIMING {
	/*0x000*/ short nCount;
	/*0x002*/ short nHandle[30];
	/*0x03e*/ short nValue[30];		// UNSURE: meaning
	/*0x07a*/ BYTE  byFlag[30];		// UNSURE: meaning (zero everywhere)
	/*0x098*/ short nHandle2[30];	// UNSURE: meaning
	/*0x0d4*/ short nPresetReg[5];
	/*0x0de*/ short nReserved;		// UNSURE
	/*0x0e0*/ short nRegA[10];		// UNSURE
	/*0x0f4*/ short nRegB[10];		// UNSURE
	/*0x108*/ int   nReserved2[4];	// UNSURE
} CHS_TIMING;

// Well-known register handles, 0x8c bytes (chs+0x12c).
typedef struct tagCHS_ITEMS {
	/*0x00*/ short nReg[70];
} CHS_ITEMS;

// 0xcc bytes at chs+0x1ec.  UNSURE: meaning of both members
typedef struct tagCHS_MISC {
	/*0x00*/ int   nCount;
	/*0x04*/ short nReg[100];
} CHS_MISC;

// Failure status register with its bit names, 0x82 bytes (chs+0x2b8, x5).
typedef struct tagCHS_FAILURE {
	/*0x00*/ short nReg;			// 0 ends the list
	/*0x02*/ char  szBit[8][16];
} CHS_FAILURE;

// Slider register pairs, 0xcc bytes (chs+0x544).
typedef struct tagCHS_SLIDER {
	/*0x00*/ int   nCount;
	/*0x04*/ short nRegA[50];
	/*0x68*/ short nRegB[50];
} CHS_SLIDER;

// Enter/exit service register list, 0x2c bytes (chs+0x610 / +0x63c).
typedef struct tagCHS_REGLIST {
	/*0x00*/ int   nReserved;		// UNSURE: zero everywhere
	/*0x04*/ short nReg[10];		// 0-terminated; "Timer" = sleep value x 100 ms
	/*0x18*/ short nValue[10];
} CHS_REGLIST;

// The whole .chs block, 0x974 bytes (the file holds the first 0x85c).
typedef struct tagCHS_DATA {
	/*0x000*/ char        szStdName[16];	// e.g. "CR1.std"
	/*0x010*/ short       nVersion;			// UNSURE: 1 everywhere
	/*0x014*/ CHS_TIMING  timing;
	/*0x12c*/ CHS_ITEMS   items;
	/*0x1b8*/ BYTE        byMenu[5][10];	// 1 = enabled
	/*0x1ec*/ CHS_MISC    misc;
	/*0x2b8*/ CHS_FAILURE failure[5];
	/*0x544*/ CHS_SLIDER  slider;
	/*0x610*/ CHS_REGLIST enterService;
	/*0x63c*/ CHS_REGLIST exitService;
	/*0x668*/ char        szName[16];		// e.g. "CR1"
	/*0x678*/ short       nSgWait;			// SG settle time x 100 ms
	/*0x67a*/ BYTE        byReserved[0x1a2];	// UNSURE: zero in SetDefaults, never read
	/*0x81c*/ short       nThunkReg[30];
	/*0x858*/ BYTE        byMaint[4];
	/*0x85c*/ CHS_TIMING  timingDefault;	// beyond the file; never read
} CHS_DATA;

class CChsData
{
// Construction
public:
	CChsData();

// Operations
public:
	CHS_DATA* GetData();
	void SetDefaults();
	BOOL Load(CString strName);
	UINT Read(CFile* pFile);
	BOOL Save(CString strName);
	int Write(CFile* pFile);
	void WaitSgSettle();

// Implementation
public:
	virtual ~CChsData();		// vtable slot 0 (0x405090 = ??_G, emitted as a COMDAT)

protected:
	/*0x004*/ CHS_DATA* m_pData;
};

#endif // !defined(AFX_CHSDATA_H__WINDAS__INCLUDED_)
