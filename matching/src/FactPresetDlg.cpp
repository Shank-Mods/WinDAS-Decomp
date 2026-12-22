// FactPresetDlg.cpp : implementation of the CFactPresetDlg class (Fact_preset dialog, IDD 133)
//
// Matching source, TU #19 (0x410b60-0x4156df). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], disassembly / matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.
// Behaviour reference: src/core/dlgpreset/fact_preset_dlg.cpp (same addresses).

#include "stdafx.h"
#include "FactPresetDlg.h"
#include "ManualSgDlg.h"		// CManualSgDlg (SelectTiming, SG type 8)

/////////////////////////////////////////////////////////////////////////////
// Globals (.data 0x45fbb8-0x45fbf5)
// UNSURE: names; definition order assumed to follow the addresses.

// Original: 0x410b60 15 _StaticInit_g_fontFactPreset (compiler-generated dynamic initialiser)
// Original: 0x410b6f 15 _StaticCtor_g_fontFactPreset
// Original: 0x410b7e 18 _StaticAtexit_g_fontFactPreset
// Original: 0x410b90 15 _StaticDtor_g_fontFactPreset
CFont	g_fontFactPreset;
short	g_nMonitorMode = 0;
short	g_nPresetValue[8] = { 0 };
CBrush*	g_pFpBrushSel = NULL;
CBrush*	g_pFpBrushLabel = NULL;
CBrush*	g_pFpBrushStatic = NULL;
CBrush*	g_pFpBrushList = NULL;
CBrush*	g_pFpBrush4 = NULL;
CBrush*	g_pFpBrush3 = NULL;
CBrush*	g_pFpBrush2 = NULL;
CBrush*	g_pFpBrushDlg = NULL;
short	g_bSavePrompt = 0;

/////////////////////////////////////////////////////////////////////////////
// CFactPresetDlg dialog

// Original: 0x410b9f 1503
CFactPresetDlg::CFactPresetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFactPresetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFactPresetDlg)
	//}}AFX_DATA_INIT
	// Frame temporaries: the eight `new CBrush` results at [ebp-0x14]/[ebp-0x10] .. [ebp-0x4c]/[ebp-0x48]
	// (operator new result / copy) and [ebp-0x54] .. [ebp-0x70] (ctor result); `this` at [ebp-0x50].
	// UNSURE (original behaviour, reproduced): the font and brushes are globals, created again
	// (and the old brushes leaked) each time the dialog is constructed.
	g_fontFactPreset.CreateFont(15, 3, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, FF_MODERN, "Courier");
	g_pFpBrushDlg = new CBrush(RGB(0xf0, 0xdc, 0xb4));
	g_pFpBrush2 = new CBrush(RGB(0x64, 0xdc, 0xdc));
	g_pFpBrush3 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pFpBrush4 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pFpBrushList = new CBrush(RGB(0xc8, 0xff, 0xff));
	g_pFpBrushStatic = new CBrush(RGB(0xf0, 0xdc, 0xb4));
	g_pFpBrushLabel = new CBrush(RGB(0xfa, 0x64, 0x64));
	g_pFpBrushSel = new CBrush(RGB(0xff, 0, 0));
}

// Original: 0x41117e 1310
CFactPresetDlg::~CFactPresetDlg()
{
	// Frame temporaries: per delete, the pointer copies [ebp-0x14]/[ebp-0x10] .. [ebp-0x4c]/[ebp-0x48]
	// and the scalar deleting dtor result [ebp-0x54] .. [ebp-0x70].
	delete g_pFpBrushDlg;
	delete g_pFpBrush2;
	delete g_pFpBrush3;
	delete g_pFpBrush4;
	delete g_pFpBrushList;
	delete g_pFpBrushStatic;
	delete g_pFpBrushLabel;
	delete g_pFpBrushSel;
	g_fontFactPreset.DeleteObject();
}

// Original: 0x41169c 1155
void CFactPresetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFactPresetDlg)
	DDX_Control(pDX, IDC_TIMING, m_stTimingLbl);
	DDX_Control(pDX, IDC_RESTORE_1075, m_stRestoreLbl);
	DDX_Control(pDX, IDC_OK, m_stOkLbl);
	DDX_Control(pDX, IDC_SAVE_1074, m_stSaveLbl);
	DDX_Control(pDX, IDC_SAVE, m_btnSave);
	DDX_Control(pDX, IDC_RESTORE, m_btnRestore);
	DDX_Control(pDX, IDOK, m_btnOk);
	DDX_Control(pDX, IDC_EXT, m_stSync);
	DDX_Control(pDX, IDC_STATIC_1051, m_stModel);
	DDX_Control(pDX, IDC_STATIC_1048, m_stMarks);
	DDX_Control(pDX, IDC_REG8, m_stReg8);
	DDX_Control(pDX, IDC_REG7, m_stReg7);
	DDX_Control(pDX, IDC_REG6, m_stReg6);
	DDX_Control(pDX, IDC_REG5, m_stReg5);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_stReg4);
	DDX_Control(pDX, IDC_GO, m_stReg3);
	DDX_Control(pDX, IDC_DATA_LIST, m_stReg2);
	DDX_Control(pDX, IDC_REG1, m_stReg1);
	DDX_Control(pDX, IDC_SCROLLBAR_1009, m_scroll8);
	DDX_Control(pDX, IDC_SCROLLBAR_1008, m_scroll7);
	DDX_Control(pDX, IDC_SCROLLBAR_1007, m_scroll6);
	DDX_Control(pDX, IDC_SCROLLBAR_1006, m_scroll5);
	DDX_Control(pDX, IDC_SCROLLBAR_1005, m_scroll4);
	DDX_Control(pDX, IDC_SCROLLBAR_1004, m_scroll3);
	DDX_Control(pDX, IDC_SCROLLBAR_1003, m_scroll2);
	DDX_Control(pDX, IDC_SCROLLBAR_1002, m_scroll1);
	DDX_Control(pDX, IDC_STATIC_1028, m_stDispSize);
	DDX_Control(pDX, IDC_N0_KHZ, m_stHFreq);
	DDX_Control(pDX, IDC_N0_HZ, m_stVFreq);
	DDX_Control(pDX, IDC_MODE_NO, m_stModeNo);
	DDX_Control(pDX, IDC_STATIC_1029, m_stSigNo);
	DDX_Control(pDX, IDC_EDIT_1024, m_edit8);
	DDX_Control(pDX, IDC_EDIT_1022, m_edit7);
	DDX_Control(pDX, IDC_EDIT_1020, m_edit6);
	DDX_Control(pDX, IDC_EDIT_1018, m_edit5);
	DDX_Control(pDX, IDC_EDIT_1016, m_edit4);
	DDX_Control(pDX, IDC_EDIT_1014, m_edit3);
	DDX_Control(pDX, IDC_EDIT_1012, m_edit2);
	DDX_Control(pDX, IDC_EDIT_1010, m_edit1);
	DDX_Control(pDX, IDC_STATIC_1025, m_stName8);
	DDX_Control(pDX, IDC_STATIC_1023, m_stName7);
	DDX_Control(pDX, IDC_STATIC_1021, m_stName6);
	DDX_Control(pDX, IDC_STATIC_1019, m_stName5);
	DDX_Control(pDX, IDC_STATIC_1017, m_stName4);
	DDX_Control(pDX, IDC_STATIC_1015, m_stName3);
	DDX_Control(pDX, IDC_STATIC_1013, m_stName2);
	DDX_Control(pDX, IDC_STATIC_1011, m_stName1);
	DDX_Control(pDX, IDC_COMBOBOX_1001, m_listTiming);
	//}}AFX_DATA_MAP
}

