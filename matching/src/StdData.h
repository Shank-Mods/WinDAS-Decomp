// StdData.h : interface of the CStdData class (the chassis "standard" file, *.std)
//
// Matching source for TU #46 (tu_map.md: 0x43f9f0-0x43febf, file name from the alphabetical
// order of the known names). Layout: layouts/data.h L_CStdData (size 8), L_StdBlock (0x404c),
// L_StdMpuBlock (0x21c), L_StdSeqEntry (8).
// vtable 0x452010: slot 0 = scalar deleting dtor (0x43fe90, COMDAT).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_STDDATA_H__WINDAS__INCLUDED_)
#define AFX_STDDATA_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define STD_MAX_SEQ		10
#define STD_MAX_BLOCK	30

// Register write sequence entry, 8 bytes (RunStdSequenceA/B 0x43e540 / 0x43e69b).
typedef struct tagSTD_SEQ {
	/*0x0*/ int nReg;				// 0 ends the list; register "Timer" = sleep nValue x 100 ms
	/*0x4*/ int nValue;
} STD_SEQ;

// MPU data block descriptor, 0x21c bytes.
typedef struct tagSTD_BLOCK {
	/*0x000*/ char  szName[20];		// e.g. "UMT"
	/*0x014*/ BYTE  byRows;			// UNSURE: 0 = one MPU_DATA page, >0 = MPU_MODE rows
	/*0x015*/ BYTE  byCount;		// registers in the block
	/*0x016*/ short nPreReg;		// UNSURE: read before the block is written
	/*0x018*/ short nPostReg;		// written with 0 after the block if nonzero
	/*0x01a*/ BYTE  byBlock;		// register block (handle high byte)
	/*0x01b*/ BYTE  byIndex[256];	// handle low byte per register
	/*0x11b*/ char  cFlag[257];		// -1 / -99 = not written from the model
} STD_BLOCK;

// The whole .std block, 0x404c bytes (written to / read from the file after a 16-byte header).
typedef struct tagSTD_DATA {
	/*0x0000*/ STD_SEQ   seqA[STD_MAX_SEQ];
	/*0x0050*/ STD_SEQ   seqB[STD_MAX_SEQ];
	/*0x00a0*/ int       nBlockCount;
	/*0x00a4*/ STD_BLOCK block[STD_MAX_BLOCK];
	/*0x3fec*/ char      szBusName[0x60];	// .bus / .ec2 file name
} STD_DATA;

class CStdData
{
// Construction
public:
	CStdData();

// Operations
public:
	void SetBlockCount(int nCount);
	int GetBlockCount();
	STD_DATA* GetData();
	char* GetBusName();
	void SetBusName(char* pszName);
	BOOL SaveFile(CString strName);
	int Write(CFile* pFile);
	BOOL Load(CString strName);
	UINT Read(CFile* pFile);
	void SetDefaults();

// Implementation
public:
	virtual ~CStdData();		// vtable slot 0 (0x43fe90 = ??_G, emitted as a COMDAT)

protected:
	/*0x004*/ STD_DATA* m_pData;
};

#endif // !defined(AFX_STDDATA_H__WINDAS__INCLUDED_)
