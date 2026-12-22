// FactPresetDlg2.cpp : implementation of the CFactPresetSimpleDlg class (simple Fact_preset, IDD 108)
//
// Matching source, TU #20 (0x415740-0x4186bf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], disassembly / matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.
// Behaviour reference: src/core/dlgpreset/fact_preset_simple_dlg.cpp (same addresses).

#include "stdafx.h"
#include "FactPresetDlg2.h"

/////////////////////////////////////////////////////////////////////////////
// CFactPresetSimpleDlg dialog

// Original: 0x415740 1399
CFactPresetSimpleDlg::CFactPresetSimpleDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFactPresetSimpleDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFactPresetSimpleDlg)
	//}}AFX_DATA_INIT
	// Frame temporaries: the eight `new CBrush` results at [ebp-0x14]/[ebp-0x10] .. [ebp-0x4c]/[ebp-0x48]
	// (operator new result / copy) and [ebp-0x54] .. [ebp-0x70] (ctor result); `this` at [ebp-0x50].
	m_font.CreateFont(15, 3, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, FF_MODERN, "Courier");
	m_pBrushDlg = new CBrush(RGB(0xf0, 0xdc, 0xb4));
	m_pBrush2 = new CBrush(RGB(0x64, 0xdc, 0xdc));
	m_pBrush3 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	m_pBrush4 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	m_pBrushList = new CBrush(RGB(0xc8, 0xff, 0xff));
	m_pBrushStatic = new CBrush(RGB(0xf0, 0xdc, 0xb4));
	m_pBrushLabel = new CBrush(RGB(0xfa, 0x64, 0x64));
	m_pBrushSel = new CBrush(RGB(0xff, 0, 0));
	m_bSavePrompt = 0;
}

// Original: 0x415cb7 1198
CFactPresetSimpleDlg::~CFactPresetSimpleDlg()
{
	// Frame temporaries: per delete, the pointer copies [ebp-0x14]/[ebp-0x10] .. [ebp-0x4c]/[ebp-0x48]
	// and the scalar deleting dtor result [ebp-0x54] .. [ebp-0x70].
	delete m_pBrushDlg;
	delete m_pBrush2;
	delete m_pBrush3;
	delete m_pBrush4;
	delete m_pBrushList;
	delete m_pBrushStatic;
	delete m_pBrushLabel;
	delete m_pBrushSel;
	m_font.DeleteObject();
}

// Original: 0x416165 942
void CFactPresetSimpleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFactPresetSimpleDlg)
	DDX_Control(pDX, IDC_OK, m_stOkLbl);
	DDX_Control(pDX, IDCANCEL, m_btnOk);
	DDX_Control(pDX, IDC_STATIC_1028, m_st1028);
	DDX_Control(pDX, IDC_SAVE, m_btnSave);
	DDX_Control(pDX, IDC_RESTORE, m_btnRestore);
	DDX_Control(pDX, IDC_REG8, m_stReg8);
	DDX_Control(pDX, IDC_REG7, m_stReg7);
	DDX_Control(pDX, IDC_REG6, m_stReg6);
	DDX_Control(pDX, IDC_REG5, m_stReg5);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_stReg4);
	DDX_Control(pDX, IDC_GO, m_stReg3);
	DDX_Control(pDX, IDC_DATA_LIST, m_stReg2);
	DDX_Control(pDX, IDC_REG1, m_stReg1);
	DDX_Control(pDX, IDC_STATIC_1025, m_stName8);
	DDX_Control(pDX, IDC_STATIC_1023, m_stName7);
	DDX_Control(pDX, IDC_STATIC_1021, m_stName6);
	DDX_Control(pDX, IDC_STATIC_1019, m_stName5);
	DDX_Control(pDX, IDC_STATIC_1017, m_stName4);
	DDX_Control(pDX, IDC_STATIC_1015, m_stName3);
	DDX_Control(pDX, IDC_STATIC_1013, m_stName2);
	DDX_Control(pDX, IDC_STATIC_1011, m_stName1);
	DDX_Control(pDX, IDC_SAVE_1074, m_stSaveLbl);
	DDX_Control(pDX, IDC_RESTORE_1075, m_stRestoreLbl);
	DDX_Control(pDX, IDC_SCROLLBAR_1009, m_scroll8);
	DDX_Control(pDX, IDC_SCROLLBAR_1008, m_scroll7);
	DDX_Control(pDX, IDC_SCROLLBAR_1007, m_scroll6);
	DDX_Control(pDX, IDC_SCROLLBAR_1006, m_scroll5);
	DDX_Control(pDX, IDC_SCROLLBAR_1005, m_scroll4);
	DDX_Control(pDX, IDC_SCROLLBAR_1004, m_scroll3);
	DDX_Control(pDX, IDC_SCROLLBAR_1003, m_scroll2);
	DDX_Control(pDX, IDC_SCROLLBAR_1002, m_scroll1);
	DDX_Control(pDX, IDC_EDIT_1024, m_edit8);
	DDX_Control(pDX, IDC_EDIT_1022, m_edit7);
	DDX_Control(pDX, IDC_EDIT_1020, m_edit6);
	DDX_Control(pDX, IDC_EDIT_1018, m_edit5);
	DDX_Control(pDX, IDC_EDIT_1016, m_edit4);
	DDX_Control(pDX, IDC_EDIT_1014, m_edit3);
	DDX_Control(pDX, IDC_EDIT_1012, m_edit2);
	DDX_Control(pDX, IDC_EDIT_1010, m_edit1);
	//}}AFX_DATA_MAP
}