// Original: 0x411b1f 10 CFactPresetDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x411b29 16 CFactPresetDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
BEGIN_MESSAGE_MAP(CFactPresetDlg, CDialog)
	//{{AFX_MSG_MAP(CFactPresetDlg)
	ON_LBN_DBLCLK(IDC_COMBOBOX_1001, OnDblclkTiming)
	ON_WM_HSCROLL()
	ON_WM_CHAR()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RESTORE, OnRestore)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFactPresetDlg message handlers

// Original: 0x411b39 1884
BOOL CFactPresetDlg::OnInitDialog()
{
	CString str;						// [ebp-0x10]
	CSgModeGuard sgMode3;				// [ebp-0x24]
	int num;							// [ebp-0x20]
	int i1;								// [ebp-0x1c]
	// return-value temporary [ebp-0x28]; `this` at [ebp-0x2c]

	CDialog::OnInitDialog();

	m_listTiming.SetFont(&g_fontFactPreset);
	m_stMarks.SetFont(&g_fontFactPreset);
	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);
	CGlobals glob;						// [ebp-0x18]  (EH state 2 after its ctor)
	m_stModel.SetWindowText(g_strModelName);
	g_curItem = -1;
	g_focusState = 0;

	g_nRegMax[0] = g_pEcs->GetRegMax(g_chsTiming->nHandle[0]);
	g_nRegMin[0] = g_pEcs->GetRegMin(g_chsTiming->nHandle[0]);
	m_scroll1.SetScrollRange(g_nRegMin[0], g_nRegMax[0]);
	g_nRegMax[1] = g_pEcs->GetRegMax(g_chsTiming->nHandle[1]);
	g_nRegMin[1] = g_pEcs->GetRegMin(g_chsTiming->nHandle[1]);
	m_scroll2.SetScrollRange(g_nRegMin[1], g_nRegMax[1]);
	g_nRegMax[2] = g_pEcs->GetRegMax(g_chsTiming->nHandle[2]);
	g_nRegMin[2] = g_pEcs->GetRegMin(g_chsTiming->nHandle[2]);
	m_scroll3.SetScrollRange(g_nRegMin[2], g_nRegMax[2]);
	g_nRegMax[3] = g_pEcs->GetRegMax(g_chsTiming->nHandle[3]);
	g_nRegMin[3] = g_pEcs->GetRegMin(g_chsTiming->nHandle[3]);
	m_scroll4.SetScrollRange(g_nRegMin[3], g_nRegMax[3]);
	g_nRegMax[4] = g_pEcs->GetRegMax(g_chsTiming->nHandle[4]);
	g_nRegMin[4] = g_pEcs->GetRegMin(g_chsTiming->nHandle[4]);
	m_scroll5.SetScrollRange(g_nRegMin[4], g_nRegMax[4]);
	g_nRegMax[5] = g_pEcs->GetRegMax(g_chsTiming->nHandle[5]);
	g_nRegMin[5] = g_pEcs->GetRegMin(g_chsTiming->nHandle[5]);
	m_scroll6.SetScrollRange(g_nRegMin[5], g_nRegMax[5]);
	g_nRegMax[6] = g_pEcs->GetRegMax(g_chsTiming->nHandle[6]);
	g_nRegMin[6] = g_pEcs->GetRegMin(g_chsTiming->nHandle[6]);
	m_scroll7.SetScrollRange(g_nRegMin[6], g_nRegMax[6]);
	g_nRegMax[7] = g_pEcs->GetRegMax(g_chsTiming->nHandle[7]);
	g_nRegMin[7] = g_pEcs->GetRegMin(g_chsTiming->nHandle[7]);
	m_scroll8.SetScrollRange(g_nRegMin[7], g_nRegMax[7]);

	if (g_bProcOpen == 0)
		glob.MonitorEnterService();
	if (g_bEcsLinkFailed != 0) {
		OnOK();							// virtual: CFactPresetDlg::OnOK closes the dialog
	} else {
		sgMode3.EnterSgMode(0);
		glob.MonitorUmtOnOffA();
		if (m_nMode == 0) {
			m_listTiming.ResetContent();
			num = g_mdlBlock->nPre;
			for (i1 = 0; i1 < num; i1++) {
				str.Format("%2d:%-15s", i1 + 1, g_mdlBlock->pre[i1].szName);
				m_listTiming.InsertString(-1, str);
				// UNSURE (original behaviour, reproduced): no check against the 30 marks
				g_factPresetMarks[i1] = "";
			}
		} else {
			m_listTiming.ResetContent();
			num = g_mdlBlock->nAvPre;
			for (i1 = 0; i1 < num; i1++) {
				str.Format("%2d:%-15s", i1 + 1, g_mdlBlock->avPre[i1].szName);
				m_listTiming.InsertString(-1, str);
				g_factPresetMarks[i1] = "";
			}
		}
		g_nPresetSel = -1;
		g_nCurTiming = -1;
		g_bModified = 0;
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[0]));
		m_stName1.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[1]));
		m_stName2.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[2]));
		m_stName3.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[3]));
		m_stName4.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[4]));
		m_stName5.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[5]));
		m_stName6.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[6]));
		m_stName7.SetWindowText(str);
		str.Format("%-6s", g_pEcs->GetRegName(g_chsTiming->nHandle[7]));
		m_stName8.SetWindowText(str);
		ShowSignalInfo();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x412295 54
