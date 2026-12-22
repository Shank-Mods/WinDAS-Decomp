// Message.h : interface of the CMsgFile class (WINDAS\MSG\windas_*.msg message tables)
//
// Matching source for TU #28 (tu_map.md: 0x4215b0-0x42234f, file name a guess).
// Layout: vtable only (size 4). vtable 0x451798: slot 0 = scalar deleting dtor (0x422310, COMDAT).
// The members never touch 'this'. ReadAllLines and FindLine have no callers; LoadMsg (0x421da8)
// is called by CStepDlg::ShowMessages (0x433b56) on a stack instance.
// UNSURE: type, member and function names are ours (NAMES.md calls 0x421da8 "GetMessage"; that
// name is a <windows.h> macro, so it is LoadMsg here, as in the portable src/core/prc/MsgTable).

#if !defined(AFX_MESSAGE_H__WINDAS__INCLUDED_)
#define AFX_MESSAGE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// 0x45fe80: "windas_a.msg" .. "windas_z.msg" (defined in Message.cpp; $E 0x4215b0..0x42175c)
extern CString g_msgFileNames[26];

class CMsgFile
{
// Construction
public:
	CMsgFile();

// Operations
public:
	short ReadAllLines(CString* pLines);
	short FindLine(short nTable, char* pNumbers);
	void LoadMsg(short nTable, short nId, CString* pText);

// Implementation
public:
	virtual ~CMsgFile();		// vtable slot 0 (0x422310 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_MESSAGE_H__WINDAS__INCLUDED_)
