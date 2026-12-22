// Message.cpp : implementation of the CMsgFile class
//
// Matching source, TU #28 (0x4215b0-0x42234f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// The three readers use the MFC TRY / CATCH / END_CATCH macros (not C++ try/catch): the
// AFX_EXCEPTION_LINK local, its inline dtor COMDAT 0x422340 (AfxTryCleanup) and the
// '_afxExceptionLink.m_pException = e' store at the top of each catch block show it.

#include "stdafx.h"
#include "Message.h"

// Original: 0x4215b0 15  $E1 (g_msgFileNames: call $E2; call $E3) (compiler-generated, no source)
// Original: 0x4215bf 395  $E2 (26 CString(LPCTSTR) ctor calls) (compiler-generated)
// Original: 0x42174a 18  $E3 (atexit($E4)) (compiler-generated)
// Original: 0x42175c 24  $E4 (`eh vector destructor iterator'(g_msgFileNames, 4, 26, ~CString)) (compiler-generated)
CString g_msgFileNames[26] = {						// 0x45fe80
	"windas_a.msg", "windas_b.msg", "windas_c.msg", "windas_d.msg", "windas_e.msg",
	"windas_f.msg", "windas_g.msg", "windas_h.msg", "windas_i.msg", "windas_j.msg",
	"windas_k.msg", "windas_l.msg", "windas_m.msg", "windas_n.msg", "windas_o.msg",
	"windas_p.msg", "windas_q.msg", "windas_r.msg", "windas_s.msg", "windas_t.msg",
	"windas_u.msg", "windas_v.msg", "windas_w.msg", "windas_x.msg", "windas_y.msg",
	"windas_z.msg"
};

/////////////////////////////////////////////////////////////////////////////
// CMsgFile

// Original: 0x421774 23
CMsgFile::CMsgFile()
{
}

// Original: 0x42178b 20
CMsgFile::~CMsgFile()
{
}

// Original: 0x42179f 460  (no callers; + catch 0x42196b, epilogue 0x4219bc "FUN_004219bc")
short CMsgFile::ReadAllLines(CString* pLines)
{
	CString strPath;					// [ebp-0x11c]  EH state 0
	DWORD nSizeNo;						// [ebp-0x118]
	char szDir[256];					// [ebp-0x114]
	short nCount0;						// [ebp-0x14]
	// frame temporaries: operator+ results [ebp-0x140] (state 1) / [ebp-0x144] (state 2) and
	// their pointer copies [ebp-0x154..0x160]; AFX_EXCEPTION_LINK [ebp-0x124] (state 3, try 4);
	// CStdioFile [ebp-0x138] (state 5); return copies [ebp-0x148] / [ebp-0x14c]; e [ebp-0x13c]

	nSizeNo = 0xfe;
	GetCurrentDirectory(nSizeNo, szDir);
	strPath = szDir;
	strPath = strPath + "\\WINDAS\\MSG\\";
	strPath = strPath + "windas_0.msg";
	nCount0 = 0;
	TRY
	{
		CStdioFile file(strPath, CFile::modeRead);
		// UNSURE (original behaviour): no bound on the caller's CString array.
		while (file.ReadString(*pLines)) {
			pLines++;
			nCount0++;
		}
		return nCount0;
	}
	CATCH(CFileException, e)
	{
		AfxMessageBox("File OPEN ERR(windas_0.msg)");
		return 0;
	}
	END_CATCH
}

