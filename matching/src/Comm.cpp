// Comm.cpp : implementation of the CSerialPort class
//
// Matching source, TU #5 (0x4052e0-0x40552f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], from matching/frames/).
// UNSURE (all functions): VC6's /Od stack-slot order for locals is not known to follow
// declaration order (see matching/pilot.md "Local order"); declarations below follow the
// order of first use, and the [ebp-x] comments say where each one must end up.

#include "stdafx.h"
#include "Comm.h"

/////////////////////////////////////////////////////////////////////////////
// CSerialPort

// Original: 0x4052e0 23
CSerialPort::CSerialPort()
{
	// UNSURE: m_hPort is left uninitialised, as in the original (only the vptr is stored)
}

// Original: 0x4052f7 145
CSerialPort::CSerialPort(int nPort)
{
	CString strPort;					// [ebp-0x10]

	strPort.Format("COM%d", nPort);
	m_hPort = CreateFile(strPort, GENERIC_READ | GENERIC_WRITE, 0, NULL,
		OPEN_EXISTING, 0, NULL);
}

// Original: 0x405388 33  (names.tsv: CSerialPort::Close; it stores the vptr first, so it is the dtor)
CSerialPort::~CSerialPort()
{
	CloseHandle(m_hPort);
}

// Original: 0x4053a9 175
BOOL CSerialPort::Configure(DWORD dwBaudRate, BYTE byByteSize, BYTE byParity, BYTE byStopBits, DWORD dwTimeout)
{
	BOOL bErr;							// [ebp-0x34]
	DCB dcb0;							// [ebp-0x30] 0x1c bytes
	COMMTIMEOUTS cto;					// [ebp-0x14] 0x14 bytes

	bErr = GetCommState(m_hPort, &dcb0);
	if (bErr == TRUE) {
		dcb0.BaudRate = dwBaudRate;
		dcb0.ByteSize = byByteSize;
		dcb0.Parity = byParity;
		dcb0.StopBits = byStopBits;
		bErr = SetCommState(m_hPort, &dcb0);
	}
	if (bErr == TRUE) {
		cto.ReadIntervalTimeout = dwTimeout;
		cto.ReadTotalTimeoutMultiplier = 10000 / dwBaudRate * 2 + 2;	// lea r,[eax+eax+2]
		cto.ReadTotalTimeoutConstant = dwTimeout;
		cto.WriteTotalTimeoutMultiplier = 10000 / dwBaudRate * 2 + 2;
		cto.WriteTotalTimeoutConstant = dwTimeout / 100;
		bErr = SetCommTimeouts(m_hPort, &cto);
	}
	return bErr;
}

// Original: 0x405458 65
BOOL CSerialPort::ReadByte(LPVOID lpBuffer)
{
	BOOL bResult;							// [ebp-0x8]
	DWORD dwRead;						// [ebp-0x4]

	bResult = ReadFile(m_hPort, lpBuffer, 1, &dwRead, NULL);
	if (bResult == TRUE && dwRead != 1)
		bResult = FALSE;
	return bResult;
}

// Original: 0x405499 65
BOOL CSerialPort::WriteByte(BYTE byData)
{
	BOOL bRet;							// [ebp-0x4]
	DWORD dwWritten;					// [ebp-0x8]

	bRet = WriteFile(m_hPort, &byData, 1, &dwWritten, NULL);
	if (bRet == TRUE && dwWritten != 1)
		bRet = FALSE;
	return bRet;
}

// Original: 0x4054da 34
BOOL CSerialPort::Purge()
{
	BOOL bRet;							// [ebp-0x4]

	bRet = PurgeComm(m_hPort, PURGE_TXABORT | PURGE_RXABORT);
	return bRet;
}

// Original: 0x405500 46  CSerialPort::`scalar deleting destructor' (compiler-generated COMDAT, no source)
