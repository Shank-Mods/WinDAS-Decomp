// Chassis.cpp : implementation of the CMdlSelCya class (mdlsel.cya reader/writer)
//
// Matching source, TU #2 (0x404330-0x40494f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// The try/catch functions: Ghidra splits each into body + Catch_xxx funclet + a 17/19-byte
// epilogue "FUN_xxx" (0x40452c, 0x404787, 0x4048f3). These are parts of the function above
// them, not separate functions, and get no tag of their own.

#include "stdafx.h"
#include "Chassis.h"

/////////////////////////////////////////////////////////////////////////////
// CMdlSelCya

// Original: 0x404330 23
CMdlSelCya::CMdlSelCya()
{
}

// Original: 0x404347 20
CMdlSelCya::~CMdlSelCya()
{
}

// Original: 0x40435b 333  (+ catch 0x4044a8, epilogue 0x40452c)
short CMdlSelCya::GetCount()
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
		strcat(szPath, "\\mdlsel.cya");
		CFile file(szPath, CFile::modeRead);	// [ebp-0x230]  EH state 2; throws if missing
		dwFlag = file.GetLength();
		file.Close();
		return (short)(dwFlag / sizeof(LOOKUP_REC));
	}
	catch (CFileException* e) {			// [ebp-0x234]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "CHASSIS File Not Found!";
			break;
		default:
			strMsg = "CHASSIS File Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40453d 442  (+ catch 0x4046f7, epilogue 0x404787)
short CMdlSelCya::Read(LOOKUP_REC* pRec, short nCount)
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
		strcat(szPathData, "\\mdlsel.cya");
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
			strMsg = "CHASSIS File Not Found!";
			break;
		default:
			strMsg = "SHASSIS File Read Err!";	// sic
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40479a 231  (+ catch 0x404881, epilogue 0x4048f3)
short CMdlSelCya::Write(LOOKUP_REC* pRec, short nCount)
{
	CString strMsg;						// [ebp-0x1c]  EH state 0
	CNibbleCodec codec;					// [ebp-0x14]  EH state 1
	short i;							// [ebp-0x18]
	// frame temporaries: CFile ctor result [ebp-0x40],
	// return value [ebp-0x34] (try) / [ebp-0x38] (catch), switch temp [ebp-0x44]

	try {								// EH state 2
		// Relative path (current directory, not the exe folder), modeWrite without modeCreate:
		// the file must exist and is not truncated.
		CFile file("mdlsel.cya", CFile::modeWrite);	// [ebp-0x2c]  EH state 3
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
			strMsg = "CHASSIS File Not Found!";
			break;
		default:
			strMsg = "CHASSIS File Write Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x404910 46  CMdlSelCya::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x404940 16  CString::operator LPCTSTR (inline from afx.inl, COMDAT; first CString user in link order)
