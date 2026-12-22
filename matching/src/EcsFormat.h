// EcsFormat.h : interface of the CEcsPort class (ECS / ECS2 packet layer)
//
// Matching source for TU #15 (tu_map.md: 0x40d930-0x40eb0f). The file name is the one TU name
// the binary itself gives ("... shortPacetGet in EcsFormat.cpp", 0x459ab4).
// Layout: layouts/ecs.h L_CEcsPort (size 0x218), L_EcsCommand (0x98).
// vtable 0x4506a0: slot 0 = scalar deleting dtor (0x40eae0, COMDAT).
// UNSURE: type, member and function names are ours.

#if !defined(AFX_ECSFORMAT_H__WINDAS__INCLUDED_)
#define AFX_ECSFORMAT_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Comm.h"

// Transact / packet result codes (docs/protocol.md). UNSURE: macro names are ours.
#define ECS_OK				1
#define ECS_ERR_COMM		0x20000001	// send or receive failed
#define ECS_ERR_FORMAT		0x20000002	// reply does not match the template
#define ECS_ERR_TIMEOUT		0x20000003	// ReadByte failed inside a packet
#define ECS_ERR_NAK			0x20001000	// ECS2 NAK: + error code from the reply

// Template tokens (send/reply format arrays)
#define ECS_FMT_END			0xff		// ECS end of template
#define ECS_FMT_END2		0x8000		// ECS2 end of template
#define ECS_FMT_ARG_A		0x1000
#define ECS_FMT_DATA		0x2000		// | byte count
#define ECS_FMT_ARG_B		0x4000

// One FOR= command entry, 0x98 bytes (.ec2/.bus files store these verbatim).
typedef struct tagECS_COMMAND {
	/*0x000*/ char szName[20];
	/*0x014*/ int  nSendFmt[16];
	/*0x054*/ int  nRecvFmt[16];
	/*0x094*/ int  nMode;			// 0 = byte command, 1 = block command
} ECS_COMMAND;

class CEcsPort : public CSerialPort
{
// Construction
public:
	CEcsPort(int nPort);
	CEcsPort();

// Operations
public:
	int Transact(int nCmd, int nArgA, int nArgB, BYTE* pSend, BYTE* pRecv);
	// nArgA/nArgB are int, not BYTE: callers zero-extend BYTE fields ("and r,0xff") before the push,
	// while calls to real BYTE parameters (WriteByte) push after an 8-bit load.
	int CheckReply1(int* pFmt, BYTE* pReply, BYTE* pOut);
	int CheckReply2(int* pFmt, BYTE* pReply, BYTE* pOut);
	int SendPacket(BYTE* pBuf, int nMax);
	int RecvPacket(BYTE* pBuf, int nMax);
	int SendPacketRaw(BYTE* pBuf, int nMax);
	int ShortPacketGet(BYTE* pBuf, int nMax);
	void ReportError(int nError, const ECS_COMMAND& cmd);
	int LoadCommands(CFile* pFile);
	int SaveCommands(CFile* pFile);
	void GetBuffers(BYTE* pSend, BYTE* pRecv);
	void SetCommand(int nIndex, ECS_COMMAND cmd);
	ECS_COMMAND GetCommand(int nIndex);
	void SetCommandCount(int nCount);
	int GetCommandCount();
	BOOL IsLogging();
	void SetLogging(BOOL bLogging);
	void OpenLog();
	void CloseLog();
	void SetType(int nType);
	int GetType();

// Implementation
public:
	virtual ~CEcsPort();

protected:
	/*0x008*/ ECS_COMMAND* m_pCmdTable;			// calloc(0x40, sizeof(ECS_COMMAND))
	/*0x00c*/ int m_nLastError;
	/*0x010*/ const ECS_COMMAND* m_pLastErrorCmd;	// points at Transact's temporary (as in the original)
	/*0x014*/ BYTE m_bySendBuf[0x100];
	/*0x114*/ BYTE m_byRecvBuf[0x100];
	/*0x214*/ int m_nCmdCount;
};

// EcsFormat.cpp globals (.bss, layouts/globals.h)
extern BOOL g_bEcsLogging;		// 0x45f918
extern CFile g_ecsLogFile;		// 0x45f920
extern int g_nEcsType;			// 0x45f930: 1 = ECS, otherwise ECS2

#endif // !defined(AFX_ECSFORMAT_H__WINDAS__INCLUDED_)
