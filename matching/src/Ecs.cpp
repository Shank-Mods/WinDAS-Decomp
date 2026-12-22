// Ecs.cpp : implementation of the CEcsMonitor class
//
// Matching source, TU #13 (0x40b870-0x40be9f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.

#include "stdafx.h"
#include "Ecs.h"

/////////////////////////////////////////////////////////////////////////////
// CEcsMonitor

// Original: 0x40b870 37
CEcsMonitor::CEcsMonitor(int nPort) : CEcsBus(nPort)
{
}

// Original: 0x40b895 31
CEcsMonitor::CEcsMonitor()
{
}

// Original: 0x40b8b4 28
CEcsMonitor::~CEcsMonitor()
{
}

// Original: 0x40b8d0 435  (56 callers)
int CEcsMonitor::ReadReg(int nCode, int* pValue, int nFlags)
{
	int nBlockWork;							// [ebp-0x68]
	int nIndex;							// [ebp-0x64]
	ECS_REG reg;						// [ebp-0x60]  (GetReg temporary at [ebp-0x8c])
	ECS_GROUP group;					// [ebp-0x2c]  (GetGroup temporary at [ebp-0xac])
	int nRetIdx;							// [ebp-0x3c]
	int i;								// [ebp-0x38]
	// return-value temporary [ebp-0xb0]

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	reg = GetReg(nIndex);
	if (reg.cGroup == 0) {
		*pValue = 0;
		return ECS_OK;
	}
	group = GetGroup(reg.cGroup);
	if (group.cTimeout == 6)
		Configure(9600, 8, NOPARITY, ONESTOPBIT, 20000);
	for (i = 0; i < 2; i++) {
		nRetIdx = ReadRegRaw(nIndex, group.cArgB, pValue, nFlags);
		if (nRetIdx == ECS_OK)
			break;
	}

	CString strMsg5;						// [ebp-0x30]  EH state 0
	short nErr4;							// [ebp-0x34]
	if (nRetIdx != ECS_OK && g_nEcsType == 2) {
		nErr4 = nRetIdx - ECS_ERR_NAK;
		strMsg5.Format("ECS2 ERROR Code :%02X", nErr4);
		AfxMessageBox(strMsg5);
	}
	Configure(9600, 8, NOPARITY, ONESTOPBIT, 3000);
	return nRetIdx;
}

// Original: 0x40ba83 438  (181 callers)
int CEcsMonitor::WriteReg(int nCode, int nValue, int nFlags)
{
	int nBlockWork;							// [ebp-0x68]
	int nIndex;							// [ebp-0x64]
	ECS_REG reg;						// [ebp-0x60]  (GetReg temporary at [ebp-0x8c])
	ECS_GROUP group;					// [ebp-0x2c]  (GetGroup temporary at [ebp-0xac])
	int nRetIdx;							// [ebp-0x3c]
	int i;								// [ebp-0x38]
	// return-value temporary [ebp-0xb0]

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	reg = GetReg(nIndex);
	if (reg.cGroup == 0)
		return ECS_OK;
	group = GetGroup(reg.cGroup);
	if (group.cTimeout == 6)
		Configure(9600, 8, NOPARITY, ONESTOPBIT, 20000);
	for (i = 0; i < 2; i++) {
		nRetIdx = WriteRegRaw(nIndex, group.cArgB, nValue, nFlags);
		if (nRetIdx == ECS_OK)
			break;
	}

	CString strMsg5;						// [ebp-0x30]  EH state 0
	short nErr4;							// [ebp-0x34]
	if (nRetIdx != ECS_OK && g_nEcsType == 2) {
		if (nRetIdx == ECS_ERR_COMM) {
			// UNSURE: empty branch ("cmp; jne +2; jmp skip" in the original) - maybe code
			// that was commented out
		} else {
			nErr4 = nRetIdx - ECS_ERR_NAK;
			strMsg5.Format("ECS2 ERROR Code :%02X", nErr4);
			AfxMessageBox(strMsg5);
		}
	}
	Configure(9600, 8, NOPARITY, ONESTOPBIT, 3000);
	return nRetIdx;
}

// Original: 0x40bc39 321  (no callers)
int CEcsMonitor::ReadRegDirectH(int nCode, int* pValue, int nFlags)
{
	int nBlockWork;							// [ebp-0x54]
	int nIndex;							// [ebp-0x50]
	ECS_REG reg;						// [ebp-0x4c]  (GetReg temporary at [ebp-0x78])
	ECS_GROUP group;					// [ebp-0x20]  (GetGroup temporaries at [ebp-0x98], [ebp-0xb8])
	int nRetIdx;							// [ebp-0x28]
	int i;								// [ebp-0x24]

	nBlockWork = (nCode & 0xff00) >> 8;
	nIndex = GetBlockStart(nBlockWork) + (nCode & 0xff);
	reg = GetReg(nIndex);
	if (reg.cGroup == 0) {
		*pValue = 0;
		return ECS_OK;
	}
	group = GetGroup(reg.cGroup);
	for (i = 0; i < 2; i++) {
		nRetIdx = ReadRegDirect(nIndex, group.cArgB, pValue, nFlags);
		if (nRetIdx == ECS_OK)
			break;
	}
	if (nRetIdx == ECS_OK) {
		for (i = 0; i < GetGroupCount(); i++) {
			group = GetGroup(i);
			if (group.nArgBSource == nIndex)
				group.cArgB = (char)*pValue;	// UNSURE: changes the local copy only (as in the original)
		}
	}
	return nRetIdx;
}

// Original: 0x40bd7a 25  (no callers; forwards to CEcsBus)
ECS_REG* CEcsMonitor::GetRegPtr(int nIndex)
{
	return CEcsBus::GetRegPtr(nIndex);
}

// Original: 0x40bd93 94  (no callers)
void CEcsMonitor::SetFileName(CString strName)
{
	CEcsBus::SetFileName(strName);
}

// Original: 0x40bdf1 106  (no callers)
// UNSURE: name. Not "LoadFile": CWINDASDoc::LoadModel calls CEcsBus::LoadFile directly (0x445a0a).
BOOL CEcsMonitor::LoadBusFile(CString strName)
{
	return CEcsBus::LoadFile(strName);
}

// Original: 0x40be5b 19  (no callers)
int CEcsMonitor::GetRegCount()
{
	return CEcsBus::GetRegCount();
}

// Original: 0x40be70 46  CEcsMonitor::`scalar deleting destructor' (compiler-generated COMDAT, no source)