void CFactPresetDlg::OnDblclkTiming()
{
	BeginWaitCursor();
	g_nPresetSel = m_listTiming.GetCurSel();
	SelectTiming();
	EndWaitCursor();
}

// Original: 0x4122cb 1204
int CFactPresetDlg::SelectTiming()
{
	CString str;						// [ebp-0x14]
	CGlobals theGlob;						// [ebp-0x1c]
	CManualSgDlg dlgManualSgCnt(NULL);		// [ebp-0xc0]
	CSgCtrl sg;							// [ebp-0xc4]
	int nRet;							// [ebp-0x20]
	SG_PATTERN* pPatternNo;				// [ebp-0x10]
	// return-value temporaries [ebp-0xc8], [ebp-0xcc], [ebp-0xd0]; `this` [ebp-0xd4]

	if (g_nPresetSel == g_nCurTiming)
		return 1;
	g_nCurTiming = g_nPresetSel;
	if (g_nCurTiming != -1 && g_bModified == 1) {
		nRet = AfxMessageBox("Do you save previous mode ?", MB_YESNO | MB_ICONQUESTION);
		if (nRet == IDYES) {
			g_bSavePrompt = 1;
			OnSave();
			m_stSaveLbl.ShowWindow(SW_HIDE);
			g_bSavePrompt = 0;
		}
	}
	// UNSURE (original behaviour, reproduced): g_nPresetSel = -1 (LB_ERR, nothing selected)
	// indexes the marks with -1 below.
	g_curItem = 0;
	g_focusState = 1;
	m_edit1.SetFocus();
	g_bModified = 0;
	g_factPresetMarks[g_nPresetSel] = "*";
	ShowTimingName(g_nPresetSel);
	g_jobState = 0;
	g_jobColorState = 0;
	pPatternNo = sg.SgGetPatternState();
	pPatternNo->nPattern = 0;
	pPatternNo->nColor = 3;
	pPatternNo->nInvert = 0;
	// UNSURE (original behaviour, reproduced): selects PRE timing n+1 also when m_nMode != 0
	// (the list then shows the AVPRE timings).
	g_pMdl->SelectTiming(g_nPresetSel + 1);
	theGlob.SgLoadTimingFromModel();
	sg.SgApply();
	if (sg.GetSgType() == 8)
		dlgManualSgCnt.DoModal();
	g_pChs->WaitSgSettle();
	ShowSignalInfo();
	if (g_nPresetSel + 1 != g_nMonitorMode) {
		str.Format("The monitor has selected mode %d instead of %d.", g_nMonitorMode, g_nPresetSel + 1);
		AfxMessageBox(str);
		g_nCurTiming = -1;
		g_nPresetSel = -1;
		m_edit1.SetWindowText("");
		m_scroll1.SetScrollPos(g_nRegMin[0]);
		m_edit2.SetWindowText("");
		m_scroll2.SetScrollPos(g_nRegMin[1]);
		m_edit3.SetWindowText("");
		m_scroll3.SetScrollPos(g_nRegMin[2]);
		m_edit4.SetWindowText("");
		m_scroll4.SetScrollPos(g_nRegMin[3]);
		m_edit5.SetWindowText("");
		m_scroll5.SetScrollPos(g_nRegMin[4]);
		m_edit6.SetWindowText("");
		m_scroll6.SetScrollPos(g_nRegMin[5]);
		m_edit7.SetWindowText("");
		m_scroll7.SetScrollPos(g_nRegMin[6]);
		m_edit8.SetWindowText("");
		m_scroll8.SetScrollPos(g_nRegMin[7]);
		return 0;
	}
	m_stTimingLbl.ShowWindow(SW_HIDE);
	ReadAllValues();
	return 1;
}

// Original: 0x41277f 144
void CFactPresetDlg::MoveTimingSelection(char nDir)
{
	short nCount;						// [ebp-0x4]
	short nSelBuf;							// [ebp-0x8]
	// `this` [ebp-0xc]

	nCount = g_mdlBlock->nPre;
	nSelBuf = m_listTiming.GetCurSel();
	if (nDir == 1)
		nSelBuf++;
	if (nDir == -1)
		nSelBuf--;
	if (nSelBuf < 0)
		nSelBuf = 0;
	// UNSURE (original behaviour, reproduced): `>` (not `>=`), and nPre also for the AVPRE list.
	if (nSelBuf > nCount)
		nSelBuf = nCount - 1;
	m_listTiming.SetCurSel(nSelBuf);
}

// Original: 0x41280f 608
void CFactPresetDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	short nCur;							// [ebp-0x4]
	// switch index temporary [ebp-0xc]; `this` [ebp-0x8]

	if (nSBCode == SB_ENDSCROLL)
		return;
	if (g_nCurTiming == -1)
		return;
	g_focusState = 1;
	nCur = pScrollBar->GetScrollPos();
	if (pScrollBar == &m_scroll1) g_curItem = 0;
	if (pScrollBar == &m_scroll2) g_curItem = 1;
	if (pScrollBar == &m_scroll3) g_curItem = 2;
	if (pScrollBar == &m_scroll4) g_curItem = 3;
	if (pScrollBar == &m_scroll5) g_curItem = 4;
	if (pScrollBar == &m_scroll6) g_curItem = 5;
	if (pScrollBar == &m_scroll7) g_curItem = 6;
	if (pScrollBar == &m_scroll8) g_curItem = 7;
	switch (nSBCode) {
	case SB_LINELEFT:		nCur = nCur - 1; break;
	case SB_LINERIGHT:		nCur = nCur + 1; break;
	case SB_PAGELEFT:		nCur = nCur - 20; break;
	case SB_PAGERIGHT:		nCur = nCur + 20; break;
	case SB_THUMBPOSITION:	nCur = nPos; break;
	case SB_THUMBTRACK:		nCur = nPos; break;
	}
	if (nCur < g_nRegMin[g_curItem])
		nCur = g_nRegMin[g_curItem];
	if (nCur > g_nRegMax[g_curItem])
		nCur = g_nRegMax[g_curItem];
	g_nNewValue = nCur;
	g_pEcs->WriteReg(g_chsTiming->nHandle[g_curItem], g_nNewValue, 1);
	g_nPresetValue[g_curItem] = g_nNewValue;
	RefreshValues();
	g_bModified = 1;
	pScrollBar->SetScrollPos(g_nNewValue);
	m_stTimingLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

