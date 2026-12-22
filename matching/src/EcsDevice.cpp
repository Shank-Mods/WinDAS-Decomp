// EcsDevice.cpp : implementation of the CEcsBus class (register tables + register cache)
//
// Matching source, TU #14 (0x40bea0-0x40d92f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.

#include "stdafx.h"
#include "EcsDevice.h"

/////////////////////////////////////////////////////////////////////////////
// CEcsBus

// Original: 0x40bea0 270
CEcsBus::CEcsBus(int nPort) : CEcsPort(nPort)
{
	ClearCache();
	m_pRegs = (ECS_REG*)calloc(ECS_MAX_REG, sizeof(ECS_REG));
	m_pGroups = (ECS_GROUP*)calloc(ECS_MAX_GROUP, sizeof(ECS_GROUP));
	m_pBlocks = (ECS_BLOCK*)calloc(ECS_MAX_BLOCK, sizeof(ECS_BLOCK));
	m_pAux = (ECS_AUX*)calloc(ECS_MAX_AUX, sizeof(ECS_AUX));
	m_nRegCount = 1;
	m_nGroupCount = 1;
	m_nBlockCount = 1;
	m_nAuxCount = 1;
	m_nBlockStart[0] = 0;
}

// Original: 0x40bfae 252  (no ClearCache() here, unlike the other ctor)
CEcsBus::CEcsBus()
{
	m_pRegs = (ECS_REG*)calloc(ECS_MAX_REG, sizeof(ECS_REG));
	m_pGroups = (ECS_GROUP*)calloc(ECS_MAX_GROUP, sizeof(ECS_GROUP));
	m_pBlocks = (ECS_BLOCK*)calloc(ECS_MAX_BLOCK, sizeof(ECS_BLOCK));
	m_pAux = (ECS_AUX*)calloc(ECS_MAX_AUX, sizeof(ECS_AUX));
	m_nRegCount = 1;
	m_nGroupCount = 1;
	m_nBlockCount = 1;
	m_nAuxCount = 1;
	m_nBlockStart[0] = 0;
}

// Original: 0x40c0aa 163
CEcsBus::~CEcsBus()
{
	free(m_pRegs);
	free(m_pGroups);
	free(m_pBlocks);
	free(m_pAux);
}

// Original: 0x40c14d 115
void CEcsBus::ClearCache()
{
	m_nPendCmd = -1;
	m_nPendArgA = -1;
	m_nPendArgB = -1;
	m_nPendNone = -1;
	m_nFlags = -1;
	m_nLastRdCmd = -1;
	m_nLastRdArgA = -1;
	m_nLastRdArgB = -1;
}

