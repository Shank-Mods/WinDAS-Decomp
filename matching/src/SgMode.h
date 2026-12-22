// SgMode.h : interface of the CSgModeGuard class (model SG-mode enter / exit register lists)
//
// Matching source, TU #45 (tu_map.md: 0x43f670-0x43f9ef, file name a guess: "SgMode.cpp").
// Layout: no data members (vtable only, 4 bytes). vtable 0x45200c: slot 0 = scalar deleting
// dtor (0x43f9c0, COMDAT). The callers build it on the stack and call EnterSgMode/ExitSgMode
// through it (CControlSgDlg::OnInitDialog 0x4073ce: `FUN_0043f670(&local_34); FUN_0043f69b(1)`).
// UNSURE: class name (NAMES.md: invented) and method names (NAMES.md MdlEnterSgMode/MdlExitSgMode,
// _StaticCtor_15Objects). Only the decorated names depend on them.

#if !defined(AFX_SGMODE_H__WINDAS__INCLUDED_)
#define AFX_SGMODE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSgModeGuard
{
// Construction
public:
	CSgModeGuard();

// Operations
public:
	void EnterSgMode(short nMode);
	void ExitSgMode(short nMode);
	void EmptyLoop15(int nUnused);

// Implementation
public:
	virtual ~CSgModeGuard();
};

#endif // !defined(AFX_SGMODE_H__WINDAS__INCLUDED_)