// Original: 0x416513 10 CFactPresetSimpleDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x41651d 16 CFactPresetSimpleDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
BEGIN_MESSAGE_MAP(CFactPresetSimpleDlg, CDialog)
	//{{AFX_MSG_MAP(CFactPresetSimpleDlg)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_RESTORE, OnRestore)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDCANCEL, OnOk)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFactPresetSimpleDlg message handlers

// Original: 0x41652d 1470
BOOL CFactPresetSimpleDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString str;						// [ebp-0x10]
	CSgModeGuard sgMode0;				// [ebp-0x1c]
	CGlobals glob;						// [ebp-0x18]
	// return-value temporary [ebp-0x20]; `this` at [ebp-0x24]

	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);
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
		// The virtual OnOK is CDialog::OnOK here (not overridden); the registers are still read
		// below over the failed link, as in the original.
		OnOK();
	} else {
		sgMode0.EnterSgMode(0);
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
	}
	ReadAllValues();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x416aeb 142
void CFactPresetSimpleDlg::ReadAllValues()
{
	int i;								// [ebp-0x4]
	int nValueNum;							// [ebp-0xc]
	int iRet;							// [ebp-0x8]  stored, never read

	for (i = 0; i < 8; i++) {
		iRet = g_pEcs->ReadReg(g_chsTiming->nHandle[i], &nValueNum, 1);
		if (g_nRegMin[i] == 0) {
			m_nValue[i] = nValueNum;
			continue;
		}
		m_nValue[i] = SignExtend8(nValueNum);
	}
	RefreshValues();
}

// Original: 0x416b79 743
void CFactPresetSimpleDlg::RefreshValues()
{
	CString str;						// [ebp-0x10]

	m_stOkLbl.ShowWindow(SW_HIDE);
	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	str.Format("%-5d", m_nValue[0]);
	m_edit1.SetWindowText(str);
	m_scroll1.SetScrollPos(m_nValue[0]);
	str.Format("%-5d", m_nValue[1]);
	m_edit2.SetWindowText(str);
	m_scroll2.SetScrollPos(m_nValue[1]);
	str.Format("%-5d", m_nValue[2]);
	m_edit3.SetWindowText(str);
	m_scroll3.SetScrollPos(m_nValue[2]);
	str.Format("%-5d", m_nValue[3]);
	m_edit4.SetWindowText(str);
	m_scroll4.SetScrollPos(m_nValue[3]);
	str.Format("%-5d", m_nValue[4]);
	m_edit5.SetWindowText(str);
	m_scroll5.SetScrollPos(m_nValue[4]);
	str.Format("%-5d", m_nValue[5]);
	m_edit6.SetWindowText(str);
	m_scroll6.SetScrollPos(m_nValue[5]);
	str.Format("%-5d", m_nValue[6]);
	m_edit7.SetWindowText(str);
	m_scroll7.SetScrollPos(m_nValue[6]);
	str.Format("%-5d", m_nValue[7]);
	m_edit8.SetWindowText(str);
	m_scroll8.SetScrollPos(m_nValue[7]);
}

// Original: 0x416e60 41 (same body as CFactPresetDlg::SignExtend8 0x413939; a __thiscall member)
int CFactPresetSimpleDlg::SignExtend8(int nValue)
{
	if (nValue & 0x80)
		return (nValue & 0x7f) - 0x80;
	return nValue;
}

// Original: 0x416e89 759
void CFactPresetSimpleDlg::ApplyEditValue()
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
	m_nValue[g_curItem] = nValue;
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

