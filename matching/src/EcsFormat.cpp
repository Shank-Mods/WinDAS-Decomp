// EcsFormat.cpp : implementation of the CEcsPort class (ECS / ECS2 packet layer)
//
// Matching source, TU #15 (0x40d930-0x40eb0f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.

#include "stdafx.h"
#include "EcsFormat.h"

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// .bss order 0x45f918 / 0x45f920 / 0x45f930 (a 4-byte hole before the CFile).
// UNSURE: definition order = .bss order is assumed; no initialisers (all three are in .bss).
// The CFile definition makes VC6 emit $E1/$E2/$E3/$E4 at the top of the TU's code:
// Original: 0x40d930 15  $E1 (static init: calls $E2, $E3)
// Original: 0x40d93f 15  $E2 (g_ecsLogFile.CFile::CFile())
// Original: 0x40d94e 18  $E3 (atexit($E4))
// Original: 0x40d960 15  $E4 (g_ecsLogFile.CFile::~CFile())

int g_nEcsType;
CFile g_ecsLogFile;
BOOL g_bEcsLogging;

/////////////////////////////////////////////////////////////////////////////
// CEcsPort

// Original: 0x40d96f 151
CEcsPort::CEcsPort(int nPort) : CSerialPort(nPort)
{
	m_pCmdTable = (ECS_COMMAND*)calloc(0x40, sizeof(ECS_COMMAND));
	m_nCmdCount = 0;
	Configure(9600, 8, NOPARITY, ONESTOPBIT, 3000);
	SetLogging(FALSE);
}

// Original: 0x40da06 66
CEcsPort::CEcsPort()
{
	m_pCmdTable = (ECS_COMMAND*)calloc(0x40, sizeof(ECS_COMMAND));
	m_nCmdCount = 0;
}

// Original: 0x40da48 106
CEcsPort::~CEcsPort()
{
	if (g_bEcsLogging)
		CloseLog();
	free(m_pCmdTable);
}

