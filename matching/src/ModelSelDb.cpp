// ModelSelDb.cpp : implementation of the CModelDb class (model database)
//
// Matching source, TU #31 (0x424730-0x42589f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "ModelSelDb.h"

/////////////////////////////////////////////////////////////////////////////
// CModelDb

// Original: 0x424730 23
CModelDb::CModelDb()
{
}

// Original: 0x424747 20
CModelDb::~CModelDb()
{
}

// Original: 0x42475b 781
// The file is chosen by the service key (srvkey.key found = mdlsel.sel, else mdlsel.ins);
// nKind is not used.
short CModelDb::GetCount(short nKind)
{
	CString strMsg;						// [ebp-0x234]  EH state 0
	CFile file;							// [ebp-0x24c]  EH state 1
	CServiceKey key;					// [ebp-0x12c]  EH state 2
	CFileException e;					// [ebp-0x28]   EH state 3
	char szExe2[256];					// [ebp-0x22c]
	char* p1;							// [ebp-0x230]
	short nLen;							// [ebp-0x238]
	char szPathNo[256];					// [ebp-0x128]
	char szKey1[8];						// [ebp-0x14]  UNSURE: size (5..8 give the same frame; 5 bytes are read)
	DWORD dwFlag;						// [ebp-0x23c]
	// frame temporaries: return values [ebp-0x250] / [ebp-0x254] / [ebp-0x258],
	// switch temps [ebp-0x260] / [ebp-0x264]

	GetModuleFileName(NULL, szExe2, 0xff);
	p1 = strrchr(szExe2, '\\');
	nLen = p1 - szExe2;
	strncpy(szPathNo, szExe2, nLen);
	szPathNo[nLen] = 0;
	if (key.FindKeyFile(szKey1) == 1) {
		// UNSURE (original bug, reproduced): &e is not passed to Open, so e.m_cause stays 'none'
		// and the "Not Found" text is never chosen (same in all six Open calls of this TU).
		strcat(szPathNo, "\\mdlsel.sel");
		if (!file.Open(szPathNo, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "DB(MASTER) File Not Found!";
				break;
			default:
				strMsg = "DB(MASTER) File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	} else {
		strcat(szPathNo, "\\mdlsel.ins");
		if (!file.Open(szPathNo, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strMsg = "DB(INSTALL) File Not Found!";
				break;
			default:
				strMsg = "DB(INSTALL) File Err!";
				break;
			}
			AfxMessageBox(strMsg);
			return -1;
		}
	}
	dwFlag = file.GetLength();
	file.Close();
	return (short)(dwFlag / sizeof(MODEL_REC));
}

// Original: 0x424a68 832
// nKind is not used (see GetCount).
short CModelDb::Read(MODEL_REC* pRec, short nCount, short nKind)
{
	CFile file;							// [ebp-0x24c]  EH state 0
	CServiceKey key4;					// [ebp-0x130]  EH state 1
	CFileException e;					// [ebp-0x28]   EH state 2
	CString strTmp;						// [ebp-0x238]  EH state 3
	char szExeNum[256];					// [ebp-0x230]
	char* point;							// [ebp-0x234]
	short nLen5;							// [ebp-0x23c]
	char szPathData[256];					// [ebp-0x12c]
	char szKey1[8];						// [ebp-0x14]  UNSURE: size
	short i;							// [ebp-0x2c]
	// frame temporaries: return values [ebp-0x250] / [ebp-0x254] / [ebp-0x258],
	// switch temps [ebp-0x260] / [ebp-0x264]

	GetModuleFileName(NULL, szExeNum, 0xff);
	point = strrchr(szExeNum, '\\');
	nLen5 = point - szExeNum;
	strncpy(szPathData, szExeNum, nLen5);
	szPathData[nLen5] = 0;
	if (key4.FindKeyFile(szKey1) == 1) {
		strcat(szPathData, "\\mdlsel.sel");
		if (!file.Open(szPathData, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strTmp = "DB(MASTER) File Not Found!";
				break;
			default:
				strTmp = "DB(MASTER) File Err!";
				break;
			}
			AfxMessageBox(strTmp);
			return -1;
		}
	} else {
		strcat(szPathData, "\\mdlsel.ins");
		if (!file.Open(szPathData, CFile::modeRead)) {
			switch (e.m_cause) {
			case CFileException::fileNotFound:
				strTmp = "DB(INSTALL) File Not Found!";
				break;
			default:
				strTmp = "DB(INSTALL) File Err!";
				break;
			}
			AfxMessageBox(strTmp);
			return -1;
		}
	}
	for (i = 0; i < nCount; i++) {
		if (file.Read(&pRec[i], sizeof(MODEL_REC)) < sizeof(MODEL_REC))
			break;
	}
	file.Close();
	return 1;
}

// Original: 0x424da8 2747  (no callers except the lookup editor 0x423acc)
// Writes every record that has any field set; the strings are encoded in place for the
// write and decoded again afterwards (decode length = strlen of the encoded text).
short CModelDb::Write(MODEL_REC* pRec, short nCount, short nKind)
{
	CFile file;							// [ebp-0x248]  EH state 0
	CNibbleCodec codec;					// [ebp-0x10]   EH state 1
	CServiceKey key4;					// [ebp-0x12c]  EH state 2 (constructed, never used)
	CFileException nRet;					// [ebp-0x24]   EH state 3
	CString strTmp;						// [ebp-0x234]  EH state 4
	char szExeNum[256];					// [ebp-0x22c]
	char* point;							// [ebp-0x230]
	short nLen5;							// [ebp-0x238]
	char szPathData[256];					// [ebp-0x128]
	short i;							// [ebp-0x28]
	// frame temporaries: return values [ebp-0x24c] / [ebp-0x250] / [ebp-0x254],
	// switch temps [ebp-0x25c] / [ebp-0x260]

	GetModuleFileName(NULL, szExeNum, 0xff);
	point = strrchr(szExeNum, '\\');
	nLen5 = point - szExeNum;
	strncpy(szPathData, szExeNum, nLen5);
	szPathData[nLen5] = 0;
	if (nKind == MODELDB_MASTER) {
		strcat(szPathData, "\\mdlsel.sel");
		if (!file.Open(szPathData, CFile::modeCreate | CFile::modeWrite)) {
			switch (nRet.m_cause) {
			case CFileException::fileNotFound:
				strTmp = "DB(MASTER) File Not Found!";
				break;
			default:
				strTmp = "DB(MASTER) File Err!";
				break;
			}
			AfxMessageBox(strTmp);
			return -1;
		}
	} else {
		strcat(szPathData, "\\mdlsel.ins");
		if (!file.Open(szPathData, CFile::modeCreate | CFile::modeWrite)) {
			switch (nRet.m_cause) {
			case CFileException::fileNotFound:
				strTmp = "DB(INSTALL) File Not Found!";
				break;
			default:
				strTmp = "DB(INSTALL) File Err!";
				break;
			}
			AfxMessageBox(strTmp);
			return -1;
		}
	}
	for (i = 0; i < nCount; i++) {
		if (pRec[i].szName[0] != 0) {
			codec.Encode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Encode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Encode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Encode(pRec[i].szDesc, strlen(pRec[i].szDesc));
			file.Write(&pRec[i], sizeof(MODEL_REC));
			codec.Decode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Decode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Decode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Decode(pRec[i].szDesc, strlen(pRec[i].szDesc));
		} else if (pRec[i].szMdlFile[0] != 0) {
			codec.Encode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Encode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Encode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Encode(pRec[i].szDesc, strlen(pRec[i].szDesc));
			file.Write(&pRec[i], sizeof(MODEL_REC));
			codec.Decode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Decode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Decode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Decode(pRec[i].szDesc, strlen(pRec[i].szDesc));
		} else if (pRec[i].szCatsProc[0] != 0) {
			codec.Encode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Encode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Encode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Encode(pRec[i].szDesc, strlen(pRec[i].szDesc));
			file.Write(&pRec[i], sizeof(MODEL_REC));
			codec.Decode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Decode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Decode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Decode(pRec[i].szDesc, strlen(pRec[i].szDesc));
		} else if (pRec[i].nCya != 0) {
			file.Write(&pRec[i], sizeof(MODEL_REC));
		} else if (pRec[i].nCus != 0) {
			file.Write(&pRec[i], sizeof(MODEL_REC));
		} else if (pRec[i].nComType != 0) {
			file.Write(&pRec[i], sizeof(MODEL_REC));
		} else if (pRec[i].nMai != 0) {
			file.Write(&pRec[i], sizeof(MODEL_REC));
		} else if (pRec[i].szDesc[0] != 0) {
			codec.Encode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Encode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Encode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Encode(pRec[i].szDesc, strlen(pRec[i].szDesc));
			file.Write(&pRec[i], sizeof(MODEL_REC));
			codec.Decode(pRec[i].szName, strlen(pRec[i].szName));
			codec.Decode(pRec[i].szMdlFile, strlen(pRec[i].szMdlFile));
			codec.Decode(pRec[i].szCatsProc, strlen(pRec[i].szCatsProc));
			codec.Decode(pRec[i].szDesc, strlen(pRec[i].szDesc));
		}
	}
	file.Close();
	return 1;
}

// Original: 0x425870 46  CModelDb::`scalar deleting destructor' (compiler-generated COMDAT, no source)