// Original: 0x40c1c0 1143
int CEcsBus::WriteRegRaw(int nReg, int nArgB, int nValue, int nFlags)
{
	ECS_REG reg;						// [ebp-0xe4]
	int nRetTmp;							// [ebp-0xec]
	BYTE byReply1[0x20];					// [ebp-0xc0]  UNSURE: size (slot is 0x20 bytes)
	ECS_COMMAND nCmd;					// [ebp-0x9c]
	int nOld3;							// [ebp-0xa0]  value read back before a masked write
	int nMask0;							// [ebp-0xe8]
	char pos1;							// [ebp-0xf0]  index into m_byDataBuf
	char tmpShadowPos;					// [ebp-0x4]   index into m_byShadowBuf
	// temporaries: GetReg [ebp-0x114], GetCommand [ebp-0x1ac], GetReg [ebp-0x1d0], GetGroup [ebp-0x1f0]

	reg = GetReg(nReg);

	// flush a staged write of another command first
	if ((m_nFlags & 1) == 0) {
		if (m_nPendCmd != reg.cWCmd || m_nPendArgA != reg.byWArgA || m_nPendArgB != nArgB) {
			if (m_nPendNone == 0) {
				nRetTmp = Transact(m_nPendCmd, m_nPendArgA, m_nPendArgB, m_byDataBuf, byReply1);
				if (nRetTmp != ECS_OK)
					return nRetTmp;
				m_nFlags |= 1;
			}
		}
	}

	nCmd = GetCommand(reg.cWCmd);
	nOld3 = -1;
	nRetTmp = ECS_OK;
	if (nCmd.nMode == 1)
		nRetTmp = ReadRegRaw(nReg, nArgB, &nOld3, nFlags);
	if (nRetTmp == ECS_OK) {
		if (reg.nMask == 0 || reg.nMask == 0xffff) {
			nMask0 = 0xffff;
		} else {
			if (nOld3 == -1)
				nRetTmp = ReadRegRaw(nReg, nArgB, &nOld3, nFlags);
			reg = GetReg(nReg);
			nMask0 = reg.nMask << reg.cShift;
			nValue = (reg.nValue & ~nMask0) + ((nValue << reg.cShift) & nMask0);
		}
	}
	if (nRetTmp == ECS_OK) {
		pos1 = reg.cWPos;
		tmpShadowPos = reg.cRPos;
		if (GetGroup(reg.cGroup).cFlags & 0x04) {	// 16-bit value: high byte first
			if (nCmd.nMode == 0) {
				m_byDataBuf[0] = (nValue >> 8) & 0xff;
				m_byShadowBuf[0] = (nValue >> 8) & 0xff;
				nRetTmp = Transact(reg.cWCmd, reg.byWArgA, nArgB, m_byDataBuf, byReply1);
				reg.byWArgA++;
				tmpShadowPos++;
			} else {
				m_byDataBuf[pos1] = (nValue >> 8) & 0xff;
				m_byShadowBuf[tmpShadowPos] = (nValue >> 8) & 0xff;
				pos1++;
				tmpShadowPos++;
			}
		}
	}
	if (nRetTmp == ECS_OK)
		m_byDataBuf[pos1] = nValue & 0xff;
	m_byShadowBuf[tmpShadowPos] = nValue & 0xff;
	if (nFlags & 1)
		nRetTmp = Transact(reg.cWCmd, reg.byWArgA, nArgB, m_byDataBuf, byReply1);
	if (nRetTmp != ECS_OK) {
		m_nFlags = -1;
	} else {
		m_nPendCmd = reg.cWCmd;
		m_nPendArgA = reg.byWArgA;
		m_nPendArgB = nArgB;
		m_nPendNone = 0;
		m_nFlags = nFlags;
	}
	return nRetTmp;
}

// Original: 0x40c637 1111
int CEcsBus::ReadRegRaw(int nReg, int nArgB, int* pValue, int nFlags)
{
	ECS_REG reg;						// [ebp-0x1c8]
	int nResult;							// [ebp-0x1d0]
	BYTE byBuf[0x100];					// [ebp-0x19c]
	int nValue;							// [ebp-0x1a0]
	ECS_COMMAND cmd0;					// [ebp-0x9c]
	int nLowIdx;							// [ebp-0x4]
	int i;								// [ebp-0x1a4]
	int nMask0;							// [ebp-0x1cc]
	// temporaries: GetReg [ebp-0x1f4], GetCommand [ebp-0x28c], GetGroup [ebp-0x2ac], GetGroup [ebp-0x2cc]

	reg = GetReg(nReg);

	// flush a staged write first
	if ((m_nFlags & 1) == 0) {
		if (m_nPendCmd != reg.cWCmd || m_nPendArgA != reg.byWArgA || m_nPendArgB != nArgB) {
			if (m_nPendNone == 0) {
				nResult = Transact(m_nPendCmd, m_nPendArgA, m_nPendArgB, m_byDataBuf, byBuf);
				if (nResult != ECS_OK)
					return nResult;
				m_nFlags |= 1;
			}
		}
	}

	if ((nFlags & 1) || m_nLastRdCmd != reg.cRCmd || m_nLastRdArgA != reg.byRArgA || m_nLastRdArgB != nArgB) {
		nResult = Transact(reg.cRCmd, reg.byRArgA, nArgB, byBuf, m_byDataBuf);
		nValue = m_byDataBuf[reg.cRPos];
		cmd0 = GetCommand(reg.cRCmd);
		if (GetGroup(reg.cGroup).cFlags & 0x04) {
			if (cmd0.nMode == 0) {
				nResult = Transact(reg.cRCmd, reg.byRArgA + 1, nArgB, byBuf, m_byDataBuf);
				nLowIdx = m_byDataBuf[reg.cRPos];
				nValue = (nValue << 8) + nLowIdx;
				// "This case has not been considered.\nReturning the value by calculation is not done either."
				AfxMessageBox("\x82\xb1\x82\xcc\x83\x50\x81\x5b\x83\x58\x82\xcd\x8c\x9f\x93\xa2\x82\xb5\x82\xc4\x82\xa2\x82\xc8\x82\xa2"
					"\n"
					"\x8c\x76\x8e\x5a\x82\xc5\x92\x6c\x95\xd4\x82\xb7\x82\xcc\x82\xe0\x8f\x6f\x97\x88\x82\xc4\x82\xa2\x82\xc8\x82\xa2");
			} else {
				nValue = (nValue << 8) + m_byDataBuf[reg.cRPos + 1];
			}
		}
		for (i = 0; i < 0x100; i++)
			m_byShadowBuf[i] = m_byDataBuf[i];
	} else {
		// same read triple as last time: answer from the shadow buffer
		nValue = m_byShadowBuf[reg.cRPos];
		if (GetGroup(reg.cGroup).cFlags & 0x04)
			nValue = (nValue << 8) + m_byShadowBuf[reg.cRPos + 1];
		nResult = ECS_OK;
	}

	reg.nValue = nValue;
	SetReg(nReg, reg);
	if (reg.nMask == 0)
		nMask0 = 0xffff;
	else
		nMask0 = reg.nMask;
	*pValue = (nValue >> reg.cShift) & nMask0;

	if (nResult != ECS_OK) {
		m_nFlags = -1;
	} else {
		m_nLastRdCmd = reg.cRCmd;
		m_nLastRdArgA = reg.byRArgA;
		m_nLastRdArgB = nArgB;
		m_nFlags = nFlags;
	}
	return nResult;
}

