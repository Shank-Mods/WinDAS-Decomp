// PassKey.cpp : implementation of the CServiceKey class
//
// Matching source, TU #35 (0x42a140-0x42a4df). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "PassKey.h"

/////////////////////////////////////////////////////////////////////////////
// CServiceKey

// Original: 0x42a140 23
CServiceKey::CServiceKey()
{
}

// Original: 0x42a157 20
CServiceKey::~CServiceKey()
{
}

// Original: 0x42a16b 360  (+ continuation 0x42a2d3 402; names.tsv: FindServiceKeyFile; the code runs on through
// 0x42a2d3 "FindServiceKeyFile2" (second loop), catch 0x42a41c and the shared epilogue to 0x42a4a8)
// Looks for <fixed drive>:\windows\system\srvkey.key on every fixed drive (the first drive whose
// windows\system folder exists decides); reads 5 bytes into pKey and decodes the first 4.
// Returns 1 if read, -1 otherwise.
short CServiceKey::FindKeyFile(char* pKey)
{
	CFileFind finder;					// [ebp-0x158]  EH state 0
	CNibbleCodec codec;					// [ebp-0x138]  EH state 1
	char szRootDir[8];						// [ebp-0x260]  "X:\"  UNSURE: size (5..8 give the same frame)
	char szDriveStr[255];					// [ebp-0x258]  GetLogicalDriveStrings buffer
	short nCount;						// [ebp-0x13c]
	short idx;							// [ebp-0x14]
	char szLetter[256];				// [ebp-0x134]  drive letters only
	char szPath[32];					// [ebp-0x34]
	// frame temporaries: return values [ebp-0x278] / [ebp-0x27c] / [ebp-0x280] (catch) /
	// [ebp-0x284], switch temp [ebp-0x28c], CFile ctor result [ebp-0x290]

	if (GetLogicalDriveStrings(0xff, szDriveStr)) {
		nCount = 0;
		for (idx = 0; idx < sizeof(szDriveStr); idx++) {	// unsigned compare (jae) in the original
			if (szDriveStr[idx] != 0) {
				if (isalpha(szDriveStr[idx])) {
					szLetter[nCount] = szDriveStr[idx];
					nCount++;
				}
			} else {
				idx++;
				if (szDriveStr[idx] == 0) {			// double NUL ends the list
					szLetter[nCount] = 0;
					break;
				}
				idx--;
			}
		}
	} else {
		return -1;
	}

	for (idx = 0; idx < nCount; idx++) {
		szRootDir[0] = szLetter[idx];
		szRootDir[1] = 0;
		strcat(szRootDir, ":\\");
		switch (GetDriveType(szRootDir)) {
		case DRIVE_FIXED:
			strcpy(szPath, szRootDir);
			strcat(szPath, "windows\\system");
			if (finder.FindFile(szPath, 0) == TRUE) {
				strcat(szPath, "\\srvkey.key");
				try {							// EH state 2
					CFile file(szPath, CFile::modeRead);	// [ebp-0x270]  EH state 3
					file.Read(pKey, 5);
					file.Close();
					codec.Decode(pKey, 4);
					return 1;
				}
				catch (CFileException* e) {		// [ebp-0x274]
					e->Delete();
					return -1;
				}
			}
			break;
		}
	}
	return -1;
}

// Original: 0x42a4b0 46  CServiceKey::`scalar deleting destructor' (compiler-generated COMDAT, no source)