// Original: 0x412a87 688
int CFactPresetDlg::StepValue()
{
	// switch index temporaries [ebp-0x8] / [ebp-0xc]; `this` [ebp-0x4]
	g_focusState = 1;
	switch (g_nStep) {
	case 32000:		g_nNewValue = g_nRegMax[g_curItem]; break;
	case -32000:	g_nNewValue = g_nRegMin[g_curItem]; break;
	case 20:		g_nNewValue = g_nPresetValue[g_curItem] + 20; break;
	case -20:		g_nNewValue = g_nPresetValue[g_curItem] - 20; break;
	case 1:			g_nNewValue = g_nPresetValue[g_curItem] + 1; break;
	case -1:		g_nNewValue = g_nPresetValue[g_curItem] - 1; break;
	default:
		return 0;
	}
	if (g_nNewValue < g_nRegMin[g_curItem])
		g_nNewValue = g_nRegMin[g_curItem];
	if (g_nNewValue > g_nRegMax[g_curItem])
		g_nNewValue = g_nRegMax[g_curItem];
	g_pEcs->WriteReg(g_chsTiming->nHandle[g_curItem], g_nNewValue, 1);
	g_nPresetValue[g_curItem] = g_nNewValue;
	RefreshValues();
	g_bModified = 1;
	switch (g_curItem) {
	case 0: m_scroll1.SetScrollPos(g_nNewValue); break;
	case 1: m_scroll2.SetScrollPos(g_nNewValue); break;
	case 2: m_scroll3.SetScrollPos(g_nNewValue); break;
	case 3: m_scroll4.SetScrollPos(g_nNewValue); break;
	case 4: m_scroll5.SetScrollPos(g_nNewValue); break;
	case 5: m_scroll6.SetScrollPos(g_nNewValue); break;
	case 6: m_scroll7.SetScrollPos(g_nNewValue); break;
	case 7: m_scroll8.SetScrollPos(g_nNewValue); break;
	}
	return 1;
}

// Original: 0x412d57 756
void CFactPresetDlg::ApplyEditValue()
{
	CString str;						// [ebp-0x10]
	int nValue;							// [ebp-0x14]
	// Frame temporaries: switch index [ebp-0x24] / [ebp-0x30]; Left() result CString [ebp-0x1c],
	// its pointer copies [ebp-0x28]/[ebp-0x2c]; operator== result BYTE [ebp-0x18]; `this` [ebp-0x20].

	// UNSURE (original behaviour, reproduced): g_curItem = -1 reads no text and still writes
	// through index -1 below.
	switch (g_curItem) {
	case 0: m_edit1.GetWindowText(str); break;
	case 1: m_edit2.GetWindowText(str); break;
	case 2: m_edit3.GetWindowText(str); break;
	case 3: m_edit4.GetWindowText(str); break;
	case 4: m_edit5.GetWindowText(str); break;
	case 5: m_edit6.GetWindowText(str); break;
	case 6: m_edit7.GetWindowText(str); break;
	case 7: m_edit8.GetWindowText(str); break;
	}
	nValue = atoi(str);
	if (str.Left(2) == "0 ") {
		nValue = 0;
	} else if (nValue == 0) {
		// Original behaviour: a bare "0" (or any non-number) is not written.
		RefreshValues();
		return;
	}
	if (nValue < g_nRegMin[g_curItem])
		nValue = g_nRegMin[g_curItem];
	if (nValue > g_nRegMax[g_curItem])
		nValue = g_nRegMax[g_curItem];
	g_pEcs->WriteReg(g_chsTiming->nHandle[g_curItem], nValue, 1);
	g_nPresetValue[g_curItem] = nValue;
	RefreshValues();
	g_bModified = 1;
	switch (g_curItem) {
	case 0: m_scroll1.SetScrollPos(nValue); break;
	case 1: m_scroll2.SetScrollPos(nValue); break;
	case 2: m_scroll3.SetScrollPos(nValue); break;
	case 3: m_scroll4.SetScrollPos(nValue); break;
	case 4: m_scroll5.SetScrollPos(nValue); break;
	case 5: m_scroll6.SetScrollPos(nValue); break;
	case 6: m_scroll7.SetScrollPos(nValue); break;
	case 7: m_scroll8.SetScrollPos(nValue); break;
	}
}

// Original: 0x41308b 136
void CFactPresetDlg::ReadAllValues()
{
	int i;								// [ebp-0x4]
	int nValueNum;							// [ebp-0xc]
	int iRet;							// [ebp-0x8]  stored, never read

	for (i = 0; i < 8; i++) {
		iRet = g_pEcs->ReadReg(g_chsTiming->nHandle[i], &nValueNum, 1);
		if (g_nRegMin[i] == 0) {
			g_nPresetValue[i] = nValueNum;
			continue;
		}
		g_nPresetValue[i] = SignExtend8(nValueNum);
	}
	RefreshValues();
}