// Original: 0x40ca8e 763
int CEcsBus::ReadRegDirect(int nReg, int nArgB, int* pValue, int nFlags)
{
	ECS_REG reg;						// [ebp-0x1c0]
	int nResult;							// [ebp-0x1c8]
	BYTE byBuf[0x100];					// [ebp-0x198]
	int nValue;							// [ebp-0x19c]
	ECS_COMMAND cmd0;					// [ebp-0x98]
	int nMask0;							// [ebp-0x1c4]
	// temporaries: GetReg [ebp-0x1ec], GetCommand [ebp-0x284], GetGroup [ebp-0x2a4]

	reg = GetReg(nReg);

	if ((m_nFlags & 1) == 0) {
		if (m_nPendCmd != reg.cWCmd || m_nPendArgA != reg.byWArgA || m_nPendArgB != nArgB) {
			if (m_nPendNone == 0) {
				nResult = Transact(m_nPendCmd, m_nPendArgA, m_nPendArgB, m_byDataBuf, byBuf);
				if (nResult != ECS_OK)
					return nResult;
				m_nFlags |= 1;
			}
		}
	}

	// UNSURE: compares against the *write* triple (m_nPend*), not m_nLastRd* - as in the original
	if ((nFlags & 1) || m_nPendCmd != reg.cR2Cmd || m_nPendArgA != reg.byR2ArgA || m_nPendArgB != nArgB)
		nResult = Transact(reg.cR2Cmd, reg.byR2ArgA, nArgB, byBuf, m_byDataBuf);
	nValue = m_byDataBuf[reg.cR2Pos];
	cmd0 = GetCommand(reg.cR2Cmd);
	if (GetGroup(reg.cGroup).cFlags & 0x04) {
		if (cmd0.nMode == 0) {
			nResult = Transact(reg.cR2Cmd, reg.byR2ArgA + 1, nArgB, byBuf, m_byDataBuf);
			nValue += m_byDataBuf[reg.cRPos] << 8;	// UNSURE: cRPos (not cR2Pos), as in the original
		} else {
			nValue = (nValue << 8) + m_byDataBuf[reg.cRPos];
		}
	}
	reg.nValue = nValue;				// local copy only (no SetReg here)
	if (reg.nMask == 0)
		nMask0 = 0xffff;
	else
		nMask0 = reg.nMask;
	*pValue = (nValue >> reg.cShift) & nMask0;
	return nResult;
}

// Original: 0x40cd89 44
void CEcsBus::SetReg(int nIndex, ECS_REG reg)
{
	m_pRegs[nIndex] = reg;
}

// Original: 0x40cdb5 47
ECS_REG CEcsBus::GetReg(int nIndex)
{
	return m_pRegs[nIndex];
}

// Original: 0x40cde4 30
ECS_REG* CEcsBus::GetRegPtr(int nIndex)
{
	return &m_pRegs[nIndex];
}

// Original: 0x40ce02 44
void CEcsBus::SetGroup(int nIndex, ECS_GROUP group)
{
	m_pGroups[nIndex] = group;
}

// Original: 0x40ce2e 47
ECS_GROUP CEcsBus::GetGroup(int nIndex)
{
	return m_pGroups[nIndex];
}

