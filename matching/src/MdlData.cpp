// MdlData.cpp : implementation of the CMdlData class (*.mdl file holder)
//
// Matching source, TU #26 (0x41ea70-0x42050f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "MdlData.h"

/////////////////////////////////////////////////////////////////////////////
// CMdlData

// Original: 0x41ea70 43
CMdlData::CMdlData()
{
	m_pData = (MDL_DATA*)malloc(sizeof(MDL_DATA));
}

// Original: 0x41ea9b 36
CMdlData::~CMdlData()
{
	free(m_pData);
}

// Original: 0x41eabf 17
MDL_DATA* CMdlData::GetData()
{
	return m_pData;
}

// Original: 0x41ead0 2607  (names.tsv: CModel::Clear)
void CMdlData::Clear()
{
	MDL_TIMING timing0;					// [ebp-0x250]
	int i;								// [ebp-0x964]
	MDL_MPUDATA mpuData1;				// [ebp-0x200]
	MDL_MPUMODE mpuMode;				// [ebp-0x960]
	int j;								// [ebp-0x968]

	strcpy(timing0.szName, "");
	timing0.fDotClock = 0;
	timing0.fHFreq = 0;
	timing0.nH[0] = 0;
	timing0.nH[1] = 0;
	timing0.nH[2] = 0;
	timing0.nH[3] = 0;
	timing0.nH[4] = 0;
	timing0.nH[5] = 0;
	timing0.fVFreq = 0;
	timing0.nV[0] = 0;
	timing0.nV[1] = 0;
	timing0.nV[2] = 0;
	timing0.nV[3] = 0;
	timing0.nV[4] = 0;
	timing0.nV[5] = 0;
	timing0.cSyncType = 0;
	timing0.cFlag1 = 0;
	timing0.cFlag2 = 0;
	timing0.cFlag3 = 0;
	strcpy(timing0.szSize, "111*222");
	timing0.nProgram = 0;
	for (i = 0; i < 10; i++)
		timing0.byTail[i] = 0;

	for (i = 0; i < 0x100; i++)
		mpuData1.nValue[i] = 0;

	mpuMode.nHead = 0;
	for (i = 0; i < 30; i++) {
		for (j = 0; j < 30; j++)
			mpuMode.nGrid[i][j] = 0;
	}
	strcpy(mpuMode.szTail, "PREP");		// 5 bytes into char[4]: the NUL lands in timing.szName[0]

	m_pData->nPre = 0;
	m_pData->nAdj = 0;
	m_pData->nDefaultPre = 0;
	m_pData->nAvPre = 0;
	for (i = 0; i < MDL_MAX_PRE; i++)
		m_pData->pre[i] = timing0;
	for (i = 0; i < MDL_MAX_ADJ; i++)
		m_pData->adj[i] = timing0;
	for (i = 0; i < MDL_MAX_AVPRE; i++)
		m_pData->avPre[i] = timing0;
	m_pData->nMpuData = 0;
	m_pData->nMpuMode = 0;
	for (i = 0; i < MDL_MAX_MPUDATA; i++)
		m_pData->mpuData[i] = mpuData1;
	for (i = 0; i < MDL_MAX_MPUMODE; i++)
		m_pData->mpuMode[i] = mpuMode;
	m_pData->nPrc = 0;
	for (i = 0; i < 30; i++)
		strcpy(m_pData->szPrc[i], "");
	m_pData->nTup = 0;
	for (i = 0; i < 5; i++)
		strcpy(m_pData->szTup[i], "");
	for (i = 0; i < 0x74; i++)
		m_pData->byTupExtra[i] = 0;
	for (i = 0; i < 15; i++) {
		m_pData->nSpA[i][0] = 0;
		m_pData->nSpA[i][1] = 0;
		m_pData->nSpA[i][2] = 0;
		m_pData->nSpA[i][3] = 0;
		m_pData->nSpA[i][4] = 0;
		m_pData->nSpA[i][5] = 0;
	}
	for (i = 0; i < 5; i++) {
		m_pData->nSpB[i][0] = 0;
		m_pData->nSpB[i][1] = 0;
		m_pData->nSpB[i][2] = 0;
		m_pData->nSpB[i][3] = 0;
		m_pData->nSpB[i][4] = 0;
		m_pData->nSpB[i][5] = 0;
		m_pData->nSpB[i][6] = 0;
		m_pData->nSpB[i][7] = 0;
		m_pData->nSpB[i][8] = 0;
		m_pData->nSpB[i][9] = 0;
	}
	for (i = 0; i < 5; i++) {
		m_pData->nSpC[i][0] = 0;
		m_pData->nSpC[i][1] = 0;
		m_pData->nSpC[i][2] = 0;
		m_pData->nSpC[i][3] = 0;
		m_pData->nSpC[i][4] = 0;
		m_pData->nSpC[i][5] = 0;
		m_pData->nSpC[i][6] = 0;
		m_pData->nSpC[i][7] = 0;
		m_pData->nSpC[i][8] = 0;
		m_pData->nSpC[i][9] = 0;
	}
	for (i = 0; i < 5; i++) {
		for (j = 0; j < 15; j++) {
			m_pData->nSpD[i][j][0] = 0;
			m_pData->nSpD[i][j][1] = 0;
			m_pData->nSpD[i][j][2] = 0;
			m_pData->nSpD[i][j][3] = 0;
			m_pData->nSpD[i][j][4] = 0;
			m_pData->nSpD[i][j][5] = 0;
			m_pData->nSpD[i][j][6] = 0;
			m_pData->nSpD[i][j][7] = 0;
			m_pData->nSpD[i][j][8] = 0;
			m_pData->nSpD[i][j][9] = 0;
		}
	}
}

