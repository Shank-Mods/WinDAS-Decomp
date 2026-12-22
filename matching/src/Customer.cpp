// Customer.cpp : implementation of the CMdlSelCus class (mdlsel.cus reader/writer)
//
// Matching source, TU #10 (0x40a020-0x40a62f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// The try/catch functions: Ghidra splits each into body + Catch_xxx funclet + a 17/19-byte
// epilogue "FUN_xxx" (0x40a21c, 0x40a477, 0x40a5e3). These are parts of the function above
// them, not separate functions, and get no tag of their own.

#include "stdafx.h"
#include "Customer.h"

/////////////////////////////////////////////////////////////////////////////
// CMdlSelCus

// Original: 0x40a020 23
CMdlSelCus::CMdlSelCus()
{
}

// Original: 0x40a037 20
CMdlSelCus::~CMdlSelCus()
{
}

// Original: 0x40a04b 333  (+ catch 0x40a198, epilogue 0x40a21c)
short CMdlSelCus::GetCount()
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
		strcat(szPath, "\\mdlsel.cus");
		CFile file(szPath, CFile::modeRead);	// [ebp-0x230]  EH state 2; throws if missing
		dwFlag = file.GetLength();
		file.Close();
		return (short)(dwFlag / sizeof(CUSTOMER_REC));
	}
	catch (CFileException* e) {			// [ebp-0x234]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "CUSTOMER File Not Found!";
			break;
		default:
			strMsg = "CUSTOMER File Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40a22d 442  (+ catch 0x40a3e7, epilogue 0x40a477)
short CMdlSelCus::Read(CUSTOMER_REC* pRec, short nCount)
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
		strcat(szPathData, "\\mdlsel.cus");
		CFile file(szPathData, CFile::modeRead);	// [ebp-0x234]  EH state 3
		for (i = 0; i < nCount; i++) {
			if (file.Read(&pRec[i], sizeof(CUSTOMER_REC)) < sizeof(CUSTOMER_REC)) {
				codec.Decode(pRec[i].szText, 0x13);
				break;
			}
			codec.Decode(pRec[i].szText, 0x13);
		}
		file.Close();
		return 1;
	}
	catch (CFileException* e) {			// [ebp-0x238]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "CUSTOMER File Not Found!";
			break;
		default:
			strMsg = "CUSTOMER File Read Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40a48a 231  (+ catch 0x40a571, epilogue 0x40a5e3)
short CMdlSelCus::Write(CUSTOMER_REC* pRec, short nCount)
{
	CString strMsg;						// [ebp-0x1c]  EH state 0
	CNibbleCodec codec;					// [ebp-0x14]  EH state 1
	short i;							// [ebp-0x18]
	// frame temporaries: CFile ctor result [ebp-0x40],
	// return value [ebp-0x34] (try) / [ebp-0x38] (catch), switch temp [ebp-0x44]

	try {								// EH state 2
		// Relative path (current directory, not the exe folder), modeWrite without modeCreate:
		// the file must exist and is not truncated.
		CFile file("mdlsel.cus", CFile::modeWrite);	// [ebp-0x2c]  EH state 3
		for (i = 0; i < nCount; i++) {
			codec.Encode(pRec[i].szText, 0x13);	// encodes the caller's table in place
			file.Write(&pRec[i], sizeof(CUSTOMER_REC));
		}
		file.Close();
		return 1;
	}
	catch (CFileException* e) {			// [ebp-0x30]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "CUSTOMER File Not Found!";
			break;
		default:
			strMsg = "CUSTOMER File Write Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
		return -1;
	}
}

// Original: 0x40a600 46  CMdlSelCus::`scalar deleting destructor' (compiler-generated COMDAT, no source)