// Original: 0x4171c0 580
void CFactPresetSimpleDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	short nCur;							// [ebp-0x4]
	// switch index temporary [ebp-0xc]; `this` [ebp-0x8]

	if (nSBCode == SB_ENDSCROLL)
		return;
	g_focusState = 0;
	nCur = pScrollBar->GetScrollPos();
	if (pScrollBar == &m_scroll1) g_curItem = 0;
	if (pScrollBar == &m_scroll2) g_curItem = 1;
	if (pScrollBar == &m_scroll3) g_curItem = 2;
	if (pScrollBar == &m_scroll4) g_curItem = 3;
	if (pScrollBar == &m_scroll5) g_curItem = 4;
	if (pScrollBar == &m_scroll6) g_curItem = 5;
	if (pScrollBar == &m_scroll7) g_curItem = 6;
	if (pScrollBar == &m_scroll8) g_curItem = 7;
	// `n = n - k` gives the movsx/sub/16-bit store of the original (`n -= k` a 16-bit sub).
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
	m_nValue[g_curItem] = g_nNewValue;
	RefreshValues();
	g_bModified = 1;
	pScrollBar->SetScrollPos(g_nNewValue);
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stSaveLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

// Original: 0x41741c 703
int CFactPresetSimpleDlg::StepValue()
{
	// switch index temporaries [ebp-0x8] / [ebp-0xc]; `this` [ebp-0x4]
	g_focusState = 0;
	switch (g_nStep) {
	case 32000:		g_nNewValue = g_nRegMax[g_curItem]; break;
	case -32000:	g_nNewValue = g_nRegMin[g_curItem]; break;
	case 20:		g_nNewValue = m_nValue[g_curItem] + 20; break;
	case -20:		g_nNewValue = m_nValue[g_curItem] - 20; break;
	case 1:			g_nNewValue = m_nValue[g_curItem] + 1; break;
	case -1:		g_nNewValue = m_nValue[g_curItem] - 1; break;
	default:
		return 0;
	}
	if (g_nNewValue < g_nRegMin[g_curItem])
		g_nNewValue = g_nRegMin[g_curItem];
	if (g_nNewValue > g_nRegMax[g_curItem])
		g_nNewValue = g_nRegMax[g_curItem];
	g_pEcs->WriteReg(g_chsTiming->nHandle[g_curItem], g_nNewValue, 1);
	m_nValue[g_curItem] = g_nNewValue;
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

// Original: 0x4176fb 1159
void CFactPresetSimpleDlg::NextField()
{
	CString str;						// [ebp-0x10]  never used
	// switch index temporaries [ebp-0x18], [ebp-0x1c], [ebp-0x20], [ebp-0x24]; `this` [ebp-0x14]

	if (g_bShiftDown == 0) {
		// Tab: next field, then Save, Restore, OK, back to field 0
		switch (g_focusState) {
		case 0:
			switch (g_curItem) {
			case 7:
				g_focusState = 8;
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
		case 8:
			g_focusState = 9;
			m_stSaveLbl.ShowWindow(SW_HIDE);
			m_stRestoreLbl.ShowWindow(SW_SHOW);
			m_btnRestore.SetFocus();
			return;
		case 9:
			g_focusState = 10;
			m_stRestoreLbl.ShowWindow(SW_HIDE);
			m_stOkLbl.ShowWindow(SW_SHOW);
			m_btnOk.SetFocus();
			return;
		default:
			g_focusState = 0;
			m_stOkLbl.ShowWindow(SW_HIDE);
			g_curItem = 0;
			m_edit1.SetFocus();
			RefreshValues();
			return;
		}
	}
	// Shift+Tab: the same ring backwards. No `else`: every path above returns, and an else would
	// add a jump over it (MSVC14 emits one; the original has none).
	switch (g_focusState) {
	case 0:
		switch (g_curItem) {
		case 0:
			g_focusState = 10;
			g_curItem = -1;
			RefreshValues();
			m_stOkLbl.ShowWindow(SW_SHOW);		// (no SetFocus here, as in the original)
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
	case 8:
		g_focusState = 0;
		g_curItem = 7;
		m_edit8.SetFocus();
		m_stSaveLbl.ShowWindow(SW_HIDE);
		RefreshValues();
		return;
	case 9:
		g_focusState = 8;
		m_stRestoreLbl.ShowWindow(SW_HIDE);
		m_stSaveLbl.ShowWindow(SW_SHOW);
		m_btnSave.SetFocus();
		return;
	default:
		g_focusState = 9;
		m_stOkLbl.ShowWindow(SW_HIDE);
		m_stRestoreLbl.ShowWindow(SW_SHOW);
		m_stRestoreLbl.SetFocus();		// original: the label, not the Restore button
		break;
	}
}

// Original: 0x417bc2 1279
BOOL CFactPresetSimpleDlg::PreTranslateMessage(MSG* pMsg)
{
	// switch index temporary [ebp-0x8]; `this` [ebp-0x4]
	if (pMsg->message == WM_KEYUP && pMsg->wParam == VK_SHIFT)
		g_bShiftDown = 0;
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_SHIFT)
			g_bShiftDown = 1;
		switch (pMsg->wParam) {
		case VK_TAB:
			NextField();
			return TRUE;
		// Q W E R T Y U I select field 0..7. Original behaviour: they set focus state 1 (the
		// CFactPresetDlg field state); here fields use state 0, so Enter and the arrows do nothing
		// until Tab or a scroll resets it.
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
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			g_nStep = 32000;
			StepValue();
			return TRUE;
		case VK_END:
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			g_nStep = -32000;
			StepValue();
			return TRUE;
		case VK_PRIOR:
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			g_nStep = 20;
			StepValue();
			return TRUE;
		case VK_NEXT:
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			g_nStep = -20;
			StepValue();
			return TRUE;
		case VK_UP:
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 0) {
				g_nStep = 1;
				StepValue();
				return TRUE;
			}
			break;
		case VK_DOWN:
			if (g_focusState == 8) return TRUE;
			if (g_focusState == 9) return TRUE;
			if (g_focusState == 10) return TRUE;
			if (g_focusState == 0) {
				g_nStep = -1;
				StepValue();
				return TRUE;
			}
			break;
		case VK_ESCAPE:
			OnOK();				// virtual: CDialog::OnOK (no save prompt)
			return TRUE;
		case VK_RETURN:
			if (g_focusState == 0) {
				ApplyEditValue();
				return TRUE;
			}
			if (g_focusState == 8) {
				OnSave();
				return TRUE;
			}
			if (g_focusState == 9) {
				OnRestore();
				return TRUE;
			}
			if (g_focusState == 10) {
				OnOK();			// virtual: CDialog::OnOK
				return TRUE;
			}
			break;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x41815a 327
void CFactPresetSimpleDlg::OnRestore()
{
	CGlobals glob;						// [ebp-0x1c]
	int nData;							// [ebp-0x14]
	MSG msg;							// [ebp-0x38]
	int nResult;							// [ebp-0x3c]  stored, never read
	// `this` [ebp-0x40]

	BeginWaitCursor();
	nData = 0;
	g_focusState = 10;
	g_curItem = -1;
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

// Original: 0x4182a1 176
void CFactPresetSimpleDlg::OnSave()
{
	int nData;							// [ebp-0x4]
	MSG msg;							// [ebp-0x20]
	int nResult;							// [ebp-0x24]  stored, never read
	// `this` [ebp-0x28]

	nData = 0;
	g_focusState = 9;
	g_curItem = -1;
	m_stRestoreLbl.ShowWindow(SW_HIDE);
	m_stOkLbl.ShowWindow(SW_HIDE);
	nResult = g_pEcs->WriteReg(g_chsItems[11], nData, 1);		// chs item +0x16: save
	ReadAllValues();
	g_bModified = 0;
	if (m_bSavePrompt == 0)
		m_stSaveLbl.ShowWindow(SW_SHOW);
	while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
		;
}

// Original: 0x418351 688
HBRUSH CFactPresetSimpleDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)m_pBrushDlg->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SetBkMode(TRANSPARENT);
		if (pWnd == &m_btnSave && g_focusState == 9)
			pDC->SetTextColor(RGB(0xff, 0, 0));
		return (HBRUSH)g_pBrush57c->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(RGB(0, 0, 0));
		return (HBRUSH)m_pBrushList->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		if (pWnd == &m_stSaveLbl)
			return (HBRUSH)m_pBrushLabel->GetSafeHandle();
		if (pWnd == &m_stRestoreLbl)
			return (HBRUSH)m_pBrushLabel->GetSafeHandle();
		if (pWnd == &m_stOkLbl)
			return (HBRUSH)m_pBrushLabel->GetSafeHandle();
		return (HBRUSH)m_pBrushStatic->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_SCROLLBAR) {
		if (pWnd == &m_scroll1 && g_curItem == 0)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll2 && g_curItem == 1)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll3 && g_curItem == 2)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll4 && g_curItem == 3)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll5 && g_curItem == 4)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll6 && g_curItem == 5)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll7 && g_curItem == 6)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
		if (pWnd == &m_scroll8 && g_curItem == 7)
			return (HBRUSH)m_pBrushSel->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x418601 143 (button 2 "OK"; not the virtual OnOK, see the header)
void CFactPresetSimpleDlg::OnOk()
{
	CSgModeGuard sgMode0;				// [ebp-0x14]  never used
	int nRet;							// [ebp-0x10]
	// `this` [ebp-0x18]

	// No ExitSgMode / MonitorExitService here (UNSURE whether that is intended; the caller
	// CMainFrame::OnFactPreset 0x41cf98 does not do them either).
	if (g_bEcsLinkFailed == 0 && g_bModified == 1) {
		nRet = AfxMessageBox("Do you save previous mode ?", MB_YESNO | MB_ICONQUESTION);
		if (nRet == IDYES)
			OnSave();
		g_bModified = 0;
	}
	CDialog::OnOK();
}

// Original: 0x418690 43 CFactPresetSimpleDlg::`scalar deleting destructor' (compiler-generated COMDAT)