// Original: 0x4219cf 720  (no callers; + catch 0x421c9f, epilogue 0x421d95 "FUN_00421d95")
// Lists the message numbers ("$<n>:" lines) of table nTable into pNumbers, 4 bytes apart.
short CMsgFile::FindLine(short nTable, char* pNumbers)
{
	CString strItem;					// [ebp-0x22c]  EH state 0 (path, then each line)
	CString strMsg3;						// [ebp-0x14]   EH state 1
	DWORD nPos;						// [ebp-0x124]
	char szDir[256];					// [ebp-0x118]
	short nCol;						// [ebp-0x18]
	short j;							// [ebp-0x120]
	char szLine3[256];					// [ebp-0x228]
	short i;							// [ebp-0x11c]
	char num[4];						// [ebp-0x128]
	// frame temporaries: operator+ results [ebp-0x250] (2) / [ebp-0x254] (3) / catch [ebp-0x25c] (8),
	// [ebp-0x260] (9); AFX_EXCEPTION_LINK [ebp-0x234] (state 4, try 5); CStdioFile [ebp-0x248] (6);
	// return copies [ebp-0x258] / [ebp-0x264]; e [ebp-0x24c]
	// UNSURE: szNum's size (4 = the gap up to nSize); a number longer than 3 digits overruns it.

	nPos = 0xfe;
	GetCurrentDirectory(nPos, szDir);
	strItem = szDir;
	strItem = strItem + "\\WINDAS\\MSG\\";
	strItem = strItem + g_msgFileNames[nTable];
	nCol = 0;
	TRY
	{
		CStdioFile file(strItem, CFile::modeRead);
		while (file.ReadString(strItem)) {
			j = 0;
			strcpy(szLine3, strItem);
			if (szLine3[0] == '$') {
				for (i = 1; i < 10; i++) {
					if (szLine3[i] == ':') {
						num[j] = 0;
						nCol++;
						strcpy(pNumbers, num);
						pNumbers += 4;
						break;
					}
					num[j] = szLine3[i];
					j++;
				}
			}
		}
		return nCol;
	}
	CATCH(CFileException, e)
	{
		strMsg3 = "FILE OPEN ERR(";
		strMsg3 = strMsg3 + strItem + ")";
		AfxMessageBox(strMsg3);
		return 0;
	}
	END_CATCH
}

// Original: 0x421da8 1123  (+ catch 0x42220b, tail 0x4222c4 "FUN_004222c4")
// Appends the text of message nId of table nTable (its "$<nId>:" line and every line up to the
// next '$' line) to *pText (emptied first). The path is the exe folder, not the current folder.
void CMsgFile::LoadMsg(short nTable, short nId, CString* pText)
{
	CString strWork;					// [ebp-0x32c]  EH state 0 (path, then each line)
	CString strMsg3;						// [ebp-0x14]   EH state 1
	char szExeIdx[256];					// [ebp-0x224]
	char* pos;							// [ebp-0x328]
	short nPathSize;							// [ebp-0x330]
	char szDir[256];					// [ebp-0x114]
	short j;							// [ebp-0x11c]
	char szLine0[256];					// [ebp-0x324]
	short i;							// [ebp-0x118]
	char num[4];						// [ebp-0x124]
	short nId2;							// [ebp-0x120]
	// frame temporaries: operator+ results [ebp-0x354] (2) / [ebp-0x358] (3) / [ebp-0x35c] (7) /
	// [ebp-0x360] (8) / catch [ebp-0x364] (10), [ebp-0x368] (11); AFX_EXCEPTION_LINK [ebp-0x338]
	// (state 4, try 5); CStdioFile [ebp-0x34c] (6); e [ebp-0x350]
	// UNSURE: num's size (4 = the gap up to nId2).

	GetModuleFileName(NULL, szExeIdx, 0xff);
	pos = strrchr(szExeIdx, '\\');
	nPathSize = pos - szExeIdx;
	strncpy(szDir, szExeIdx, nPathSize);
	szDir[nPathSize] = 0;
	strWork = szDir;
	strWork = strWork + "\\WINDAS\\MSG\\";
	strWork = strWork + g_msgFileNames[nTable];
	pText->Empty();
	TRY
	{
		CStdioFile file(strWork, CFile::modeRead);
		while (file.ReadString(strWork)) {
			j = 0;
			strcpy(szLine0, strWork);
			if (szLine0[0] == '$') {
				for (i = 1; i < 10; i++) {
					if (szLine0[i] == ':') {
						num[j] = 0;
						// UNSURE: "%d" into a short as in the binary (sscanf writes 4 bytes; original bug, C4477).
						sscanf(num, "%d", &nId2);
						if (nId != nId2)
							break;
						*pText = *pText + strWork;
						while (file.ReadString(strWork)) {
							strcpy(szLine0, strWork);
							if (szLine0[0] == '$')
								return;
							*pText = *pText + strWork;
						}
						return;
					}
					num[j] = szLine0[i];
					j++;
				}
			}
		}
	}
	CATCH(CFileException, e)
	{
		strMsg3 = "FILE OPEN ERR(";
		strMsg3 = strMsg3 + strWork + ")";
		AfxMessageBox(strMsg3);
	}
	END_CATCH
}

// Original: 0x422310 46  CMsgFile::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x422340 16  AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK (inline from afx.h: AfxTryCleanup(); COMDAT)