// Original: 0x40ce5d 53
void CEcsBus::SetBlock(int nIndex, ECS_BLOCK block)
{
	m_pBlocks[nIndex] = block;
}

// Original: 0x40ce92 58
ECS_BLOCK CEcsBus::GetBlock(int nIndex)
{
	return m_pBlocks[nIndex];
}

// Original: 0x40cecc 30
ECS_BLOCK* CEcsBus::GetBlockPtr(int nIndex)
{
	return &m_pBlocks[nIndex];
}

// Original: 0x40ceea 44
void CEcsBus::SetAux(int nIndex, ECS_AUX aux)
{
	m_pAux[nIndex] = aux;
}

// Original: 0x40cf16 47
ECS_AUX CEcsBus::GetAux(int nIndex)
{
	return m_pAux[nIndex];
}

// Original: 0x40cf45 30
ECS_AUX* CEcsBus::GetAuxPtr(int nIndex)
{
	return &m_pAux[nIndex];
}

// Original: 0x40cf63 25
void CEcsBus::SetRegCount(int nCount)
{
	m_nRegCount = nCount;
}

// Original: 0x40cf7c 20
int CEcsBus::GetRegCount()
{
	return m_nRegCount;
}

// Original: 0x40cf90 25
void CEcsBus::SetGroupCount(int nCount)
{
	m_nGroupCount = nCount;
}

// Original: 0x40cfa9 20
int CEcsBus::GetGroupCount()
{
	return m_nGroupCount;
}

// Original: 0x40cfbd 25
void CEcsBus::SetBlockCount(int nCount)
{
	m_nBlockCount = nCount;
}

// Original: 0x40cfd6 20
int CEcsBus::GetBlockCount()
{
	return m_nBlockCount;
}

// Original: 0x40cfea 25
void CEcsBus::SetAuxCount(int nCount)
{
	m_nAuxCount = nCount;
}

// Original: 0x40d003 20
int CEcsBus::GetAuxCount()
{
	return m_nAuxCount;
}

// Original: 0x40d017 103
void CEcsBus::BuildBlockIndex()
{
	int nStart2;							// [ebp-0x4]
	int i;								// [ebp-0xc]
	ECS_BLOCK* pBlock;					// [ebp-0x8]
	int nCount;							// [ebp-0x10]

	nStart2 = 0;
	for (i = 0; i < GetBlockCount(); i++) {
		m_nBlockStart[i] = nStart2;
		pBlock = GetBlockPtr(i);
		nCount = pBlock->byCount;
		nStart2 += nCount;
	}
}

// Original: 0x40d07e 26
int CEcsBus::GetBlockStart(int nBlock)
{
	return m_nBlockStart[nBlock];
}

// Original: 0x40d098 516
int CEcsBus::LoadTables(CFile* pFile)
{
	int nRead1;							// [ebp-0x10]
	int i;								// [ebp-0xc]
	char szBuf[5];						// [ebp-0x8]  UNSURE: size 5..8

	LoadCommands(pFile);

	pFile->Read(szBuf, 4);				// "===="
	pFile->Read(szBuf, 4);				// "GRP="
	nRead1 = pFile->Read(&m_nGroupCount, 4);
	pFile->Read(szBuf, 4);				// "===="
	for (i = 0; i < m_nGroupCount; i++) {
		nRead1 = pFile->Read(&m_pGroups[i], sizeof(ECS_GROUP));
		if (nRead1 != sizeof(ECS_GROUP)) {
			nRead1 = 0;
			break;
		}
	}

	pFile->Read(szBuf, 4);
	pFile->Read(szBuf, 4);				// "R_B="
	nRead1 = pFile->Read(&m_nBlockCount, 4);
	pFile->Read(szBuf, 4);
	for (i = 0; i < m_nBlockCount; i++) {
		nRead1 = pFile->Read(&m_pBlocks[i], sizeof(ECS_BLOCK));
		if (nRead1 != sizeof(ECS_BLOCK)) {
			nRead1 = 0;
			break;
		}
	}

	pFile->Read(szBuf, 4);
	pFile->Read(szBuf, 4);				// "REG="
	nRead1 = pFile->Read(&m_nRegCount, 4);
	pFile->Read(szBuf, 4);
	for (i = 0; i < m_nRegCount; i++) {
		nRead1 = pFile->Read(&m_pRegs[i], sizeof(ECS_REG));
		if (nRead1 != sizeof(ECS_REG)) {
			nRead1 = 0;
			break;
		}
	}

	BuildBlockIndex();
	return nRead1;
}