// Original: 0x40dab2 1486
int CEcsPort::Transact(int nCmd, int nArgA, int nArgB, BYTE* pSend, BYTE* pRecv)
{
	int iRet;							// [ebp-0x20]
	int nPosTmp;							// [ebp-0x14]  index into m_bySendBuf
	int nArgNo;							// [ebp-0x28]  counted, never read
	int nData1;							// [ebp-0x24]  index into pSend
	int* pFmt;							// [ebp-0x10]
	int i;								// [ebp-0x18]
	int j;								// [ebp-0x1c]
	short nSum0;							// [ebp-0x2c]  ECS2 checksum
	// The six GetCommand() temporaries (0x98 each) sit at [ebp-0xcc] .. [ebp-0x3c4], in call order.

	iRet = ECS_OK;
	if (nCmd == 0)
		return ECS_OK;

	nPosTmp = 0;
	nArgNo = 0;
	nData1 = 0;

	if (g_nEcsType == 1) {
		// ---- ECS: template ends with 0xff, data bytes are sent as two nibbles ----
		pFmt = GetCommand(nCmd).nSendFmt;	// pointer into a temporary, as in the original
		for (i = 0; pFmt[i] != ECS_FMT_END; i++) {
			if (pFmt[i] <= 0xff) {
				m_bySendBuf[nPosTmp] = pFmt[i];
				nPosTmp++;
				continue;
			}
			if (pFmt[i] == ECS_FMT_ARG_A) {
				m_bySendBuf[nPosTmp] = nArgA;
				nPosTmp++;
				nArgNo++;
				continue;
			}
			if (pFmt[i] == ECS_FMT_ARG_B) {
				m_bySendBuf[nPosTmp] = nArgB;
				nPosTmp++;
				nArgNo++;
				continue;
			}
			if ((pFmt[i] & ECS_FMT_DATA) == ECS_FMT_DATA) {
				for (j = 0; j < (pFmt[i] & ~ECS_FMT_DATA); j += 2) {
					if (j + 1 != (pFmt[i] & ~ECS_FMT_DATA)) {
						m_bySendBuf[nPosTmp] = (pSend[nData1] >> 4) & 0x0f;
						nPosTmp++;
						m_bySendBuf[nPosTmp] = pSend[nData1] & 0x0f;
					} else {
						m_bySendBuf[nPosTmp] = pSend[nData1];
					}
					nPosTmp++;
					nData1++;
				}
			}
		}
		m_bySendBuf[nPosTmp] = 0xff;

		if (SendPacket(m_bySendBuf, 0x100) != ECS_OK)
			iRet = ECS_ERR_COMM;
		if (iRet == ECS_OK) {
			if (RecvPacket(m_byRecvBuf, 0x100) != ECS_OK)
				iRet = ECS_ERR_COMM;
		}
		if (iRet == ECS_OK) {
			if (CheckReply1(GetCommand(nCmd).nRecvFmt, m_byRecvBuf, pRecv) != ECS_OK)
				iRet = ECS_ERR_FORMAT;
		}
		if (iRet != ECS_OK)
			ReportError(iRet, GetCommand(nCmd));
		return iRet;
	}

	// ---- ECS2: template ends with 0x8000, bytes sent as is, 8-bit sum appended ----
	nSum0 = 0;
	pFmt = GetCommand(nCmd).nSendFmt;
	for (i = 0; pFmt[i] != ECS_FMT_END2; i++) {
		if (pFmt[i] <= 0xff) {
			m_bySendBuf[nPosTmp] = pFmt[i];
			nSum0 += m_bySendBuf[nPosTmp];
			nPosTmp++;
			continue;
		}
		if (pFmt[i] == ECS_FMT_ARG_A) {
			m_bySendBuf[nPosTmp] = nArgA;
			nSum0 += m_bySendBuf[nPosTmp];
			nPosTmp++;
			nArgNo++;
			continue;
		}
		if (pFmt[i] == ECS_FMT_ARG_B) {
			m_bySendBuf[nPosTmp] = nArgB;
			nSum0 += m_bySendBuf[nPosTmp];
			nPosTmp++;
			nArgNo++;
			continue;
		}
		if ((pFmt[i] & ECS_FMT_DATA) == ECS_FMT_DATA) {
			for (j = 0; j < (pFmt[i] & ~ECS_FMT_DATA); j++) {
				m_bySendBuf[nPosTmp] = pSend[nData1];
				nSum0 += m_bySendBuf[nPosTmp];
				nPosTmp++;
				nData1++;
			}
		}
	}
	m_bySendBuf[nPosTmp] = nSum0 & 0xff;

	if (SendPacket(m_bySendBuf, 0x100) != ECS_OK)
		iRet = ECS_ERR_COMM;
	if (iRet == ECS_OK) {
		if (RecvPacket(m_byRecvBuf, 0x100) != ECS_OK)
			iRet = ECS_ERR_COMM;
	}

	short nRtn;						// [ebp-0x34]
	CString strMes;						// [ebp-0x30]  EH state 0 (FuncInfo 0x453c08, maxState 1)
	if (iRet == ECS_OK) {
		iRet = CheckReply2(GetCommand(nCmd).nRecvFmt, m_byRecvBuf, pRecv);
		if (iRet != ECS_OK) {
			if (iRet >= ECS_ERR_NAK) {
				nRtn = iRet - ECS_ERR_NAK;
				strMes.Format("ECS2 ERROR Code :%02X", nRtn);	// formatted, never shown
			} else {
				iRet = ECS_ERR_FORMAT;
			}
		}
	}
	if (iRet != ECS_OK)
		ReportError(iRet, GetCommand(nCmd));
	return iRet;
}

