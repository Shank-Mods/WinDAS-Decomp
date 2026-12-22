// MdlData.h : interface of the CMdlData class (the model file, *.mdl)
//
// Matching source for TU #26 (tu_map.md: 0x41ea70-0x42050f). Layout: layouts/data.h
// L_CMdlData (size 8), L_MdlBlock (0x8c00), L_MdlTiming (0x50), L_MdlMpuMode (0x710);
// current-timing record layouts/sg.h L_SgModelTiming (0x60 of the 0x74 bytes at +0xfb8).
// vtable 0x45163c: slot 0 = scalar deleting dtor (0x4204e0, COMDAT).
// The sub-records are structs because Clear assigns them whole (rep movsd from stack locals).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_MDLDATA_H__WINDAS__INCLUDED_)
#define AFX_MDLDATA_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MDL_MAX_PRE		30
#define MDL_MAX_ADJ		20
#define MDL_MAX_AVPRE	10
#define MDL_MAX_MPUDATA	20
#define MDL_MAX_MPUMODE	10
#define MDL_TIMING_ADJ	100		// timing id: 1..99 = PRE, 101..199 = ADJ
#define MDL_TIMING_DEF	201		// timing id: the model's default PRE timing

// Timing record (PRE_PARA / ADJ_PARA / AVPRE_PARA), 0x50 bytes.
typedef struct tagMDL_TIMING {
	/*0x00*/ char  szName[16];		// e.g. "VGA_60Hz"
	/*0x10*/ float fDotClock;		// MHz
	/*0x14*/ float fHFreq;			// kHz
	/*0x18*/ float fVFreq;			// Hz
	/*0x1c*/ BYTE  byPad[4];		// never set
	/*0x20*/ short nH[6];			// total, blank, front porch, sync, back porch, active
	/*0x2c*/ short nV[6];
	/*0x38*/ char  cSyncType;		// 0 = separate, 2 = composite, 3 = sync on green
	/*0x39*/ char  cFlag1;			// UNSURE: H sync polarity
	/*0x3a*/ char  cFlag2;			// UNSURE: V sync polarity
	/*0x3b*/ char  cFlag3;			// UNSURE: interlace
	/*0x3c*/ char  szSize[8];		// e.g. "388*291"
	/*0x44*/ short nProgram;		// UNSURE: SG timing program number
	/*0x46*/ BYTE  byTail[10];
} MDL_TIMING;

// One MPU_DATA page: register defaults by register index, 0x200 bytes.
typedef struct tagMDL_MPUDATA {
	/*0x000*/ short nValue[256];
} MDL_MPUDATA;

// MPU_MODE block, 0x710 bytes.
typedef struct tagMDL_MPUMODE {
	/*0x000*/ int   nHead;			// UNSURE
	/*0x004*/ short nGrid[30][30];
	/*0x70c*/ char  szTail[4];		// "PREP" after Clear (the NUL lands past the struct)
} MDL_MPUMODE;

// Current timing (runtime only), 0x74 bytes at +0xfb8; read by SgLoadTimingFromModel 0x43e95b.
typedef struct tagMDL_CURTIMING {
	/*0x00*/ char  szName[16];
	/*0x10*/ char  szResolution[16];	// "%4d x %-4d"
	/*0x20*/ short nTimingNo;
	/*0x22*/ short nPad;
	/*0x24*/ float fValue[9];		// dot clock, H freq (Hz), H total..H active (us), V freq
	/*0x48*/ short nV[12];			// V total..V active, sync on green/separate/composite, flags
	/*0x60*/ BYTE  byExtra[0x14];	// UNSURE: never used
} MDL_CURTIMING;

// The whole .mdl block, 0x8c00 bytes.
typedef struct tagMDL_DATA {
	/*0x0000*/ char          szChsName[16];		// e.g. "CR1.chs"
	/*0x0010*/ short         nPre;
	/*0x0012*/ short         nAdj;
	/*0x0014*/ short         nDefaultPre;		// 1-based PRE index for timing id 201
	/*0x0016*/ short         nReserved;			// UNSURE: read/written, never used
	/*0x0018*/ MDL_TIMING    pre[MDL_MAX_PRE];
	/*0x0978*/ MDL_TIMING    adj[MDL_MAX_ADJ];
	/*0x0fb8*/ MDL_CURTIMING cur;
	/*0x102c*/ int           nMpuData;
	/*0x1030*/ int           nMpuMode;
	/*0x1034*/ MDL_MPUDATA   mpuData[MDL_MAX_MPUDATA];
	/*0x3834*/ MDL_MPUMODE   mpuMode[MDL_MAX_MPUMODE];
	/*0x7ed4*/ int           nPrc;
	/*0x7ed8*/ char          szPrc[30][16];		// .prc base names
	/*0x80b8*/ int           nTup;
	/*0x80bc*/ char          szTup[5][16];		// touch-up .prc names
	/*0x810c*/ BYTE          byTupExtra[0x74];	// UNSURE
	/*0x8180*/ short         nSpA[15][6];		// UNSURE: SPECIAL tables
	/*0x8234*/ short         nSpB[5][10];
	/*0x8298*/ short         nSpC[5][10];
	/*0x82fc*/ short         nSpD[5][15][10];
	/*0x88d8*/ short         nAvPre;
	/*0x88dc*/ MDL_TIMING    avPre[MDL_MAX_AVPRE];
	/*0x8bfc*/ short         nUmtNo;			// 1-based MPU_MODE block for UMT Init
} MDL_DATA;

class CMdlData
{
// Construction
public:
	CMdlData();

// Operations
public:
	MDL_DATA* GetData();
	void Clear();
	BOOL Load(CString strName);
	int Read(CFile* pFile);
	BOOL SaveFile(CString strName);
	int Write(CFile* pFile);

	int SelectTiming(short nTimingNo);

// Implementation
public:
	virtual ~CMdlData();		// vtable slot 0 (0x4204e0 = ??_G, emitted as a COMDAT)

protected:
	/*0x004*/ MDL_DATA* m_pData;
};

#endif // !defined(AFX_MDLDATA_H__WINDAS__INCLUDED_)