// Original: 0x413113 711
void CFactPresetDlg::RefreshValues()
{
	CString str;						// [ebp-0x10]

	m_stOkLbl.ShowWindow(SW_HIDE);
	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stTimingLbl.ShowWindow(SW_HIDE);
	str.Format("%-5d", g_nPresetValue[0]);
	m_edit1.SetWindowText(str);
	m_scroll1.SetScrollPos(g_nPresetValue[0]);
	str.Format("%-5d", g_nPresetValue[1]);
	m_edit2.SetWindowText(str);
	m_scroll2.SetScrollPos(g_nPresetValue[1]);
	str.Format("%-5d", g_nPresetValue[2]);
	m_edit3.SetWindowText(str);
	m_scroll3.SetScrollPos(g_nPresetValue[2]);
	str.Format("%-5d", g_nPresetValue[3]);
	m_edit4.SetWindowText(str);
	m_scroll4.SetScrollPos(g_nPresetValue[3]);
	str.Format("%-5d", g_nPresetValue[4]);
	m_edit5.SetWindowText(str);
	m_scroll5.SetScrollPos(g_nPresetValue[4]);
	str.Format("%-5d", g_nPresetValue[5]);
	m_edit6.SetWindowText(str);
	m_scroll6.SetScrollPos(g_nPresetValue[5]);
	str.Format("%-5d", g_nPresetValue[6]);
	m_edit7.SetWindowText(str);
	m_scroll7.SetScrollPos(g_nPresetValue[6]);
	str.Format("%-5d", g_nPresetValue[7]);
	m_edit8.SetWindowText(str);
	m_scroll8.SetScrollPos(g_nPresetValue[7]);
}

// Original: 0x4133da 998
void CFactPresetDlg::ShowSignalInfo()
{
	CString strBuf;						// [ebp-0x18]
	int nValueNum;							// [ebp-0x28]
	int iRet;							// [ebp-0x20]  stored, never read
	short nHPol;						// [ebp-0x1c]
	short nVPolData;						// [ebp-0x24]
	short nSync;						// [ebp-0x10]
	float fFreqCnt;						// [ebp-0x14]
	// switch index temporaries [ebp-0x30], [ebp-0x34]; `?:` result temporaries [ebp-0x38],
	// [ebp-0x3c], [ebp-0x40], [ebp-0x44]; `this` [ebp-0x2c]

	// Sync type and polarities (chs item 23)
	iRet = g_pEcs->ReadReg(g_chsItems[23], &nValueNum, 1);
	nHPol = nValueNum & 1;
	nVPolData = (nValueNum & 2) >> 1;
	if (*g_pEcs->GetRegName(g_chsItems[23]) == '#') {
		nSync = ((nValueNum & 0x3c) >> 2) & 0xf;
		switch (nSync) {
		case 10: m_stSync.SetWindowText("Ext"); break;
		case 2: m_stSync.SetWindowText("Comp"); break;
		case 0: m_stSync.SetWindowText("Sync_G"); break;
		}
	} else {
		nSync = (nValueNum & 0xc) >> 2;
		switch (nSync) {
		case 0: m_stSync.SetWindowText("Ext"); break;
		case 2: m_stSync.SetWindowText("Comp"); break;
		case 3: m_stSync.SetWindowText("Sync_G"); break;
		}
	}

	// H frequency (chs item 21), 0.1 kHz units
	strBuf = g_pEcs->GetRegName(g_chsItems[21]);
	iRet = g_pEcs->ReadReg(g_chsItems[21], &nValueNum, 1);
	strBuf.Format("%3.2f[KHz]", fFreqCnt = nValueNum / 10.0f);
	if (*g_pEcs->GetRegName(g_chsItems[21]) == '#')
		nHPol ? strBuf.Format("+%3.2f[KHz]", fFreqCnt) : strBuf.Format("-%3.2f[KHz]", fFreqCnt);
	else
		nHPol ? strBuf.Format("-%3.2f[KHz]", fFreqCnt) : strBuf.Format("+%3.2f[KHz]", fFreqCnt);
	m_stHFreq.SetWindowText(strBuf);

	// V frequency (chs item 22), 0.01 Hz units
	iRet = g_pEcs->ReadReg(g_chsItems[22], &nValueNum, 1);
	strBuf.Format("%3.2f[Hz]", fFreqCnt = nValueNum / 100.0f);
	if (*g_pEcs->GetRegName(g_chsItems[22]) == '#')
		nVPolData ? strBuf.Format("+%3.2f[Hz]", fFreqCnt) : strBuf.Format("-%3.2f[Hz]", fFreqCnt);
	else
		nVPolData ? strBuf.Format("-%3.2f[Hz]", fFreqCnt) : strBuf.Format("+%3.2f[Hz]", fFreqCnt);
	m_stVFreq.SetWindowText(strBuf);

	// Mode number the monitor reports (chs item 25), 0-based
	iRet = g_pEcs->ReadReg(g_chsItems[25], &nValueNum, 1);
	g_nMonitorMode = nValueNum + 1;
	strBuf.Format("%-5d", g_nMonitorMode);
	m_stModeNo.SetWindowText(strBuf);
}

// Original: 0x4137c0 377
void CFactPresetDlg::ShowTimingName(int nIndex)
{
	CString str;						// [ebp-0x10]
	CString strMsg;						// [ebp-0x18]  never used
	int i;								// [ebp-0x14]
	// operator+ result CString [ebp-0x1c], its pointer copies [ebp-0x24]/[ebp-0x28]; `this` [ebp-0x20]

	if (m_nMode == 0)
		str.Format("%-8s", g_mdlBlock->pre[nIndex].szSize);
	else
		str.Format("%-8s", g_mdlBlock->avPre[nIndex].szSize);
	m_stDispSize.SetWindowText(str);
	str.Format("%-2d", nIndex + 1);
	m_stSigNo.SetWindowText(str);
	// Only the first 11 marks are shown (the static has 11 lines).
	str = "";
	for (i = 0; i < 11; i++)
		str += g_factPresetMarks[i] + "\n";
	m_stMarks.SetWindowText(str);
}

// Original: 0x413939 41 (a __thiscall member; same body as CFactPresetSimpleDlg::SignExtend8 0x416e60)
int CFactPresetDlg::SignExtend8(int nValue)
{
	if (nValue & 0x80)
		return (nValue & 0x7f) - 0x80;
	return nValue;
}

// Original: 0x413962 33
void CFactPresetDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CDialog::OnChar(nChar, nRepCnt, nFlags);
}