// Original: 0x40e080 336  (names.tsv: EcsCheckReply1; thiscall, so a member)
int CEcsPort::CheckReply1(int* pFmt, BYTE* pReply, BYTE* pOut)
{
	int iRet;							// [ebp-0x10]
	int nPos3;							// [ebp-0x4]
	int nNo;							// [ebp-0x14]
	int i;								// [ebp-0x8]
	int j;								// [ebp-0xc]

	iRet = ECS_OK;
	nPos3 = 0;
	nNo = 0;
	for (i = 0; pFmt[i] != ECS_FMT_END; i++) {
		if (pFmt[i] <= 0xff) {
			if ((BYTE)pFmt[i] != pReply[nPos3]) {
				iRet = ECS_ERR_FORMAT;
				break;
			}
			nPos3++;
		}
		if ((pFmt[i] & ECS_FMT_DATA) == ECS_FMT_DATA) {
			for (j = 0; j < (pFmt[i] & ~ECS_FMT_DATA); j += 2) {
				if (j + 1 != (pFmt[i] & ~ECS_FMT_DATA)) {
					pOut[nNo] = ((pReply[nPos3] & 0x0f) << 4) + (pReply[nPos3 + 1] & 0x0f);
					nPos3 += 2;
					nNo++;
				} else {
					pOut[nNo] = pReply[nPos3];	// UNSURE: no nPos/nOut advance here (original too)
				}
			}
		}
	}
	if ((BYTE)pFmt[i] != pReply[nPos3])
		iRet = ECS_ERR_FORMAT;
	return iRet;
}

// Original: 0x40e1d0 501  (names.tsv: EcsCheckReply2)
int CEcsPort::CheckReply2(int* pFmt, BYTE* pReply, BYTE* pOut)
{
	short nSum = 0;						// [ebp-0x10]
	CString strMsg2;						// [ebp-0x14]  unused; EH state 0
	int iRet = ECS_OK;					// [ebp-0x24]
	int nPosCnt = 0;						// [ebp-0x18]
	int nNo = 0;						// [ebp-0x28]
	int i;								// [ebp-0x1c]
	int j;								// [ebp-0x20]
	// return-value temporaries for the three returns: [ebp-0x2c], [ebp-0x30], [ebp-0x34]

	if (pReply[0] == 0x60) {			// ECS2 NAK
		iRet = pReply[2] + ECS_ERR_NAK;
		return iRet;
	}
	for (i = 0; pFmt[i] != ECS_FMT_END2; i++) {
		if (i >= 0x10) {
			iRet = ECS_ERR_FORMAT;
			return iRet;
		}
		if (pFmt[i] <= 0xff) {
			if ((BYTE)pFmt[i] != pReply[nPosCnt]) {
				AfxMessageBox("Format FIX data is missing!");
				iRet = ECS_ERR_FORMAT;
				break;
			}
			nSum += pReply[nPosCnt];
			nPosCnt++;
		}
		if ((pFmt[i] & ECS_FMT_DATA) == ECS_FMT_DATA) {
			for (j = 0; j < (pFmt[i] & ~ECS_FMT_DATA); j++) {
				pOut[nNo] = pReply[nPosCnt];
				nSum += pReply[nPosCnt];
				nPosCnt++;
				nNo++;
			}
		}
	}
	if (pReply[nPosCnt] != (BYTE)(nSum & 0xff))	// two "and 0xff" in the original
		iRet = ECS_ERR_FORMAT;
	return iRet;
}

// Original: 0x40e3c5 37
int CEcsPort::SendPacket(BYTE* pBuf, int nMax)
{
	int nRet;							// [ebp-0x4]

	nRet = SendPacketRaw(pBuf, nMax);
	return nRet;
}

