// Release.h : interface of the CReleaseFile class (windas.rls / wincat.rls / serv.exp)
//
// Matching source for TU #41 (tu_map.md: 0x439d50-0x43ab7f, file name a guess).
// Layout: layouts/app.h L_VtableOnly (size 4). vtable 0x451eb4: slot 0 = scalar deleting dtor
// (0x43aab0, COMDAT).
// The files hold 0x34-byte records: record 0 is a header {count, year, month, day, hour,
// minute, ...}, then one REL_REC per release. The readers/writers step through memory with
// sizeof(REL_REC) = 0x33 but move 0x34 bytes per record (each read spills one byte into the
// next slot), as in the original.
// UNSURE: type, member and function names are ours.

#if !defined(AFX_RELEASE_H__WINDAS__INCLUDED_)
#define AFX_RELEASE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define REL_KIND_WINDAS		1		// windas.rls (+ serv.exp)
#define REL_KIND_WINCAT		2		// wincat.rls
#define REL_FILE_RECSIZE	0x34	// record size in the file

// Release record as the program sees it, 0x33 bytes.
typedef struct tagREL_REC {
	/*0x00*/ char szVersion[15];
	/*0x0f*/ char szAuthor[16];
	/*0x1f*/ char szDate[20];
} REL_REC;

class CReleaseFile
{
// Construction
public:
	CReleaseFile();

// Operations
public:
	short Read(REL_REC* pRec, short nKind, short nCount);
	short GetCount(short nKind);
	short Write(REL_REC* pRec, short nKind, short nCount);
	short GetLastInfo(REL_REC* pOut, short nKind);
	short CheckExpertFile();

// Implementation
public:
	virtual ~CReleaseFile();		// vtable slot 0 (0x43aab0 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_RELEASE_H__WINDAS__INCLUDED_)