// Original: 0x413983 673
HBRUSH CFactPresetDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pFpBrushDlg->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SetBkMode(TRANSPARENT);
		if (pWnd == &m_btnSave && g_focusState == 9)
			pDC->SetTextColor(RGB(0xff, 0, 0));
		// UNSURE (original behaviour, reproduced): CControlSgDlg's brush, deleted when that
		// dialog closes.
		return (HBRUSH)g_pBrush57c->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(RGB(0, 0, 0));
		return (HBRUSH)g_pFpBrushList->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		if (pWnd == &m_stSaveLbl)
			return (HBRUSH)g_pFpBrushLabel->GetSafeHandle();
		if (pWnd == &m_stRestoreLbl)
			return (HBRUSH)g_pFpBrushLabel->GetSafeHandle();
		if (pWnd == &m_stOkLbl)
			return (HBRUSH)g_pFpBrushLabel->GetSafeHandle();
		if (pWnd == &m_stTimingLbl)
			return (HBRUSH)g_pFpBrushLabel->GetSafeHandle();
		return (HBRUSH)g_pFpBrushStatic->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_SCROLLBAR) {
		if (pWnd == &m_scroll1 && g_curItem == 0)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll2 && g_curItem == 1)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll3 && g_curItem == 2)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll4 && g_curItem == 3)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll5 && g_curItem == 4)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll6 && g_curItem == 5)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll7 && g_curItem == 6)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll8 && g_curItem == 7)
			return (HBRUSH)g_pFpBrushSel->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x413c24 372
void CFactPresetDlg::OnRestore()
{
	CGlobals glob;						// [ebp-0x1c]
	int nData;							// [ebp-0x14]
	MSG msg;							// [ebp-0x38]
	int nResult;							// [ebp-0x3c]  stored, never read
	// `this` [ebp-0x40]

	if (g_nCurTiming == -1)
		return;
	BeginWaitCursor();
	nData = 0;
	g_focusState = 10;
	g_curItem = -1;
	m_stTimingLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);
	g_curItem = -1;
	RefreshValues();
	CString str;						// [ebp-0x10]  never used (EH state 1 after its ctor)
	nResult = g_pEcs->WriteReg(g_chsItems[13], nData, 1);		// chs item +0x1a: factory restore
	if (g_nEcsType == 2) {
		glob.MonitorPowerOff();
		Sleep(1000);
		glob.MonitorPowerOn();
		Sleep(1000);
	}
	ReadAllValues();
	g_bModified = 0;
	m_stRestoreLbl.ShowWindow(SW_SHOW);
	while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
		;
	EndWaitCursor();
}

// Original: 0x413d98 203
void CFactPresetDlg::OnSave()
{
	int nData;							// [ebp-0x4]
	MSG msg;							// [ebp-0x20]
	int nResult;							// [ebp-0x24]  stored, never read
	// `this` [ebp-0x28]

	if (g_nCurTiming == -1)
		return;
	nData = 0;
	g_focusState = 9;
	g_curItem = -1;
	m_stTimingLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);
	nResult = g_pEcs->WriteReg(g_chsItems[11], nData, 1);		// chs item +0x16: save
	ReadAllValues();
	g_bModified = 0;
	if (g_bSavePrompt == 0)
		m_stSaveLbl.ShowWindow(SW_SHOW);
	while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
		;
}

// Original: 0x413e63 228
void CFactPresetDlg::OnOK()
{
	CSgModeGuard sgMode0;				// [ebp-0x18]
	int nRet;							// [ebp-0x10]
	// `this` [ebp-0x24]

	if (g_bEcsLinkFailed == 0) {
		if (g_bModified == 1) {
			nRet = AfxMessageBox("Do you save previous mode ?", MB_YESNO | MB_ICONQUESTION);
			if (nRet == IDYES)
				OnSave();
			g_bModified = 0;
		}
		CGlobals glob;					// [ebp-0x20]  (EH state 1)
		sgMode0.ExitSgMode(0);
		if (g_bProcOpen == 0)
			glob.MonitorExitService();
	}
	CSgCtrl sg;							// [ebp-0x14]  (EH state 2)
	sg.SgReset();
	CDialog::OnOK();
}

