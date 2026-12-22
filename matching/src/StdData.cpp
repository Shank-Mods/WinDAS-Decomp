// StdData.cpp : implementation of the CStdData class (*.std file holder)
//
// Matching source, TU #46 (0x43f9f0-0x43febf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "StdData.h"

/////////////////////////////////////////////////////////////////////////////
// CStdData

// Original: 0x43f9f0 43
CStdData::CStdData()
{
	m_pData = (STD_DATA*)malloc(sizeof(STD_DATA));
}

// Original: 0x43fa1b 36
CStdData::~CStdData()
{
	free(m_pData);
}

// Original: 0x43fa3f 28  (no callers)
void CStdData::SetBlockCount(int nCount)
{
	m_pData->nBlockCount = nCount;
}

// Original: 0x43fa5b 23
int CStdData::GetBlockCount()
{
	return m_pData->nBlockCount;
}

// Original: 0x43fa72 17
STD_DATA* CStdData::GetData()
{
	return m_pData;
}

// Original: 0x43fa83 22  (no callers)
char* CStdData::GetBusName()
{
	return m_pData->szBusName;
}

// Original: 0x43fa99 38  (no callers)
void CStdData::SetBusName(char* pszName)
{
	strcpy(m_pData->szBusName, pszName);
}

// Original: 0x43fabf 190  (no callers)
BOOL CStdData::SaveFile(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName)
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]
	// return-value temporary at [ebp-0x28]

	strPath = strName;
	bResult = file.Open(strPath, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite);
	if (bResult) {
		Write(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x43fb7d 150
int CStdData::Write(CFile* pFile)
{
	int nResult;							// [ebp-0x14]
	char szSep[5];						// [ebp-0x8]   UNSURE: size (5..8 give the same frame)
	char szTag[5];						// [ebp-0x10]  UNSURE: size

	nResult = 1;
	strcpy(szSep, "====");
	strcpy(szTag, "STD=");
	// header "====STD=========" (16 bytes)
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(szSep, 4);
	pFile->Write(szSep, 4);
	pFile->Write(m_pData, sizeof(STD_DATA));
	return nResult;
}

// Original: 0x43fc13 187
BOOL CStdData::Load(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName)
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]

	strPath = strName;
	bResult = file.Open(strPath, CFile::modeRead | CFile::shareDenyNone);
	if (bResult) {
		Read(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x43fcce 112
UINT CStdData::Read(CFile* pFile)
{
	char szHdr[5];						// [ebp-0x8]   UNSURE: size; the 16-byte header is read and ignored
	UINT nRead;							// [ebp-0xc]

	pFile->Read(szHdr, 4);
	pFile->Read(szHdr, 4);
	pFile->Read(szHdr, 4);
	pFile->Read(szHdr, 4);
	nRead = pFile->Read(m_pData, sizeof(STD_DATA));
	return nRead;
}

// Original: 0x43fd3e 334  (no callers)
void CStdData::SetDefaults()
{
	STD_SEQ seqPre;						// [ebp-0x22c]
	STD_SEQ seqPost;						// [ebp-0x8]
	int i;								// [ebp-0x230]
	STD_BLOCK defBlk;					// [ebp-0x224]

	seqPre.nReg = 0;
	seqPre.nValue = 0;
	seqPost.nReg = 0;
	seqPost.nValue = 0;
	for (i = 0; i < STD_MAX_SEQ; i++) {
		m_pData->seqA[i] = seqPre;
		m_pData->seqB[i] = seqPost;
	}

	sprintf(defBlk.szName, "TEST1");
	defBlk.byRows = 0;
	defBlk.byCount = 0;
	defBlk.nPreReg = 0;
	defBlk.nPostReg = 0;
	defBlk.byBlock = 0;
	for (i = 0; i < 0x100; i++) {
		defBlk.byIndex[i] = 0;
		defBlk.cFlag[i] = 0;
	}
	m_pData->block[0] = defBlk;
	m_pData->nBlockCount = 1;
}

// Original: 0x43fe90 46  CStdData::`scalar deleting destructor' (compiler-generated COMDAT, no source)
