// DownloadTimingDlg.cpp : implementation file (CDownloadTimingDlg)
//
// Matching source, TU #12 (0x40ae80-0x40b86f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "SaveDataDlg.h"		// g_bDataListShown, g_nGroupCount
#include "DownloadTimingDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// g_bDataListShown (0x460548, was g_bDataListShown here) and g_nGroupCount (0x46054c) were
// defined here; integration.md 3.3 moves them to SaveDataDlg.cpp (TU #42).

/////////////////////////////////////////////////////////////////////////////
// CDownloadTimingDlg dialog


// Original: 0x40ae80 152
CDownloadTimingDlg::CDownloadTimingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDownloadTimingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDownloadTimingDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


// Original: 0x40af18 117
void CDownloadTimingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDownloadTimingDlg)
	DDX_Control(pDX, IDC_DOWN_TIMING, m_progress);
	DDX_Control(pDX, IDC_DATA_LIST, m_list);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_btnDisplay);
	DDX_Control(pDX, IDC_GO, m_btnGo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDownloadTimingDlg, CDialog)
	//{{AFX_MSG_MAP(CDownloadTimingDlg)
	ON_BN_CLICKED(IDC_GO, OnGo)
	ON_BN_CLICKED(IDC_DISPLAY_DATA, OnDisplayData)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x4504a0, entries 0x4504a8) emits, at its position:
// Original: 0x40af8d 10  CDownloadTimingDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x40af97 16  CDownloadTimingDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CDownloadTimingDlg message handlers

// Original: 0x40afa7 205
BOOL CDownloadTimingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_bDataListShown = FALSE;
	m_progress.SetRange(0, 100);
	m_list.ShowWindow(SW_HIDE);
	m_btnDisplay.ShowWindow(SW_HIDE);

	CString str;						// [ebp-0x10]  EH state 0 (FuncInfo 0x453960, maxState 1)
	m_list.ResetContent();
	str.Format(" === Down Timing Data List ===");
	m_list.InsertString(-1, str);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x40b074 1330
// Writes the sync type / polarity / H and V frequency of every PRE timing to the five chassis
// preset registers (chs timing.nPresetReg), with each group's arg B set to the timing number.
int CDownloadTimingDlg::DownloadPresetTimings()
{
	int iProg;							// [ebp-0x30]
	int status;							// [ebp-0x2c]
	int i;								// [ebp-0x24]  PRE timing
	short nVal[5];						// [ebp-0x18]
	int lG;								// [ebp-0x34]
	ECS_GROUP grpData;						// [ebp-0x54]  (GetGroup temporary at [ebp-0x74])
	int k;								// [ebp-0x28]
	short user;						// [ebp-0x20]  UNSURE (original behaviour): never set
	// frame temporary: return value [ebp-0x78]

	iProg = 0;
	CString str;						// [ebp-0x1c]  EH state 0 (FuncInfo 0x453988, maxState 1)

	m_progress.SetPos(iProg);
	m_list.ShowWindow(SW_HIDE);
	m_progress.ShowWindow(SW_SHOW);

	status = g_pEcs->WriteReg(g_chsItems[15], 0, 1);
	str.Format("E_umt?:%-15s", g_pEcs->GetRegName(g_chsItems[15]));
	m_list.InsertString(-1, str);

	for (i = 0; i < g_mdlBlock->nPre; i++) {
		iProg += 5;
		m_progress.SetPos(iProg);
		str.Format("Mode = %-5d", i);
		m_list.InsertString(-1, str);

		nVal[0] = g_mdlBlock->pre[i].cSyncType;
		nVal[1] = g_mdlBlock->pre[i].cFlag1;
		nVal[2] = g_mdlBlock->pre[i].cFlag2;
		nVal[3] = (short)((g_mdlBlock->pre[i].fHFreq + 0.0005) * 10.0);
		nVal[4] = (short)((g_mdlBlock->pre[i].fVFreq + 0.0005) * 100.0);

		g_nGroupCount = g_pEcs->GetGroupCount();
		for (lG = 0; lG < g_nGroupCount; lG++) {
			grpData = g_pEcs->GetGroup(lG);
			if (grpData.nArgBSource == 0)
				continue;
			grpData.cArgB = i;
			g_pEcs->SetGroup(lG, grpData);
		}

		for (k = 0; k < 5; k++) {
			status = g_pEcs->WriteReg(g_chsBlock->timing.nPresetReg[k], nVal[k], 0);
			str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(g_chsBlock->timing.nPresetReg[k]),
				nVal[k], nVal[k]);
			m_list.InsertString(-1, str);
		}
	}

	m_progress.SetPos(90);
	m_list.InsertString(-1, "");

	status = g_pEcs->WriteReg(g_chsItems[3], g_mdlBlock->nPre, 1);
	str.Format("N_Fact?:%-15s:%-5d", g_pEcs->GetRegName(g_chsItems[3]), g_mdlBlock->nPre);
	m_list.InsertString(-1, str);

	if (g_nEcsType == 2) {
		status = g_pEcs->WriteReg(g_chsItems[13], 0, 1);
		// UNSURE (original behaviour, reproduced): logs the name of item 10, not of item 13.
		str.Format("Restore?:%-15s", g_pEcs->GetRegName(g_chsItems[10]));
		m_list.InsertString(-1, str);
	}

	status = g_pEcs->WriteReg(g_chsItems[6], g_mdlBlock->nPre, 1);
	str.Format("N_User ?:%-15s:%-5d", g_pEcs->GetRegName(g_chsItems[6]), user);
	m_list.InsertString(-1, str);

	status = g_pEcs->WriteReg(g_chsItems[10], 0, 1);
	str.Format("S_save ?:%-15s", g_pEcs->GetRegName(g_chsItems[10]));
	m_list.InsertString(-1, str);

	Sleep(200);
	m_progress.SetPos(100);
	Sleep(500);
	m_progress.ShowWindow(SW_HIDE);
	m_btnGo.ShowWindow(SW_HIDE);
	if (g_bDebug)
		m_btnDisplay.ShowWindow(SW_SHOW);
	else
		m_btnDisplay.ShowWindow(SW_HIDE);

	return TRUE;
}