// Original: 0x40d29c 521
int CEcsBus::SaveTables(CFile* pFile)
{
	BOOL rtn;							// [ebp-0x18]
	char szSep[5];						// [ebp-0x8]   UNSURE: size 5..8
	char szTag[5];						// [ebp-0x14]  UNSURE: size 5..8
	int i;								// [ebp-0xc]

	rtn = TRUE;
	strcpy(szSep, "====");
	SaveCommands(pFile);

	strcpy(szTag, "GRP=");
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(&m_nGroupCount, 4);
	pFile->Write(szSep, 4);
	for (i = 0; i < m_nGroupCount; i++)
		pFile->Write(&m_pGroups[i], sizeof(ECS_GROUP));

	strcpy(szTag, "R_B=");
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(&m_nBlockCount, 4);
	pFile->Write(szSep, 4);
	for (i = 0; i < m_nBlockCount; i++)
		pFile->Write(&m_pBlocks[i], sizeof(ECS_BLOCK));

	strcpy(szTag, "REG=");
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(&m_nRegCount, 4);
	pFile->Write(szSep, 4);
	for (i = 0; i < m_nRegCount; i++)
		pFile->Write(&m_pRegs[i], sizeof(ECS_REG));

	return rtn;
}

// Original: 0x40d4a5 84
void CEcsBus::SetFileName(CString strName)
{
	m_strPath = strName;
}

// Original: 0x40d4f9 281  (no callers)
BOOL CEcsBus::SaveFile(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName)
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]

	strPath = m_strPath + "\\" + strName;
	bResult = file.Open(strPath, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite);
	if (bResult) {
		SaveTables(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x40d612 187
BOOL CEcsBus::LoadFile(CString strName)
{
	CString strPath;					// [ebp-0x10]
	CFile file;							// [ebp-0x24]
	BOOL bResult;							// [ebp-0x14]

	strPath = strName;
	bResult = file.Open(strPath, CFile::modeRead | CFile::shareDenyNone);
	if (bResult) {
		LoadTables(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x40d6cd 197  (no callers)
int CEcsBus::ClampToRange(int nReg, int* pValue)
{
	if (m_pGroups[m_pRegs[nReg].cGroup].nMax < *pValue) {
		*pValue = m_pGroups[m_pRegs[nReg].cGroup].nMax;
		return 2;
	}
	if (*pValue < m_pGroups[m_pRegs[nReg].cGroup].nMin) {
		*pValue = m_pGroups[m_pRegs[nReg].cGroup].nMin;
		return 0;
	}
	return 1;
}

// Original: 0x40d792 73
char* CEcsBus::GetRegName(int nCode)
{
	int nBlockWork;							// [ebp-0xc]
	int nIndex;							// [ebp-0x8]
	ECS_REG* pReg;						// [ebp-0x4]

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	pReg = GetRegPtr(nIndex);
	return pReg->szName;
}

// Original: 0x40d7db 59  (no callers)
ECS_REG* CEcsBus::GetRegPtrByCode(int nBlock, int nIndex)
{
	int nReg2;							// [ebp-0x8]
	ECS_REG* pReg;						// [ebp-0x4]

	nReg2 = GetBlockStart(nBlock) + (nIndex & 0xff);
	pReg = GetRegPtr(nReg2);
	return pReg;
}

// Original: 0x40d816 110
short CEcsBus::GetRegMax(int nCode)
{
	int nBlockWork;							// [ebp-0x2c]
	int nIndex;							// [ebp-0x28]
	ECS_REG* pReg;						// [ebp-0x24]
	ECS_GROUP group;					// [ebp-0x20]  (GetGroup temporary at [ebp-0x4c])

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	pReg = GetRegPtr(nIndex);
	group = GetGroup(pReg->cGroup);
	return group.nMax;
}

// Original: 0x40d884 110
short CEcsBus::GetRegMin(int nCode)
{
	int nBlockWork;							// [ebp-0x2c]
	int nIndex;							// [ebp-0x28]
	ECS_REG* pReg;						// [ebp-0x24]
	ECS_GROUP group;					// [ebp-0x20]

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	pReg = GetRegPtr(nIndex);
	group = GetGroup(pReg->cGroup);
	return group.nMin;
}

// Original: 0x40d900 46  CEcsBus::`scalar deleting destructor' (compiler-generated COMDAT, no source)
