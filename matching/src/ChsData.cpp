// ChsData.cpp : implementation of the CChsData class (*.chs file holder)
//
// Matching source, TU #3 (0x404950-0x4050bf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "ChsData.h"

/////////////////////////////////////////////////////////////////////////////
// CChsData

// Original: 0x404950 43
CChsData::CChsData()
{
	m_pData = (CHS_DATA*)malloc(sizeof(CHS_DATA));
}

// Original: 0x40497b 36
CChsData::~CChsData()
{
	free(m_pData);
}

// Original: 0x40499f 17
CHS_DATA* CChsData::GetData()
{
	return m_pData;
}

// Original: 0x4049b0 1208  (called by Load before reading, so a short file leaves defaults)
void CChsData::SetDefaults()
{
	CHS_TIMING tm;					// [ebp-0x1e4]
	int i;								// [ebp-0x26c]
	CHS_ITEMS cItems;					// [ebp-0x3c8]
	short* pReg;						// [ebp-0x3cc]
	CHS_MISC miscData;						// [ebp-0xcc]
	CHS_FAILURE failure;				// [ebp-0x268]
	int j;								// [ebp-0x33c]
	CHS_SLIDER slider1;					// [ebp-0x338]
	CHS_REGLIST regSet;				// [ebp-0x3f8]

	tm.nCount = 2;
	for (i = 0; i < 30; i++) {
		tm.nHandle[i] = i + 0x201;
		tm.nValue[i] = i * 2 + 2;	// UNSURE: or (i + 1) * 2; both give lea r,[r+r+2]
		tm.byFlag[i] = 0;
		tm.nHandle2[i] = 0;
	}
	for (i = 0; i < 5; i++)
		tm.nPresetReg[i] = 0;
	tm.nReserved = 0;
	for (i = 0; i < 10; i++) {
		tm.nRegA[i] = 0;
		tm.nRegB[i] = 0;
	}
	tm.nReserved2[0] = 0;
	tm.nReserved2[1] = 0;
	tm.nReserved2[2] = 0;
	tm.nReserved2[3] = 0;

	pReg = cItems.nReg;
	for (i = 0; i < 70; i++) {
		*pReg = 0;
		pReg++;
	}

	miscData.nCount = 0;
	for (i = 0; i < 100; i++)
		miscData.nReg[i] = 0;

	failure.nReg = 0;
	for (i = 0; i < 8; i++)
		strcpy(failure.szBit[i], "");	// the bytes after each NUL stay uninitialised

	slider1.nCount = 0;
	for (i = 0; i < 50; i++) {
		slider1.nRegA[i] = 0;
		slider1.nRegB[i] = 0;
	}

	regSet.nReserved = 0;
	for (i = 0; i < 10; i++) {
		regSet.nReg[i] = 0;
		regSet.nValue[i] = 0;
	}

	m_pData->nVersion = 1;
	m_pData->timing = tm;
	m_pData->items = cItems;
	m_pData->timingDefault = tm;
	for (i = 0; i < 5; i++) {
		for (j = 0; j < 10; j++)
			m_pData->byMenu[i][j] = 1;
	}
	m_pData->misc = miscData;
	for (i = 0; i < 5; i++)
		m_pData->failure[i] = failure;
	m_pData->slider = slider1;
	m_pData->enterService = regSet;
	m_pData->exitService = regSet;
	strcpy(m_pData->szName, "");
	m_pData->nSgWait = 0;
	for (i = 0; i < 0x1a2; i++)
		m_pData->byReserved[i] = 0;
}

// Original: 0x404e68 183
BOOL CChsData::Load(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName); never used
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]

	bResult = file.Open(strName, CFile::modeRead | CFile::shareDenyNone);
	if (bResult) {
		SetDefaults();
		Read(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x404f1f 44
UINT CChsData::Read(CFile* pFile)
{
	UINT nRead;							// [ebp-0x4]

	nRead = pFile->Read(m_pData, sizeof(CHS_DATA));	// asks for 0x974; files hold 0x85c
	return nRead;
}

// Original: 0x404f4b 178
BOOL CChsData::Save(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName); never used
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]

	bResult = file.Open(strName, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite);
	if (bResult) {
		Write(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x404ffd 41
int CChsData::Write(CFile* pFile)
{
	pFile->Write(m_pData, sizeof(CHS_DATA));	// writes all 0x974 bytes
	return 1;
}

// Original: 0x405026 104
void CChsData::WaitSgSettle()
{
	short i;							// [ebp-0x4]

	if (m_pData->nSgWait < 0 || m_pData->nSgWait > 0xff)
		return;
	for (i = 0; i < m_pData->nSgWait; i++)
		Sleep(100);
}

// Original: 0x405090 46  CChsData::`scalar deleting destructor' (compiler-generated COMDAT, no source)
