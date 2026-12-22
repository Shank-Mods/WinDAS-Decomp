// ModelSelDisp.cpp : implementation of the CModelDisplayTable class
//
// Matching source, TU #32 (0x4258a0-0x425f6f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "ModelSelDisp.h"

/////////////////////////////////////////////////////////////////////////////
// CModelDisplayTable

// Original: 0x4258a0 23
CModelDisplayTable::CModelDisplayTable()
{
}

// Original: 0x4258b7 20
CModelDisplayTable::~CModelDisplayTable()
{
}

// Original: 0x4258cb 32  (names.tsv: ModelDb_FreeDisplayTable)
void CModelDisplayTable::FreeTable(MODEL_ROW* pRow)
{
	if (pRow)
		free(pRow);
}

// Original: 0x4258eb 1610  (names.tsv: ModelDb_BuildDisplayTable)
// Returns the number of models (rows allocated into *ppRow), or -1.
// On a failed Read the rows stay allocated and pModel leaks (as in the original).
short CModelDisplayTable::BuildTable(MODEL_ROW** ppRow, short nKind)
{
	CNibbleCodec codec;					// [ebp-0x38]  EH state 0
	CMdlSelCya chs;						// [ebp-0x40]  EH state 1
	short nCusCount;							// [ebp-0x54]
	LOOKUP_REC* pCmm;					// [ebp-0x50]
	CMdlSelCus selCus;						// [ebp-0x4c]  EH state 2
	CMdlSelCmm cmm;						// [ebp-0x3c]  EH state 3
	CMdlSelMai cMain;						// [ebp-0x48]  EH state 4
	short nChs;							// [ebp-0x44]
	CModelDb modelDb;						// [ebp-0x34]  EH state 5
	short nSize;						// [ebp-0x10]
	MODEL_REC* pModelRec;					// [ebp-0x30]
	LOOKUP_REC* pVersion;					// [ebp-0x24]
	short row;							// [ebp-0x20]
	LOOKUP_REC* pCya;					// [ebp-0x14]
	short nCom;							// [ebp-0x1c]
	CUSTOMER_REC* pCus;					// [ebp-0x18]
	short nMain;							// [ebp-0x2c]
	short cnt;							// [ebp-0x28]
	// frame temporaries: return values [ebp-0x58] / [ebp-0x5c] / [ebp-0x60]

	nSize = modelDb.GetCount(nKind);
	if (nSize > 0) {
		pModelRec = (MODEL_REC*)calloc(nSize, sizeof(MODEL_REC));
		*ppRow = (MODEL_ROW*)calloc(nSize, sizeof(MODEL_ROW));
		if (modelDb.Read(pModelRec, nSize, nKind) == 1) {
			for (row = 0; row < nSize; row++) {
				codec.Decode(pModelRec[row].szName, 0x13);
				codec.Decode(pModelRec[row].szMdlFile, 9);
				codec.Decode(pModelRec[row].szCatsProc, 9);
				codec.Decode(pModelRec[row].szDesc, 0x27);
			}
		} else {
			return -1;
		}
	} else {
		return -1;
	}

	pCya = NULL;
	nChs = chs.GetCount();
	if (nChs > 0) {
		pCya = (LOOKUP_REC*)calloc(nChs, sizeof(LOOKUP_REC));
		chs.Read(pCya, nChs);
	}
	pCus = NULL;
	nCusCount = selCus.GetCount();
	if (nCusCount > 0) {
		pCus = (CUSTOMER_REC*)calloc(nCusCount, sizeof(CUSTOMER_REC));
		selCus.Read(pCus, nCusCount);
	}
	pCmm = NULL;
	nCom = cmm.GetCount();
	if (nCom > 0) {
		pCmm = (LOOKUP_REC*)calloc(nCom, sizeof(LOOKUP_REC));
		cmm.Read(pCmm, nCom);
	}
	pVersion = NULL;
	nMain = cMain.GetCount();
	if (nMain > 0) {
		pVersion = (LOOKUP_REC*)calloc(nMain, sizeof(LOOKUP_REC));
		cMain.Read(pVersion, nMain);
	}

	for (row = 0; row < nSize; row++) {
		strcpy((*ppRow)[row].szName, pModelRec[row].szName);
		strcpy((*ppRow)[row].szMdlFile, pModelRec[row].szMdlFile);
		strcpy((*ppRow)[row].szCatsProc, pModelRec[row].szCatsProc);
		strncpy((*ppRow)[row].szDesc, pModelRec[row].szDesc, 0x27);
		for (cnt = 0; cnt < nChs; cnt++) {
			if (pModelRec[row].nCya == pCya[cnt].nId) {
				strcpy((*ppRow)[row].szChassis, pCya[cnt].szText);
				break;
			}
		}
		for (cnt = 0; cnt < nCusCount; cnt++) {
			if (pModelRec[row].nCus == pCus[cnt].nId) {
				strcpy((*ppRow)[row].szCustomer, pCus[cnt].szText);
				break;
			}
		}
		for (cnt = 0; cnt < nCom; cnt++) {
			if (pModelRec[row].nComType == pCmm[cnt].nId) {
				strcpy((*ppRow)[row].szComType, pCmm[cnt].szText);
				break;
			}
		}
		for (cnt = 0; cnt < nMain; cnt++) {
			if (pModelRec[row].nMai == pVersion[cnt].nId) {
				strcpy((*ppRow)[row].szVersion, pVersion[cnt].szText);
				break;
			}
		}
	}

	free(pModelRec);
	free(pCya);
	free(pCus);
	free(pCmm);
	free(pVersion);
	return nSize;
}

// Original: 0x425f40 46  CModelDisplayTable::`scalar deleting destructor' (compiler-generated COMDAT, no source)
