// Comm.h : interface of the CSerialPort class
//
// Matching source for TU #5 (tu_map.md: 0x4052e0-0x40552f, file name a guess: "Comm.cpp").
// Layout: layouts/ecs.h L_CSerialPort (size 0x8). vtable 0x44f6c4: slot 0 = scalar deleting dtor.
// UNSURE: class/member names are ours; only layout, vtable and code shape come from the binary.

#if !defined(AFX_COMM_H__WINDAS__INCLUDED_)
#define AFX_COMM_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSerialPort
{
// Construction
public:
	CSerialPort();
	CSerialPort(int nPort);

// Operations
public:
	BOOL Configure(DWORD dwBaudRate, BYTE byByteSize, BYTE byParity, BYTE byStopBits, DWORD dwTimeout);
	BOOL ReadByte(LPVOID lpBuffer);
	BOOL WriteByte(BYTE byData);
	BOOL Purge();

// Implementation
public:
	virtual ~CSerialPort();		// vtable slot 0 (0x405500 = ??_G, emitted as a COMDAT)

protected:
	/*0x004*/ HANDLE m_hPort;
};

#endif // !defined(AFX_COMM_H__WINDAS__INCLUDED_)
