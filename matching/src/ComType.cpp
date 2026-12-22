// ComType.cpp : implementation of the CMdlSelCmm class (mdlsel.cmm reader/writer)
//
// Matching source, TU #6 (0x405530-0x405b3f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// The try/catch functions: Ghidra splits each into body + Catch_xxx funclet + a 17/19-byte
// epilogue "FUN_xxx" (0x40572c, 0x405987, 0x405af3). These are parts of the function above
// them, not separate functions, and get no tag of their own.

#include "stdafx.h"
#include "ComType.h"

/////////////////////////////////////////////////////////////////////////////
// CMdlSelCmm

// Original: 0x405530 23
CMdlSelCmm::CMdlSelCmm()
{
}

// Original: 0x405547 20
CMdlSelCmm::~CMdlSelCmm()
{
}

// Original: 0x40555b 333  (+ catch 0x4056a8, epilogue 0x40572c)
short CMdlSelCmm::GetCount()
{
	CString strMsg;						// [ebp-0x218]  EH state 0
	char szExe1[256];					// [ebp-0x210]
	char* p0;							// [ebp-0x214]
	short nLen;							// [ebp-0x21c]
	char szPath[256];					// [ebp-0x110]
	DWORD dwFlag;						// [ebp-0x220]
	// frame temporaries: CFile ctor result [ebp-0x244], GetLength result [ebp-0x248],
	// return value [ebp-0x238] (try) / [ebp-0x23c] (catch), switch temp [ebp-0x24c]

	GetModuleFileName(NULL, szExe1, 0xff);
	p0 = strrchr(szExe1, '\\');
	nLen = p0 - szExe1;
	strncpy(szPath, szExe1, nLen);
	szPath[nLen] = 0;
	try {								// EH state 1
		strcat(szPath, "\\mdlsel.cmm");
		CFile file(szPath, CFile::modeRead);	// [ebp-0x230]  EH state 2; throws if missing
		dwFlag = file.GetLength();
		file.Close();
		return (short)(dwFlag / sizeof(LOOKUP_REC));
	}
	catch (CFileException* e) {			// [ebp-0x234]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "COMTYPE File Not Found!";
			break;
		default:
			strMsg = "COMTYPE File Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40573d 442  (+ catch 0x4058f7, epilogue 0x405987)
short CMdlSelCmm::Read(LOOKUP_REC* pRec, short nCount)
{
	CString strMsg;						// [ebp-0x220]  EH state 0
	CNibbleCodec codec;					// [ebp-0x14]   EH state 1
	char* p4;							// [ebp-0x21c]
	char szDst[256];					// [ebp-0x218]
	short nLen;							// [ebp-0x224]
	char szPathData[256];					// [ebp-0x118]
	short i;							// [ebp-0x18]
	// frame temporaries: CFile ctor result [ebp-0x248], Read result [ebp-0x24c],
	// return value [ebp-0x23c] (try) / [ebp-0x240] (catch), switch temp [ebp-0x250]

	GetModuleFileName(NULL, szDst, 0xff);
	p4 = strrchr(szDst, '\\');
	nLen = p4 - szDst;
	strncpy(szPathData, szDst, nLen);
	szPathData[nLen] = 0;
	try {								// EH state 2
		strcat(szPathData, "\\mdlsel.cmm");
		CFile file(szPathData, CFile::modeRead);	// [ebp-0x234]  EH state 3
		for (i = 0; i < nCount; i++) {
			if (file.Read(&pRec[i], sizeof(LOOKUP_REC)) < sizeof(LOOKUP_REC)) {
				codec.Decode(pRec[i].szText, 9);
				break;
			}
			codec.Decode(pRec[i].szText, 9);
		}
		file.Close();
		return 1;
	}
	catch (CFileException* e) {			// [ebp-0x238]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "COMTYPE File Not Found!";
			break;
		default:
			strMsg = "COMTYPE File Read Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40599a 231  (+ catch 0x405a81, epilogue 0x405af3)
short CMdlSelCmm::Write(LOOKUP_REC* pRec, short nCount)
{
	CString strMsg;						// [ebp-0x1c]  EH state 0
	CNibbleCodec codec;					// [ebp-0x14]  EH state 1
	short i;							// [ebp-0x18]
	// frame temporaries: CFile ctor result [ebp-0x40],
	// return value [ebp-0x34] (try) / [ebp-0x38] (catch), switch temp [ebp-0x44]

	try {								// EH state 2
		// Relative path (current directory, not the exe folder), modeWrite without modeCreate:
		// the file must exist and is not truncated.
		CFile file("mdlsel.cmm", CFile::modeWrite);	// [ebp-0x2c]  EH state 3
		for (i = 0; i < nCount; i++) {
			codec.Encode(pRec[i].szText, 9);	// encodes the caller's table in place
			file.Write(&pRec[i], sizeof(LOOKUP_REC));
		}
		file.Close();
		return 1;
	}
	catch (CFileException* e) {			// [ebp-0x30]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "COMTYPE File Not Found!";
			break;
		default:
			strMsg = "COMTYPE File Write Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x405b10 46  CMdlSelCmm::`scalar deleting destructor' (compiler-generated COMDAT, no source)
