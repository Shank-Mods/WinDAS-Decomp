// Ecs.h : interface of the CEcsMonitor class (register access by code, retries, error box)
//
// Matching source for TU #13 (tu_map.md: 0x40b870-0x40be9f, file name a guess: "Ecs.cpp";
// it must sort before EcsDevice.cpp and EcsFormat.cpp).
// Layout: layouts/ecs.h L_CEcsMonitor (size 0x85c, no own members).
// vtable 0x450698: slot 0 = scalar deleting dtor (0x40be70, COMDAT).
// UNSURE: names.tsv files ReadReg/WriteReg/ReadRegDirectH under CEcsBus/CEcsDevice; they sit in
// this TU (between CEcsMonitor's ctor/dtor and its forwarding thunks), so they are declared as
// CEcsMonitor members here. Same code either way; only the decorated names differ.

#if !defined(AFX_ECS_H__WINDAS__INCLUDED_)
#define AFX_ECS_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EcsDevice.h"

class CEcsMonitor : public CEcsBus
{
// Construction
public:
	CEcsMonitor(int nPort);
	CEcsMonitor();

// Operations
public:
	int ReadReg(int nCode, int* pValue, int nFlags);
	int WriteReg(int nCode, int nValue, int nFlags);
	int ReadRegDirectH(int nCode, int* pValue, int nFlags);
	ECS_REG* GetRegPtr(int nIndex);
	void SetFileName(CString strName);
	BOOL LoadBusFile(CString strName);
	int GetRegCount();

// Implementation
public:
	virtual ~CEcsMonitor();
};

#endif // !defined(AFX_ECS_H__WINDAS__INCLUDED_)
