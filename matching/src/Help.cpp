// Help.cpp : implementation of the CHelpTextFile class
//
// Matching source, TU #22 (0x4192f0-0x41996f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "Help.h"

/////////////////////////////////////////////////////////////////////////////
// CHelpTextFile

// Original: 0x4192f0 23
CHelpTextFile::CHelpTextFile()
{
}

// Original: 0x419307 20
CHelpTextFile::~CHelpTextFile()
{
}

// Original: 0x41931b 369  (+ catch 0x41948c, epilogue 0x419500 "FUN_00419500")
void CHelpTextFile::Read(HELP_REC* pRec, short nCount, short nKind)
{
	CString strMsg;						// [ebp-0x21c]  EH state 0
	char* p4;							// [ebp-0x218]
	char szDst[256];					// [ebp-0x214]
	short nLen;							// [ebp-0x220]
	char szPathData[256];					// [ebp-0x114]
	short i;							// [ebp-0x14]
	// frame temporaries: CFile ctor result [ebp-0x23c], switch temp [ebp-0x240]

	GetModuleFileName(NULL, szDst, 0xff);
	p4 = strrchr(szDst, '\\');
	nLen = p4 - szDst;
	strncpy(szPathData, szDst, nLen);
	szPathData[nLen] = 0;
	try {								// EH state 1
		if (nKind == HELP_KIND_DAS)
			strcat(szPathData, "\\dashlp.txt");
		else
			strcat(szPathData, "\\catshlp.txt");
		CFile file(szPathData, CFile::modeRead);	// [ebp-0x230]  EH state 2
		for (i = 0; i < nCount; i++)
			file.Read(&pRec[i], sizeof(HELP_REC));
		file.Close();
		return;
	}
	catch (CFileException* e) {			// [ebp-0x234]
		switch (e->m_cause) {
		case CFileException::fileNotFound:
			strMsg = "HELP File Not Found!";
			break;
		default:
			strMsg = "HELP File Read Err!";
			break;
		}
		AfxMessageBox(strMsg);
		e->Delete();
	}
}

// Original: 0x419513 713
short CHelpTextFile::GetCount(short nKind)
{
	CString strMsg;						// [ebp-0x228]  EH state 0
	CFile file;							// [ebp-0x240]  EH state 1
	CFileException e;					// [ebp-0x20]   EH state 2
	char szCode[256];					// [ebp-0x220]
	char* p3;							// [ebp-0x224]
	short nLen;							// [ebp-0x22c]
	char szPath0[256];					// [ebp-0x120]
	DWORD dwFlag;						// [ebp-0x230]
	// frame temporaries: return values [ebp-0x244] / [ebp-0x248] / [ebp-0x24c],
	// switch temps [ebp-0x254] / [ebp-0x258]

	GetModuleFileName(NULL, szCode, 0xff);
	p3 = strrchr(szCode, '\\');
	nLen = p3 - szCode;
	strncpy(szPath0, szCode, nLen);
	szPath0[nLen] = 0;
	if (nKind == HELP_KIND_DAS) {
		strcat(szPath0, "\\dashlp.txt");
		// UNSURE (original bug, reproduced): &e is not passed to Open, so e.m_cause is always
		// the constructor's 'none' and the "Not Found" text is never chosen.
		if (!file.Open(szPath0, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "DAS HELP File Not Found!";
				break;
			default:
				strMsg = "DAS_HELP File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else {
		strcat(szPath0, "\\catshlp.txt");
		if (!file.Open(szPath0, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "CATS HELP File Not Found!";
				break;
			default:
				strMsg = "CATS HELP File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	}
	dwFlag = file.GetLength();
	file.Close();
	return (short)(dwFlag / sizeof(HELP_REC));
}

// Original: 0x4197e0 46  CHelpTextFile::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x419810 126  CFileException::CFileException(int, LONG, LPCTSTR) (inline from afx.inl, COMDAT; from 'CFileException e;' in GetCount)
// Original: 0x419890 28  CException::~CException (implicit, COMDAT)
// Original: 0x4198b0 43  CException::`scalar deleting destructor' (COMDAT)
// Original: 0x4198e0 43  CFileException::`scalar deleting destructor' (COMDAT)
// Original: 0x419910 84  CFileException::~CFileException (implicit, COMDAT)
