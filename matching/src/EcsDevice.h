// EcsDevice.h : interface of the CEcsBus class (register tables + register cache)
//
// Matching source for TU #14 (tu_map.md: 0x40bea0-0x40d92f, file name a guess: "EcsDevice.cpp").
// NAMES.md also calls this class "CEcsDevice" (same vtable). Layout: layouts/ecs.h L_CEcsBus
// (size 0x85c), L_EcsGroup (0x20), L_EcsBlock (0x10), L_EcsReg (0x24).
// vtable 0x45069c: slot 0 = scalar deleting dtor (0x40d900, COMDAT).
// Byte fields read with movsx in the original are 'char', those read with
// "mov r32,dword; and r32,0xff" or "xor r,r; mov r8,byte" are 'BYTE'.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_ECSDEVICE_H__WINDAS__INCLUDED_)
#define AFX_ECSDEVICE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EcsFormat.h"

#define ECS_MAX_REG		4000
#define ECS_MAX_GROUP	100
#define ECS_MAX_BLOCK	0x100
#define ECS_MAX_AUX		0x100

// GRP= record, 0x20 bytes
typedef struct tagECS_GROUP {
	/*0x00*/ char szName[16];
	/*0x10*/ int  nArgBSource;		// compared with a register index in ReadRegDirectH
	/*0x14*/ char cFlags;			// 0x04 = 16-bit value
	/*0x15*/ char cTimeout;			// 6 = slow command (20 s port timeout)
	/*0x16*/ char cArgB;			// arg B for Transact
	/*0x17*/ char cReserved;
	/*0x18*/ int  nMax;
	/*0x1c*/ int  nMin;
} ECS_GROUP;

// R_B= record, 0x10 bytes
typedef struct tagECS_BLOCK {
	/*0x00*/ BYTE byCount;			// registers in the block
	/*0x01*/ char szName[15];
} ECS_BLOCK;

// REG= record, 0x24 bytes
typedef struct tagECS_REG {
	/*0x00*/ char szName[16];
	/*0x10*/ char cWCmd;			// write command id
	/*0x11*/ BYTE byWArgA;
	/*0x12*/ char cWPos;			// value position in the data buffer
	/*0x13*/ char cRCmd;			// read command id
	/*0x14*/ BYTE byRArgA;
	/*0x15*/ char cRPos;
	/*0x16*/ char cR2Cmd;			// second read triple (ReadRegDirect)
	/*0x17*/ BYTE byR2ArgA;
	/*0x18*/ char cR2Pos;
	/*0x19*/ char cGroup;			// GRP index, 0 = no-op register
	/*0x1a*/ char cShift;
	/*0x1b*/ char cReserved;
	/*0x1c*/ int  nMask;			// 0 or 0xffff = whole value
	/*0x20*/ int  nValue;			// cached raw value
} ECS_REG;

// Fourth table, 0x24-byte records; only Set/Get/GetPtr touch it.
// UNSURE: real element type unknown (could be ECS_REG); only its size (9 dwords) is known.
typedef struct tagECS_AUX {
	DWORD dwData[9];
} ECS_AUX;

class CEcsBus : public CEcsPort
{
// Construction
public:
	CEcsBus(int nPort);
	CEcsBus();

// Operations
public:
	void ClearCache();
	int WriteRegRaw(int nReg, int nArgB, int nValue, int nFlags);
	int ReadRegRaw(int nReg, int nArgB, int* pValue, int nFlags);
	int ReadRegDirect(int nReg, int nArgB, int* pValue, int nFlags);
	void SetReg(int nIndex, ECS_REG reg);
	ECS_REG GetReg(int nIndex);
	ECS_REG* GetRegPtr(int nIndex);
	void SetGroup(int nIndex, ECS_GROUP group);
	ECS_GROUP GetGroup(int nIndex);
	void SetBlock(int nIndex, ECS_BLOCK block);
	ECS_BLOCK GetBlock(int nIndex);
	ECS_BLOCK* GetBlockPtr(int nIndex);
	void SetAux(int nIndex, ECS_AUX aux);
	ECS_AUX GetAux(int nIndex);
	ECS_AUX* GetAuxPtr(int nIndex);
	void SetRegCount(int nCount);
	int GetRegCount();
	void SetGroupCount(int nCount);
	int GetGroupCount();
	void SetBlockCount(int nCount);
	int GetBlockCount();
	void SetAuxCount(int nCount);
	int GetAuxCount();
	void BuildBlockIndex();
	int GetBlockStart(int nBlock);
	int LoadTables(CFile* pFile);
	int SaveTables(CFile* pFile);
	void SetFileName(CString strName);
	BOOL SaveFile(CString strName);
	BOOL LoadFile(CString strName);
	int ClampToRange(int nReg, int* pValue);
	char* GetRegName(int nCode);
	ECS_REG* GetRegPtrByCode(int nBlock, int nIndex);
	short GetRegMax(int nCode);
	short GetRegMin(int nCode);

// Implementation
public:
	virtual ~CEcsBus();

protected:
	/*0x218*/ int m_nRegCount;
	/*0x21c*/ int m_nGroupCount;
	/*0x220*/ int m_nBlockCount;
	/*0x224*/ int m_nAuxCount;
	/*0x228*/ BYTE m_byDataBuf[0x100];		// write data / read reply
	/*0x328*/ BYTE m_byShadowBuf[0x100];	// copy of the last read reply
	/*0x428*/ int m_nPendCmd;				// last write triple
	/*0x42c*/ int m_nPendArgA;
	/*0x430*/ int m_nPendArgB;
	/*0x434*/ int m_nPendNone;				// 0 after a write, -1 after ClearCache
	/*0x438*/ int m_nFlags;					// flags of the last op; bit 0 clear = write staged
	/*0x43c*/ int m_nLastRdCmd;				// last read triple
	/*0x440*/ int m_nLastRdArgA;
	/*0x444*/ int m_nLastRdArgB;
	/*0x448*/ ECS_REG* m_pRegs;
	/*0x44c*/ ECS_GROUP* m_pGroups;
	/*0x450*/ ECS_BLOCK* m_pBlocks;
	/*0x454*/ ECS_AUX* m_pAux;
	/*0x458*/ int m_nBlockStart[0x100];
	/*0x858*/ CString m_strPath;
};

#endif // !defined(AFX_ECSDEVICE_H__WINDAS__INCLUDED_)