// Original: 0x41f4ff 175
BOOL CMdlData::Load(CString strName)
{
	CString strPath;					// [ebp-0x10]  EH state 1 (state 0 = strName); never used
	CFile file;							// [ebp-0x24]  EH state 2
	BOOL bResult;							// [ebp-0x14]

	bResult = file.Open(strName, CFile::modeRead | CFile::shareDenyNone);
	if (bResult) {
		Read(&file);
		file.Close();
	}
	return bResult;
}

// Original: 0x41f5ae 1368  (names.tsv: CModel::Load(CFile*))
// Header "====MDL=========", the counts, then one 16-byte section tag before each section.
// The tags are read and not checked; only "MDL=" is.
int CMdlData::Read(CFile* pFile)
{
	int nResult;							// [ebp-0x30]
	char szSep[8];						// [ebp-0x1c]  UNSURE: size (5..8)
	char szTag[8];						// [ebp-0x28]  UNSURE: size (5..8)
	char szSec4[20];						// [ebp-0x14]  UNSURE: size (17..20)
	int i;								// [ebp-0x20]
	int j0;								// [ebp-0x2c]

	nResult = 1;
	Clear();
	pFile->Read(szSep, 4);
	pFile->Read(szTag, 4);
	pFile->Read(szSep, 4);
	pFile->Read(szSep, 4);
	if (strncmp(szTag, "MDL=", 4) != 0) {
		AfxMessageBox(" *.mdl data is wrong.\nPlease check file ");
		nResult = 0;
		return nResult;
	}
	pFile->Read(m_pData->szChsName, 16);
	pFile->Read(&m_pData->nPre, 2);
	pFile->Read(&m_pData->nAdj, 2);
	pFile->Read(&m_pData->nDefaultPre, 2);
	pFile->Read(&m_pData->nReserved, 2);
	pFile->Read(&m_pData->nMpuData, 4);
	pFile->Read(&m_pData->nMpuMode, 4);
	pFile->Read(&m_pData->nPrc, 4);
	pFile->Read(&m_pData->nTup, 4);
	pFile->Read(szSep, 4);
	pFile->Read(szSep, 4);
	pFile->Read(szSec4, 16);
	for (i = 0; i < m_pData->nPre; i++)
		pFile->Read(&m_pData->pre[i], sizeof(MDL_TIMING));
	pFile->Read(szSec4, 16);
	for (i = 0; i < m_pData->nAdj; i++)
		pFile->Read(&m_pData->adj[i], sizeof(MDL_TIMING));
	pFile->Read(szSec4, 16);
	for (i = 0; i < m_pData->nMpuData; i++)
		pFile->Read(&m_pData->mpuData[i], sizeof(MDL_MPUDATA));
	pFile->Read(szSec4, 16);
	for (i = 0; i < m_pData->nMpuMode; i++)
		pFile->Read(&m_pData->mpuMode[i], sizeof(MDL_MPUMODE));
	pFile->Read(szSec4, 16);
	pFile->Read(&m_pData->nPrc, 4);
	pFile->Read(m_pData->szPrc, sizeof(m_pData->szPrc));
	pFile->Read(szSec4, 16);
	pFile->Read(&m_pData->nTup, 4);
	pFile->Read(m_pData->szTup, sizeof(m_pData->szTup));
	pFile->Read(m_pData->byTupExtra, sizeof(m_pData->byTupExtra));
	pFile->Read(szSec4, 16);
	for (i = 0; i < 15; i++)
		pFile->Read(m_pData->nSpA[i], sizeof(m_pData->nSpA[i]));
	for (i = 0; i < 5; i++)
		pFile->Read(m_pData->nSpB[i], sizeof(m_pData->nSpB[i]));
	for (i = 0; i < 5; i++)
		pFile->Read(m_pData->nSpC[i], sizeof(m_pData->nSpC[i]));
	for (i = 0; i < 5; i++) {
		for (j0 = 0; j0 < 15; j0++)
			pFile->Read(m_pData->nSpD[i][j0], sizeof(m_pData->nSpD[i][j0]));
	}
	pFile->Read(szSec4, 16);
	pFile->Read(&m_pData->nAvPre, 2);
	for (i = 0; i < m_pData->nAvPre; i++)
		pFile->Read(&m_pData->avPre[i], sizeof(MDL_TIMING));
	pFile->Read(szSec4, 16);
	pFile->Read(&m_pData->nUmtNo, 2);
	return nResult;
}

