// FactPresetDlg2.h : interface of the CFactPresetSimpleDlg class (simple Fact_preset dialog, IDD 108)
//
// Matching source for TU #20 (tu_map.md: 0x415740-0x4186bf). File name from tu_map.csv (a guess).
// Layout: layouts/dlgpreset.h L_CFactPresetSimpleDlg (size 0xa5c, CDialog base 0x60 in MFC 4.2).
// vtable 0x450e60 (vtables_ordered.md): 1 scalar deleting dtor (0x418690, COMDAT), 12 GetMessageMap,
// 35 DoDataExchange, 38 PreTranslateMessage, 49 OnInitDialog. Slot 51 stays CDialog::OnOK, so the
// handler of button 2 is not named OnOK (it would override the virtual): called OnOk here.
// Message map 0x450dc8 (msgmaps_ordered.md, 5 entries): OnHScroll, OnRestore (1027), OnSave (1026),
// OnCtlColor, OnOk (2).
// UNSURE: member and method names (tu_map.csv / NAMES.md); only decorated names depend on them.

#if !defined(AFX_FACTPRESETDLG2_H__WINDAS__INCLUDED_)
#define AFX_FACTPRESETDLG2_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FactPresetDlg.h"		// shared preset globals, CGlobals, CSgModeGuard, resource.h

/////////////////////////////////////////////////////////////////////////////
// CFactPresetSimpleDlg dialog
//
// Field i (0..7, g_curItem) uses m_scroll<i+1>, m_edit<i+1>, m_stName<i+1>; the controls are
// declared in reverse field order (field 0 has the highest offset), as the ctor and DDX show.

class CFactPresetSimpleDlg : public CDialog
{
// Construction
public:
	CFactPresetSimpleDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CFactPresetSimpleDlg)
	enum { IDD = IDD_FACT_PRESET_SIMPLE };
	/*0x060*/ CStatic	m_stOkLbl;			// IDC_OK (1076)
	/*0x0a0*/ CButton	m_btnOk;			// IDCANCEL (2), caption "OK"
	/*0x0e0*/ CStatic	m_st1028;			// IDC_STATIC_1028 (never used)
	/*0x120*/ CButton	m_btnSave;			// IDC_SAVE
	/*0x160*/ CButton	m_btnRestore;		// IDC_RESTORE
	/*0x1a0*/ CStatic	m_stReg8;			// IDC_REG8 (1044)
	/*0x1e0*/ CStatic	m_stReg7;			// IDC_REG7
	/*0x220*/ CStatic	m_stReg6;			// IDC_REG6
	/*0x260*/ CStatic	m_stReg5;			// IDC_REG5
	/*0x2a0*/ CStatic	m_stReg4;			// 1040 IDC_DISPLAY_DATA (resource.h name of another dialog)
	/*0x2e0*/ CStatic	m_stReg3;			// 1039 IDC_GO
	/*0x320*/ CStatic	m_stReg2;			// 1038 IDC_DATA_LIST
	/*0x360*/ CStatic	m_stReg1;			// 1037 IDC_REG1
	/*0x3a0*/ CStatic	m_stName8;			// IDC_STATIC_1025
	/*0x3e0*/ CStatic	m_stName7;			// IDC_STATIC_1023
	/*0x420*/ CStatic	m_stName6;			// IDC_STATIC_1021
	/*0x460*/ CStatic	m_stName5;			// IDC_STATIC_1019
	/*0x4a0*/ CStatic	m_stName4;			// IDC_STATIC_1017
	/*0x4e0*/ CStatic	m_stName3;			// IDC_STATIC_1015
	/*0x520*/ CStatic	m_stName2;			// IDC_STATIC_1013
	/*0x560*/ CStatic	m_stName1;			// IDC_STATIC_1011
	/*0x5a0*/ CStatic	m_stSaveLbl;		// IDC_SAVE_1074
	/*0x5e0*/ CStatic	m_stRestoreLbl;		// IDC_RESTORE_1075
	/*0x620*/ CScrollBar	m_scroll8;		// IDC_SCROLLBAR_1009
	/*0x660*/ CScrollBar	m_scroll7;
	/*0x6a0*/ CScrollBar	m_scroll6;
	/*0x6e0*/ CScrollBar	m_scroll5;
	/*0x720*/ CScrollBar	m_scroll4;
	/*0x760*/ CScrollBar	m_scroll3;
	/*0x7a0*/ CScrollBar	m_scroll2;
	/*0x7e0*/ CScrollBar	m_scroll1;		// IDC_SCROLLBAR_1002
	/*0x820*/ CEdit	m_edit8;				// IDC_EDIT_1024
	/*0x860*/ CEdit	m_edit7;
	/*0x8a0*/ CEdit	m_edit6;
	/*0x8e0*/ CEdit	m_edit5;
	/*0x920*/ CEdit	m_edit4;
	/*0x960*/ CEdit	m_edit3;
	/*0x9a0*/ CEdit	m_edit2;
	/*0x9e0*/ CEdit	m_edit1;				// IDC_EDIT_1010
	//}}AFX_DATA

	/*0xa20*/ CBrush*	m_pBrushDlg;		// 0xb4dcf0  CTLCOLOR_DLG
	/*0xa24*/ CBrush*	m_pBrush2;			// 0xdcdc64  never used
	/*0xa28*/ CBrush*	m_pBrush3;			// 0xdcb4f0  never used
	/*0xa2c*/ CBrush*	m_pBrush4;			// 0xdcb4f0  never used
	/*0xa30*/ CBrush*	m_pBrushList;		// 0xffffc8  CTLCOLOR_LISTBOX
	/*0xa34*/ CBrush*	m_pBrushStatic;		// 0xb4dcf0  CTLCOLOR_STATIC
	/*0xa38*/ CBrush*	m_pBrushLabel;		// 0x6464fa  Save / Restore / OK labels
	/*0xa3c*/ CBrush*	m_pBrushSel;		// 0x0000ff  scroll bar of the selected field
	/*0xa40*/ CFont		m_font;				// "Courier" (created, never selected)
	/*0xa48*/ short		m_nValue[8];		// current register values
	/*0xa58*/ BYTE		m_byUnused[2];		// UNSURE: not referenced (alignment of the next short?)
	/*0xa5a*/ short		m_bSavePrompt;		// 0 in the ctor; OnSave shows the Save label when 0

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFactPresetSimpleDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	void ReadAllValues();
	void RefreshValues();
	int SignExtend8(int nValue);
	void ApplyEditValue();
	int StepValue();
	void NextField();
	virtual ~CFactPresetSimpleDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CFactPresetSimpleDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnRestore();
	afx_msg void OnSave();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnOk();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FACTPRESETDLG2_H__WINDAS__INCLUDED_)