// Original: 0x40b5a6 19
void CDownloadTimingDlg::OnGo()
{
	DownloadPresetTimings();
}

// Original: 0x40b5b9 74
void CDownloadTimingDlg::OnDisplayData()
{
	if (g_bDataListShown) {
		m_list.ShowWindow(SW_HIDE);
		g_bDataListShown = FALSE;
	} else {
		m_list.ShowWindow(SW_SHOW);
		g_bDataListShown = TRUE;
	}
}

// Original: 0x40b603 19
void CDownloadTimingDlg::OnOK()
{
	CDialog::OnOK();
}

// Original: 0x40b616 209  (no callers)
// Returns the model's MPU_DATA default for chassis item 6: the page is the count of single-page
// .std blocks (byRows == 0) up to the one whose register block matches the item's high byte.
short CDownloadTimingDlg::GetMpuData()
{
	short nPage;						// [ebp-0x4]
	short nReg;							// [ebp-0x8]
	short nNo;						// [ebp-0x14]
	short nIndex;						// [ebp-0xc]
	short i4;							// [ebp-0x10]

	nPage = -1;
	nReg = g_chsBlock->items.nReg[6];
	nNo = (nReg >> 8) & 0xff;
	nIndex = nReg & 0xff;
	for (i4 = 0; i4 < g_stdBlock->nBlockCount; i4++) {
		if (g_stdBlock->block[i4].byRows == 0) {
			nPage++;
			if (nNo == g_stdBlock->block[i4].byBlock)
				break;
		}
	}
	return g_mdlBlock->mpuData[nPage].nValue[nIndex];
}

// Original: 0x40b6f0 43  CDownloadTimingDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x40b720 129 CDownloadTimingDlg::~CDownloadTimingDlg (implicit, COMDAT)
// Original: 0x40b7b0 31  CProgressCtrl::CProgressCtrl (afxcmn.inl inline, COMDAT)
// Original: 0x40b7d0 43  CProgressCtrl::`scalar deleting destructor' (COMDAT)
// Original: 0x40b800 56  CProgressCtrl::SetRange(short, short) (afxcmn.inl inline, COMDAT)
// Original: 0x40b840 37  CProgressCtrl::SetPos(int) (afxcmn.inl inline, COMDAT)