// Original: 0x41fb06 178  (no callers)
BOOL CMdlData::SaveFile(CString strName)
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

// Original: 0x41fbb8 1496  (names.tsv: CMdlData::Save)
// "====UMT_NO====" is 15 bytes with its NUL: the tag write sends one stale byte of szSec.
int CMdlData::Write(CFile* pFile)
{
	int nResult;							// [ebp-0x30]  set, never read
	char szSep[8];						// [ebp-0x1c]  UNSURE: size
	char szTag[8];						// [ebp-0x28]  UNSURE: size
	char szSec4[20];						// [ebp-0x14]  UNSURE: size
	int i;								// [ebp-0x20]
	int j0;								// [ebp-0x2c]

	nResult = 1;
	strcpy(szSep, "====");
	strcpy(szTag, "MDL=");
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(szSep, 4);
	pFile->Write(szSep, 4);
	pFile->Write(m_pData->szChsName, 16);
	pFile->Write(&m_pData->nPre, 2);
	pFile->Write(&m_pData->nAdj, 2);
	pFile->Write(&m_pData->nDefaultPre, 2);
	pFile->Write(&m_pData->nReserved, 2);
	pFile->Write(&m_pData->nMpuData, 4);
	pFile->Write(&m_pData->nMpuMode, 4);
	pFile->Write(&m_pData->nPrc, 4);
	pFile->Write(&m_pData->nTup, 4);
	pFile->Write(szSep, 4);
	pFile->Write(szSep, 4);
	strcpy(szSec4, "====PRE_PARA====");
	pFile->Write(szSec4, 16);
	for (i = 0; i < m_pData->nPre; i++)
		pFile->Write(&m_pData->pre[i], sizeof(MDL_TIMING));
	strcpy(szSec4, "====ADJ_PARA====");
	pFile->Write(szSec4, 16);
	for (i = 0; i < m_pData->nAdj; i++)
		pFile->Write(&m_pData->adj[i], sizeof(MDL_TIMING));
	strcpy(szSec4, "====MPU_DATA====");
	pFile->Write(szSec4, 16);
	for (i = 0; i < m_pData->nMpuData; i++)
		pFile->Write(&m_pData->mpuData[i], sizeof(MDL_MPUDATA));
	strcpy(szSec4, "====MPU_MODE====");
	pFile->Write(szSec4, 16);
	for (i = 0; i < m_pData->nMpuMode; i++)
		pFile->Write(&m_pData->mpuMode[i], sizeof(MDL_MPUMODE));
	strcpy(szSec4, "====PRC_DATA====");
	pFile->Write(szSec4, 16);
	pFile->Write(&m_pData->nPrc, 4);
	pFile->Write(m_pData->szPrc, sizeof(m_pData->szPrc));
	strcpy(szSec4, "====TUP_DATA====");
	pFile->Write(szSec4, 16);
	pFile->Write(&m_pData->nTup, 4);
	pFile->Write(m_pData->szTup, sizeof(m_pData->szTup));
	pFile->Write(m_pData->byTupExtra, sizeof(m_pData->byTupExtra));
	strcpy(szSec4, "====SPECIAL ====");
	pFile->Write(szSec4, 16);
	for (i = 0; i < 15; i++)
		pFile->Write(m_pData->nSpA[i], sizeof(m_pData->nSpA[i]));
	for (i = 0; i < 5; i++)
		pFile->Write(m_pData->nSpB[i], sizeof(m_pData->nSpB[i]));
	for (i = 0; i < 5; i++)
		pFile->Write(m_pData->nSpC[i], sizeof(m_pData->nSpC[i]));
	for (i = 0; i < 5; i++) {
		for (j0 = 0; j0 < 15; j0++)
			pFile->Write(m_pData->nSpD[i][j0], sizeof(m_pData->nSpD[i][j0]));
	}
	strcpy(szSec4, "===AVPRE_PARA===");
	pFile->Write(szSec4, 16);
	pFile->Write(&m_pData->nAvPre, 2);
	for (i = 0; i < m_pData->nAvPre; i++)
		pFile->Write(&m_pData->avPre[i], sizeof(MDL_TIMING));
	strcpy(szSec4, "====UMT_NO====");
	pFile->Write(szSec4, 16);
	pFile->Write(&m_pData->nUmtNo, 2);
	return 1;
}