// Original: 0x413f47 1527
void CFactPresetDlg::NextField()
{
	CString str;						// [ebp-0x10]  never used
	// switch index temporaries [ebp-0x18], [ebp-0x1c], [ebp-0x20], [ebp-0x24], [ebp-0x28];
	// `this` [ebp-0x14]

	if (g_nPresetSel == -1) {
		// No timing selected yet: Tab toggles between the timing list and OK.
		switch (g_focusState) {
		case 0:
			g_focusState = 11;
			m_stTimingLbl.ShowWindow(SW_HIDE);
			m_stOkLbl.ShowWindow(SW_SHOW);
			m_btnOk.SetFocus();
			return;
		default:
			g_focusState = 0;
			m_stOkLbl.ShowWindow(SW_HIDE);
			m_stTimingLbl.ShowWindow(SW_SHOW);
			m_listTiming.SetFocus();
			return;
		}
	}
	if (g_bShiftDown == 0) {
		// Tab: list, fields 1..8, Save, Restore, OK, back to the list
		switch (g_focusState) {
		case 0:
			g_focusState = 1;
			m_stTimingLbl.ShowWindow(SW_HIDE);
			m_edit1.SetFocus();
			g_curItem = 0;
			RefreshValues();
			return;
		case 1:
			switch (g_curItem) {
			case 7:
				g_focusState = 9;
				g_curItem = -1;
				RefreshValues();
				m_stRestoreLbl.ShowWindow(SW_HIDE);
				m_stSaveLbl.ShowWindow(SW_HIDE);
				m_stOkLbl.ShowWindow(SW_HIDE);
				m_stSaveLbl.ShowWindow(SW_SHOW);
				m_btnSave.SetFocus();
				return;
			case 0: m_edit2.SetFocus(); break;
			case 1: m_edit3.SetFocus(); break;
			case 2: m_edit4.SetFocus(); break;
			case 3: m_edit5.SetFocus(); break;
			case 4: m_edit6.SetFocus(); break;
			case 5: m_edit7.SetFocus(); break;
			default: m_edit8.SetFocus(); break;
			}
			g_curItem++;
			RefreshValues();
			return;
		case 9:
			g_focusState = 10;
			m_stSaveLbl.ShowWindow(SW_HIDE);
			m_stRestoreLbl.ShowWindow(SW_SHOW);
			m_btnRestore.SetFocus();
			return;
		case 10:
			g_focusState = 11;
			m_stRestoreLbl.ShowWindow(SW_HIDE);
			m_stOkLbl.ShowWindow(SW_SHOW);
			m_btnOk.SetFocus();
			return;
		default:
			g_focusState = 0;
			m_stOkLbl.ShowWindow(SW_HIDE);
			m_stTimingLbl.ShowWindow(SW_SHOW);
			m_listTiming.SetFocus();
			return;
		}
	}
	// Shift+Tab: the same ring backwards (no `else`, see CFactPresetSimpleDlg::NextField).
	switch (g_focusState) {
	case 0:
		g_focusState = 11;
		m_stOkLbl.ShowWindow(SW_SHOW);
		m_stRestoreLbl.ShowWindow(SW_HIDE);
		m_stTimingLbl.ShowWindow(SW_HIDE);
		m_btnOk.SetFocus();
		return;
	case 1:
		switch (g_curItem) {
		case 0:
			g_focusState = 0;
			g_curItem = -1;
			RefreshValues();
			m_stOkLbl.ShowWindow(SW_HIDE);
			m_stTimingLbl.ShowWindow(SW_SHOW);
			m_listTiming.SetFocus();
			return;
		case 1: m_edit1.SetFocus(); break;
		case 2: m_edit2.SetFocus(); break;
		case 3: m_edit3.SetFocus(); break;
		case 4: m_edit4.SetFocus(); break;
		case 5: m_edit5.SetFocus(); break;
		case 6: m_edit6.SetFocus(); break;
		case 7: m_edit7.SetFocus(); break;
		default: m_edit8.SetFocus(); break;
		}
		g_curItem--;
		RefreshValues();
		return;
	case 9:
		g_focusState = 1;
		g_curItem = 7;
		m_edit8.SetFocus();
		m_stSaveLbl.ShowWindow(SW_HIDE);
		RefreshValues();
		return;
	case 10:
		g_focusState = 9;
		m_stRestoreLbl.ShowWindow(SW_HIDE);
		m_stSaveLbl.ShowWindow(SW_SHOW);
		m_btnSave.SetFocus();
		return;
	default:
		g_focusState = 10;
		m_stOkLbl.ShowWindow(SW_HIDE);
		m_stRestoreLbl.ShowWindow(SW_SHOW);
		m_stRestoreLbl.SetFocus();		// original: the label, not the Restore button
		break;
	}
}

