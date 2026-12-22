// Release.cpp : implementation of the CReleaseFile class
//
// Matching source, TU #41 (0x439d50-0x43ab7f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// All files are opened by bare name, i.e. in the current directory.

#include "stdafx.h"
#include "Release.h"

/////////////////////////////////////////////////////////////////////////////
// CReleaseFile

// Original: 0x439d50 23
CReleaseFile::CReleaseFile()
{
}

// Original: 0x439d67 20
CReleaseFile::~CReleaseFile()
{
}

// Original: 0x439d7b 576  (names.tsv: ReadReleaseRecords)
// Reads the header into pRec[0], then nCount records at a 0x33-byte stride (0x34 bytes each).
short CReleaseFile::Read(REL_REC* pRec, short nKind, short nCount)
{
	CString strMsg;						// [ebp-0x28]  EH state 0
	CFile file;							// [ebp-0x38]  EH state 1
	CFileException e;					// [ebp-0x20]  EH state 2
	short i;							// [ebp-0x24]
	// frame temporaries: return values [ebp-0x3c] / [ebp-0x40] / [ebp-0x44] / [ebp-0x48],
	// switch temps [ebp-0x50] / [ebp-0x54]

	// UNSURE (original bug, reproduced): &e is not passed to Open here (GetCount passes it),
	// so the "Not Found" text is never chosen.
	if (nKind == REL_KIND_WINDAS) {
		if (!file.Open("windas.rls", CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "RELEASE File Not Found!";
				break;
			default:
				strMsg = "RELEASE File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else if (nKind == REL_KIND_WINCAT) {
		if (!file.Open("wincat.rls", CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "RELEASE File Not Found!";
				break;
			default:
				strMsg = "RELEASE File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else {
		return -1;
	}
	file.Read(pRec, REL_FILE_RECSIZE);		// header, overwritten below
	for (i = 0; i < nCount; i++)
		file.Read(&pRec[i], REL_FILE_RECSIZE);
	file.Close();
	return 1;
}

// Original: 0x439fbb 530  (names.tsv: GetReleaseCount)
// Number of release records after the header, or -1.
short CReleaseFile::GetCount(short nKind)
{
	CString strMsg;						// [ebp-0x24]  EH state 0
	CFile file;							// [ebp-0x38]  EH state 1
	CFileException e;					// [ebp-0x20]  EH state 2
	DWORD nLen;						// [ebp-0x28]
	// frame temporaries: return values [ebp-0x3c] / [ebp-0x40] / [ebp-0x44] / [ebp-0x48],
	// switch temps [ebp-0x50] / [ebp-0x54]

	if (nKind == REL_KIND_WINDAS) {
		if (!file.Open("windas.rls", CFile::modeRead, &e)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "Release Version File Not Found!";
				break;
			default:
				strMsg = "Release Version File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else if (nKind == REL_KIND_WINCAT) {
		if (!file.Open("wincat.rls", CFile::modeRead, &e)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "Release Version File Not Found!";
				break;
			default:
				strMsg = "Release Version File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else {
		return -1;
	}
	nLen = file.GetLength();
	file.Close();
	return (short)(nLen / REL_FILE_RECSIZE - 1);
}

// Original: 0x43a1cd 969  (names.tsv: WriteReleaseRecords; no callers)
// Rewrites the release file (and serv.exp for WinDAS) with a new header {nCount + 1, now}.
short CReleaseFile::Write(REL_REC* pRec, short nKind, short nCount)
{
	CString strMsg;						// [ebp-0x3c]  EH state 0
	CFile file;							// [ebp-0x80]  EH state 1
	CFile fileExp;						// [ebp-0x38]  EH state 2
	CFileException e;					// [ebp-0x20]  EH state 3
	int nHeader[13];					// [ebp-0x70]  only [0..5] are set; the rest is stack garbage
	short i;							// [ebp-0x24]
	// frame temporaries: return values [ebp-0x84] .. [ebp-0x94], switch temps [ebp-0x9c] .. [ebp-0xa4]

	if (nKind == REL_KIND_WINDAS) {
		if (!file.Open("windas.rls", CFile::modeCreate | CFile::modeWrite, &e)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "Release Version File Not Found!";
				break;
			default:
				strMsg = "Release Version File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
		if (!fileExp.Open("serv.exp", CFile::modeCreate | CFile::modeWrite, &e)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "Expert File Not Found!";
				break;
			default:
				strMsg = "Expert File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else if (nKind == REL_KIND_WINCAT) {
		if (!file.Open("wincat.rls", CFile::modeCreate | CFile::modeWrite, &e)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "Release Version File Not Found!";
				break;
			default:
				strMsg = "Release Version File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else {
		return -1;
	}
	nHeader[0] = nCount + 1;
	CTime t3 = CTime::GetTickCount();	// [ebp-0x28]  constructed in place (&t is the hidden return slot)
	nHeader[1] = t3.GetYear();
	nHeader[2] = t3.GetMonth();
	nHeader[3] = t3.GetDay();
	nHeader[4] = t3.GetHour();
	nHeader[5] = t3.GetMinute();
	file.Write(nHeader, REL_FILE_RECSIZE);
	if (nKind == REL_KIND_WINDAS) {
		fileExp.Write(nHeader, REL_FILE_RECSIZE);
		fileExp.Close();
	}
	for (i = 0; i < nCount; i++)
		file.Write(&pRec[i], REL_FILE_RECSIZE);
	file.Close();
	return 1;
}

// Original: 0x43a596 236  (names.tsv: GetLastReleaseInfo; no callers)
// Copies the newest release record's three strings to pOut.
// UNSURE (original bug, reproduced): returns -1 on every path, success included.
short CReleaseFile::GetLastInfo(REL_REC* pOut, short nKind)
{
	short nCount;						// [ebp-0x4]
	REL_REC* pRec0;						// [ebp-0x8]

	nCount = GetCount(nKind);
	if (nCount > 0) {
		pRec0 = (REL_REC*)calloc(nCount, REL_FILE_RECSIZE);
		if (pRec0 != NULL) {
			if (Read(pRec0, nKind, nCount) != -1) {
				// pointer arithmetic, not pRec0[nCount - 1]: that compiles to sub ecx,1 before the imul.
				strcpy(pOut->szVersion, (pRec0 + nCount - 1)->szVersion);
				strcpy(pOut->szAuthor, (pRec0 + nCount - 1)->szAuthor);
				strcpy(pOut->szDate, (pRec0 + nCount - 1)->szDate);
				free(pRec0);
			} else {
				free(pRec0);
				return -1;
			}
		} else {
			return -1;
		}
	}
	return -1;
}

// Original: 0x43a682 1063
// 1 if the first six ints of serv.exp equal those of windas.rls's header, else -1.
short CReleaseFile::CheckExpertFile()
{
	CFile file;							// [ebp-0xac]  EH state 0
	CFile fileExp;						// [ebp-0x64]  EH state 1
	CFileException e1;					// [ebp-0x54]  EH state 2
	CString strMsg0;						// [ebp-0x68]  EH state 3
	int nMsg[13];						// [ebp-0x9c]
	int nExp[13];						// [ebp-0x40]
	// frame temporaries: return values [ebp-0xb0] .. [ebp-0xd0], switch temps [ebp-0xd8] / [ebp-0xdc]

	if (!file.Open("windas.rls", CFile::modeRead, &e1)) {
		switch (e1.m_cause) {
		case CFileException::fileNotFound:
			strMsg0 = "Release Version File Not Found!";
			break;
		default:
			strMsg0 = "Release Version File Err!";
			break;
		}
		AfxMessageBox(strMsg0);
		return -1;
	}
	if (!fileExp.Open("serv.exp", CFile::modeRead, &e1)) {
		switch (e1.m_cause) {
		case CFileException::fileNotFound:
			strMsg0 = "Expert File Not Found!";
			break;
		default:
			strMsg0 = "Expert File Err!";
			break;
		}
		return -1;
	}
	file.Read(nMsg, REL_FILE_RECSIZE);
	fileExp.Read(nExp, REL_FILE_RECSIZE);
	file.Close();
	fileExp.Close();
	if (nMsg[0] != nExp[0])
		return -1;
	if (nMsg[1] != nExp[1])
		return -1;
	if (nMsg[2] != nExp[2])
		return -1;
	if (nMsg[3] != nExp[3])
		return -1;
	if (nMsg[4] != nExp[4])
		return -1;
	if (nMsg[5] != nExp[5])
		return -1;
	return 1;
}

// Original: 0x43aab0 46  CReleaseFile::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x43aae0 29  CTime::GetYear (inline from afx.inl, COMDAT)
// Original: 0x43ab00 27  CTime::GetMonth (inline, COMDAT)
// Original: 0x43ab20 24  CTime::GetDay (inline, COMDAT)
// Original: 0x43ab40 24  CTime::GetHour (inline, COMDAT)
// Original: 0x43ab60 24  CTime::GetMinute (inline, COMDAT)