// Copies timing nTimingNo (1..99 PRE, 101..199 ADJ, 201 = default PRE) into m_pData->cur.
// UNSURE (original behaviour, reproduced): no range check on the index; for any other id
// the stack record t is used uninitialised.
// Original: 0x420190 843
int CMdlData::SelectTiming(short nTimingNo)
{
	MDL_TIMING tim;					// [ebp-0x50]
	double dUsPerDot;				// [ebp-0x58]
	// frame temporaries: int conversions [ebp-0x60] .. [ebp-0x8c], float stores [ebp-0x68] ..

	if (nTimingNo > 0 && nTimingNo < MDL_TIMING_ADJ)
		tim = m_pData->pre[nTimingNo - 1];
	if (nTimingNo > MDL_TIMING_ADJ && nTimingNo < 200)
		tim = m_pData->adj[nTimingNo - (MDL_TIMING_ADJ + 1)];
	if (nTimingNo == MDL_TIMING_DEF) {
		tim = m_pData->pre[m_pData->nDefaultPre - 1];
		nTimingNo = m_pData->nDefaultPre;
	}
	dUsPerDot = 1000.0f / tim.fHFreq / tim.nH[0];	// kept in double (fstp qword)
	m_pData->cur.nTimingNo = nTimingNo;
	strcpy(m_pData->cur.szName, tim.szName);
	sprintf(m_pData->cur.szResolution, "%4d x %-4d", tim.nH[5], tim.nV[5]);
	m_pData->cur.fValue[0] = tim.fDotClock;
	m_pData->cur.fValue[1] = tim.fHFreq * 1000.0f;
	m_pData->cur.fValue[2] = tim.nH[0] * dUsPerDot;
	m_pData->cur.fValue[3] = tim.nH[1] * dUsPerDot;
	m_pData->cur.fValue[4] = tim.nH[2] * dUsPerDot;
	m_pData->cur.fValue[5] = tim.nH[3] * dUsPerDot;
	m_pData->cur.fValue[6] = tim.nH[4] * dUsPerDot;
	m_pData->cur.fValue[7] = tim.nH[5] * dUsPerDot;
	m_pData->cur.fValue[8] = tim.fVFreq;
	m_pData->cur.nV[0] = tim.nV[0];
	m_pData->cur.nV[1] = tim.nV[1];
	m_pData->cur.nV[2] = tim.nV[2];
	m_pData->cur.nV[3] = tim.nV[3];
	m_pData->cur.nV[4] = tim.nV[4];
	m_pData->cur.nV[5] = tim.nV[5];
	m_pData->cur.nV[9] = tim.cFlag1;
	m_pData->cur.nV[10] = tim.cFlag2;
	m_pData->cur.nV[11] = tim.cFlag3;
	if (tim.cSyncType == 0) {
		m_pData->cur.nV[6] = 0;
		m_pData->cur.nV[7] = 1;
		m_pData->cur.nV[8] = 0;
	}
	if (tim.cSyncType == 2) {
		m_pData->cur.nV[6] = 0;
		m_pData->cur.nV[7] = 0;
		m_pData->cur.nV[8] = 1;
	}
	if (tim.cSyncType == 3) {
		m_pData->cur.nV[6] = 1;
		m_pData->cur.nV[7] = 0;
		m_pData->cur.nV[8] = 0;
	}
	return 1;
}

// Original: 0x4204e0 46  CMdlData::`scalar deleting destructor' (compiler-generated COMDAT, no source)