// Original: 0x40e3ea 323
int CEcsPort::RecvPacket(BYTE* pBuf, int nMax)
{
	short nLen4;							// [ebp-0x18]  ECS2 length from byte 1
	int nIndex;							// [ebp-0x14]
	int i2;								// [ebp-0x10]
	char szHex[10];						// [ebp-0xc]   UNSURE: size 9..12 (slot is 12 bytes)

	nLen4 = 0xff;
	nIndex = ECS_OK;
	for (i2 = 0; i2 < nMax; i2++, pBuf++) {
		nIndex = ReadByte(pBuf);
		if (i2 == 1)
			nLen4 = *pBuf - 1;
		if (g_bEcsLogging) {
			itoa(*pBuf, szHex, 16);
			if (*pBuf < 0x10) {
				szHex[1] = szHex[0];
				szHex[0] = '0';
			}
			g_ecsLogFile.Write(szHex, 2);
			g_ecsLogFile.Write(",", 1);
		}
		if (nIndex != ECS_OK)
			break;
		if (g_nEcsType == 1) {
			if (*pBuf == 0xff) {
				if (g_bEcsLogging) {
					szHex[0] = '\r';
					szHex[1] = '\n';
					g_ecsLogFile.Write(szHex, 2);
				}
				break;
			}
		} else {
			if (i2 == nLen4) {
				if (g_bEcsLogging) {
					szHex[0] = '\r';
					szHex[1] = '\n';
					g_ecsLogFile.Write(szHex, 2);
				}
				break;
			}
		}
	}
	if (nIndex != ECS_OK)
		nIndex = ECS_ERR_TIMEOUT;
	return nIndex;
}

// Original: 0x40e52d 326
int CEcsPort::SendPacketRaw(BYTE* pBuf, int nMax)
{
	int nIndex;							// [ebp-0x14]
	short nLen4;							// [ebp-0x18]
	int i2;								// [ebp-0x10]
	char szHex[10];						// [ebp-0xc]   UNSURE: size 9..12

	nIndex = ECS_OK;
	Purge();
	nLen4 = pBuf[1] - 1;
	for (i2 = 0; i2 < nMax; i2++, pBuf++) {
		if (g_bEcsLogging) {
			itoa(*pBuf, szHex, 16);
			if (*pBuf < 0x10) {
				szHex[1] = szHex[0];
				szHex[0] = '0';
			}
			g_ecsLogFile.Write(szHex, 2);
			g_ecsLogFile.Write(",", 1);
		}
		nIndex = WriteByte(*pBuf);
		if (nIndex != ECS_OK)
			break;
		if (g_nEcsType == 1) {
			if (*pBuf == 0xff) {
				if (g_bEcsLogging) {
					strcpy(szHex, "=> ");
					g_ecsLogFile.Write(szHex, 3);
				}
				break;
			}
		} else {
			if (i2 == nLen4) {
				if (g_bEcsLogging) {
					strcpy(szHex, "=> ");
					g_ecsLogFile.Write(szHex, 3);
				}
				break;
			}
		}
	}
	return nIndex;
}

// Original: 0x40e673 174  (no callers)
int CEcsPort::ShortPacketGet(BYTE* pBuf, int nMax)
{
	int nResult;							// [ebp-0x8]
	int i;								// [ebp-0x4]

	AfxMessageBox("No use this command .\n This is  shortPacetGet in EcsFormat.cpp");
	nResult = ECS_OK;
	Configure(9600, 8, NOPARITY, ONESTOPBIT, 100);
	for (i = 0; i < nMax; i++, pBuf++) {
		nResult = ReadByte(pBuf);
		if (nResult != ECS_OK)
			break;
		if (*pBuf == 0xff)
			break;
	}
	if (nResult != ECS_OK)
		nResult = ECS_ERR_TIMEOUT;
	Configure(9600, 8, NOPARITY, ONESTOPBIT, 3000);
	return nResult;
}

// Original: 0x40e721 31
void CEcsPort::ReportError(int nError, const ECS_COMMAND& cmd)
{
	m_nLastError = nError;
	m_pLastErrorCmd = &cmd;
}