// Original: 0x4145bc 2998
BOOL CFactPresetDlg::PreTranslateMessage(MSG* pMsg)
{
	// switch index temporaries [ebp-0x8], [ebp-0xc], [ebp-0x10]; `this` [ebp-0x4]
	if (pMsg->message == WM_KEYUP && pMsg->wParam == VK_SHIFT)
		g_bShiftDown = 0;
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_SHIFT)
			g_bShiftDown = 1;
		if (g_nPresetSel == -1) {
			// No timing selected: only the digit keys (select timing 1..10) and the keys handled
			// below work; every other key is swallowed.
			switch (pMsg->wParam) {
			case VK_TAB:
			case VK_RETURN:
			case VK_ESCAPE:
			case VK_UP:
			case VK_DOWN:
				break;
			case '1':
			case VK_NUMPAD1:
				g_nPresetSel = 0;
				m_listTiming.SetCurSel(0);
				SelectTiming();
				return TRUE;
			case '2':
			case VK_NUMPAD2:
				g_nPresetSel = 1;
				m_listTiming.SetCurSel(1);
				SelectTiming();
				return TRUE;
			case '3':
			case VK_NUMPAD3:
				g_nPresetSel = 2;
				m_listTiming.SetCurSel(2);
				SelectTiming();
				return TRUE;
			case '4':
			case VK_NUMPAD4:
				g_nPresetSel = 3;
				m_listTiming.SetCurSel(3);
				SelectTiming();
				return TRUE;
			case '5':
			case VK_NUMPAD5:
				g_nPresetSel = 4;
				m_listTiming.SetCurSel(4);
				SelectTiming();
				return TRUE;
			case '6':
			case VK_NUMPAD6:
				g_nPresetSel = 5;
				m_listTiming.SetCurSel(5);
				SelectTiming();
				return TRUE;
			case '7':
			case VK_NUMPAD7:
				g_nPresetSel = 6;
				m_listTiming.SetCurSel(6);
				SelectTiming();
				return TRUE;
			case '8':
			case VK_NUMPAD8:
				g_nPresetSel = 7;
				m_listTiming.SetCurSel(7);
				SelectTiming();
				return TRUE;
			case '9':
			case VK_NUMPAD9:
				g_nPresetSel = 8;
				m_listTiming.SetCurSel(8);
				SelectTiming();
				return TRUE;
			case '0':
			case VK_NUMPAD0:
				g_nPresetSel = 9;
				m_listTiming.SetCurSel(9);
				SelectTiming();
				return TRUE;
			default:
				return TRUE;
			}
		}
		switch (pMsg->wParam) {
		case VK_TAB:
			NextField();
			return TRUE;
		case 'Q':
			g_focusState = 1;
			g_curItem = 0;
			RefreshValues();
			m_edit1.SetFocus();
			return TRUE;
		case 'W':
			g_focusState = 1;
			g_curItem = 1;
			RefreshValues();
			m_edit2.SetFocus();
			return TRUE;
		case 'E':
			g_focusState = 1;
			g_curItem = 2;
			RefreshValues();
			m_edit3.SetFocus();
			return TRUE;
		case 'R':
			g_focusState = 1;
			g_curItem = 3;
			RefreshValues();
			m_edit4.SetFocus();
			return TRUE;
		case 'T':
			g_focusState = 1;
			g_curItem = 4;
			RefreshValues();
			m_edit5.SetFocus();
			return TRUE;
		case 'Y':
			g_focusState = 1;
			g_curItem = 5;
			RefreshValues();
			m_edit6.SetFocus();
			return TRUE;
		case 'U':
			g_focusState = 1;
			g_curItem = 6;
			RefreshValues();
			m_edit7.SetFocus();
			return TRUE;
		case 'I':
			g_focusState = 1;
			g_curItem = 7;
			RefreshValues();
			m_edit8.SetFocus();
			return TRUE;
		case VK_HOME:
			if (g_focusState == 0) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			g_nStep = 32000;
			StepValue();
			return TRUE;
		case VK_END:
			if (g_focusState == 0) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			g_nStep = -32000;
			StepValue();
			return TRUE;
		case VK_PRIOR:
			if (g_focusState == 0) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			g_nStep = 20;
			StepValue();
			return TRUE;
		case VK_NEXT:
			if (g_focusState == 0) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			g_nStep = -20;
			StepValue();
			return TRUE;
		case VK_UP:
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			if (g_focusState == 0) {
				MoveTimingSelection(-1);
				return TRUE;
			}
			if (g_focusState == 1) {
				g_nStep = 1;
				StepValue();
				return TRUE;
			}
			break;
		case VK_DOWN:
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 11) return TRUE;
			if (g_focusState == 0) {
				MoveTimingSelection(1);
				return TRUE;
			}
			if (g_focusState == 1) {
				g_nStep = -1;
				StepValue();
				return TRUE;
			}
			break;
		case VK_ESCAPE:
			OnOK();
			return TRUE;
		case VK_RETURN:
			if (g_focusState == 0) {
				g_nPresetSel = m_listTiming.GetCurSel();
				SelectTiming();
				return TRUE;
			}
			if (g_focusState == 1) {
				ApplyEditValue();
				return TRUE;
			}
			if (g_focusState == 9) {
				OnSave();
				return TRUE;
			}
			if (g_focusState == 10) {
				OnRestore();
				return TRUE;
			}
			if (g_focusState == 11) {
				OnOK();
				return TRUE;
			}
			break;
		}
	}
	if (pMsg->message == WM_SYSKEYUP) {
		// Alt+key: the same digit and letter shortcuts. UNSURE (original behaviour, reproduced):
		// only Alt+Q sets the field focus state.
		switch (pMsg->wParam) {
		case VK_TAB:
			return TRUE;
		case '1':
			g_nPresetSel = 0;
			m_listTiming.SetCurSel(0);
			SelectTiming();
			return TRUE;
		case '2':
			g_nPresetSel = 1;
			m_listTiming.SetCurSel(1);
			SelectTiming();
			return TRUE;
		case '3':
			g_nPresetSel = 2;
			m_listTiming.SetCurSel(2);
			SelectTiming();
			return TRUE;
		case '4':
			g_nPresetSel = 3;
			m_listTiming.SetCurSel(3);
			SelectTiming();
			return TRUE;
		case '5':
			g_nPresetSel = 4;
			m_listTiming.SetCurSel(4);
			SelectTiming();
			return TRUE;
		case '6':
			g_nPresetSel = 5;
			m_listTiming.SetCurSel(5);
			SelectTiming();
			return TRUE;
		case '7':
			g_nPresetSel = 6;
			m_listTiming.SetCurSel(6);
			SelectTiming();
			return TRUE;
		case '8':
			g_nPresetSel = 7;
			m_listTiming.SetCurSel(7);
			SelectTiming();
			return TRUE;
		case '9':
			g_nPresetSel = 8;
			m_listTiming.SetCurSel(8);
			SelectTiming();
			return TRUE;
		case '0':
			g_nPresetSel = 9;
			m_listTiming.SetCurSel(9);
			SelectTiming();
			return TRUE;
		case 'Q':
			if (g_nPresetSel == -1)
				return TRUE;
			g_focusState = 1;
			g_curItem = 0;
			RefreshValues();
			m_edit1.SetFocus();
			return TRUE;
		case 'W':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 1;
			RefreshValues();
			m_edit2.SetFocus();
			return TRUE;
		case 'E':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 2;
			RefreshValues();
			m_edit3.SetFocus();
			return TRUE;
		case 'R':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 3;
			RefreshValues();
			m_edit4.SetFocus();
			return TRUE;
		case 'T':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 4;
			RefreshValues();
			m_edit5.SetFocus();
			return TRUE;
		case 'Y':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 5;
			RefreshValues();
			m_edit6.SetFocus();
			return TRUE;
		case 'U':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 6;
			RefreshValues();
			m_edit7.SetFocus();
			return TRUE;
		case 'I':
			if (g_nPresetSel == -1)
				return TRUE;
			g_curItem = 7;
			RefreshValues();
			m_edit8.SetFocus();
			return TRUE;
		default:
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x415340 43 CFactPresetDlg::`scalar deleting destructor' (compiler-generated COMDAT)
// COMDATs emitted with this TU (MFC 4.2 inline functions / implicit members, not written here):
// Original: 0x415370 75 CManualSgDlg::~CManualSgDlg (implicit, see ManualSgDlg.h)
// Original: 0x4153c0 31  CFont::CFont (afxwin1.inl inline, COMDAT)
// Original: 0x4153e0 41  CGdiObject::CGdiObject (afxwin1.inl inline, COMDAT)
// Original: 0x415410 23  CObject::CObject (afx.inl inline, COMDAT)
// Original: 0x415430 43  CObject::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x415460 20  CObject::~CObject (afx.inl inline, COMDAT)
// Original: 0x415480 43  CGdiObject::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x4154b0 81  CGdiObject::~CGdiObject (afxwin1.inl inline, COMDAT)
// Original: 0x415510 43  CFont::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x415540 28  CFont::~CFont (afxwin1.inl inline, COMDAT)
// Original: 0x415560 130  CFont::CreateFont (afxwin1.inl inline, COMDAT)
// Original: 0x4155f0 41  CWnd::SetFont (afxwin2.inl inline, COMDAT)
// Original: 0x415620 31  CEdit::CEdit (afxwin2.inl inline, COMDAT)
// Original: 0x415640 43  CEdit::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x415670 31  CScrollBar::CScrollBar (afxwin2.inl inline, COMDAT)
// Original: 0x415690 43  CScrollBar::`scalar deleting destructor' (compiler-generated COMDAT, no source)
// Original: 0x4156c0 26  CScrollBar::GetScrollPos (afxwin2.inl inline, COMDAT)
// Original: 0x4156e0 36  CScrollBar::SetScrollPos (afxwin2.inl inline, COMDAT)
// Original: 0x415710 40  CScrollBar::SetScrollRange (afxwin2.inl inline, COMDAT)