// Original: 0x40e740 243
int CEcsPort::LoadCommands(CFile* pFile)
{
	int nRead1;							// [ebp-0x10]
	int i;								// [ebp-0xc]
	char szBuf[5];						// [ebp-0x8]   "====" / "FOR=" (UNSURE: size 5..8)

	pFile->Read(szBuf, 4);				// "===="
	pFile->Read(szBuf, 4);				// "FOR="
	nRead1 = pFile->Read(&m_nCmdCount, 4);
	pFile->Read(szBuf, 4);				// "===="
	for (i = 0; i < m_nCmdCount; i++) {
		if (g_nEcsType == 1)
			nRead1 = pFile->Read(&m_pCmdTable[i], sizeof(ECS_COMMAND));
		else
			nRead1 = pFile->Read(&m_pCmdTable[i], sizeof(ECS_COMMAND));
		if (nRead1 != sizeof(ECS_COMMAND)) {
			nRead1 = 0;
			break;
		}
	}
	m_nCmdCount = i;
	return nRead1;
}

// Original: 0x40e833 245
int CEcsPort::SaveCommands(CFile* pFile)
{
	BOOL rtn;							// [ebp-0x18]
	char szTag[5];						// [ebp-0x14]  UNSURE: size 5..8
	char szSep[5];						// [ebp-0x8]
	int i;								// [ebp-0xc]

	rtn = TRUE;
	strcpy(szTag, "FOR=");
	strcpy(szSep, "====");
	pFile->Write(szSep, 4);
	pFile->Write(szTag, 4);
	pFile->Write(&m_nCmdCount, 4);
	pFile->Write(szSep, 4);
	for (i = 0; i < m_nCmdCount; i++) {
		if (g_nEcsType == 1)
			pFile->Write(&m_pCmdTable[i], sizeof(ECS_COMMAND));
		else
			pFile->Write(&m_pCmdTable[i], sizeof(ECS_COMMAND));
	}
	return rtn;
}

// Original: 0x40e928 34  (names.tsv: EcsFormat_EmptyStub; no callers)
void CEcsPort::GetBuffers(BYTE* pSend, BYTE* pRecv)
{
	// UNSURE: assigns the by-value parameters only (no effect), exactly as the original does
	pSend = m_bySendBuf;
	pRecv = m_byRecvBuf;
}

// Original: 0x40e94a 44
void CEcsPort::SetCommand(int nIndex, ECS_COMMAND cmd)
{
	m_pCmdTable[nIndex] = cmd;
}

// Original: 0x40e976 47
ECS_COMMAND CEcsPort::GetCommand(int nIndex)
{
	return m_pCmdTable[nIndex];
}

// Original: 0x40e9a5 25
void CEcsPort::SetCommandCount(int nCount)
{
	m_nCmdCount = nCount;
}

// Original: 0x40e9be 20
int CEcsPort::GetCommandCount()
{
	return m_nCmdCount;
}

// Original: 0x40e9d2 16  (names.tsv: EcsIsLogging)
BOOL CEcsPort::IsLogging()
{
	return g_bEcsLogging;
}

// Original: 0x40e9e2 21  (names.tsv: EcsSetLogging)
void CEcsPort::SetLogging(BOOL bLogging)
{
	g_bEcsLogging = bLogging;
}

// Original: 0x40e9f7 150  (names.tsv: EcsOpenLog)
void CEcsPort::OpenLog()
{
	CString strFile;					// [ebp-0x10]
	BOOL bOpen2;							// [ebp-0x14]  stored, never read

	if (g_nEcsType == 1)
		strFile = "ecs.log";
	else
		strFile = "ecs2.log";
	bOpen2 = g_ecsLogFile.Open(strFile, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite);
	g_bEcsLogging = TRUE;
}

// Original: 0x40ea8d 31  (names.tsv: EcsCloseLog)
void CEcsPort::CloseLog()
{
	g_ecsLogFile.Close();
	g_bEcsLogging = FALSE;
}

// Original: 0x40eaac 21  (names.tsv: EcsSetType)
void CEcsPort::SetType(int nType)
{
	g_nEcsType = nType;
}

// Original: 0x40eac1 16  (names.tsv: EcsGetType)
int CEcsPort::GetType()
{
	return g_nEcsType;
}

// Original: 0x40eae0 46  CEcsPort::`scalar deleting destructor' (compiler-generated COMDAT, no source)
