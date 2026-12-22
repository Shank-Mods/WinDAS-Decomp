// FactPresetDlg.h : interface of the CFactPresetDlg class (Fact_preset dialog, IDD 133)
//                   plus the preset state shared with CFactPresetSimpleDlg (FactPresetDlg2.cpp)
//                   and CControlSgDlg (ControlSgDlg.cpp).
//
// Matching source for TU #19 (tu_map.md: 0x410b60-0x4156df).
// The shared section below is also included by FactPresetDlg2.h and ControlSgDlg.h.
// UNSURE: class, member and global names are ours; only decorated names depend on them.

#if !defined(AFX_FACTPRESETDLG_H__WINDAS__INCLUDED_)
#define AFX_FACTPRESETDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "Service.h"			// CGlobals and the program globals (+ Ecs.h, StdData.h, ChsData.h, MdlData.h)
#include "SgCtrl.h"				// CSgCtrl, SG_TIMING, SG_PATTERN
#include "SgMode.h"			// CSgModeGuard (SgMode.cpp, TU #45)

/////////////////////////////////////////////////////////////////////////////
// The preset editing state shared with CFactPresetSimpleDlg / CControlSgDlg (g_bShiftDown,
// g_focusState, g_nRegMin/Max, g_nStep, g_nNewValue, g_curItem, g_nPresetSel, g_nCurTiming,
// g_bModified), the dialog brushes g_pBrush56c..580 and g_factPresetMarks lie in the .bss block
// 0x46056c-0x4605d8 that Service.cpp defines (integration.md group B): Service.h declares them.

/////////////////////////////////////////////////////////////////////////////
// FactPresetDlg.cpp globals (.data 0x45fbb8-0x45fbf5; all zero-initialised, so they are defined
// with initialisers or a constructor in FactPresetDlg.cpp). Only CFactPresetDlg uses them.

extern CFont		g_fontFactPreset;		// 0x45fbb8  "Courier" (CreateFont in the ctor)
extern short		g_nMonitorMode;			// 0x45fbc0  1-based mode the monitor reports (ShowSignalInfo)
extern short		g_nPresetValue[8];		// 0x45fbc4  current values of the 8 slider registers
extern CBrush*		g_pFpBrushSel;			// 0x45fbd4  scroll bar of the selected field (0xff)
extern CBrush*		g_pFpBrushLabel;		// 0x45fbd8  highlight labels (0x6464fa)
extern CBrush*		g_pFpBrushStatic;		// 0x45fbdc  statics (0xb4dcf0)
extern CBrush*		g_pFpBrushList;			// 0x45fbe0  list box (0xffffc8)
extern CBrush*		g_pFpBrush4;			// 0x45fbe4  (0xdcb4f0) never used
extern CBrush*		g_pFpBrush3;			// 0x45fbe8  (0xdcb4f0) never used
extern CBrush*		g_pFpBrush2;			// 0x45fbec  (0xdcdc64) never used
extern CBrush*		g_pFpBrushDlg;			// 0x45fbf0  dialog background (0xb4dcf0)
extern short		g_bSavePrompt;			// 0x45fbf4  1 while SelectTiming's "save?" prompt saves

/////////////////////////////////////////////////////////////////////////////
// CFactPresetDlg dialog (IDD 133)
//
// Layout: layouts/dlgpreset.h L_CFactPresetDlg (size 0xc64). vtable 0x450b30: 1 scalar deleting
// dtor (0x415340, COMDAT), 12 GetMessageMap, 35 DoDataExchange, 38 PreTranslateMessage,
// 49 OnInitDialog, 51 OnOK.
// Fields 1..8 are the 8 slider registers g_chsTiming->nHandle[0..7]; their controls are declared
// in reverse order (8 first), as the DDX order and the offsets show.

class CFactPresetDlg : public CDialog
{
// Construction
public:
	CFactPresetDlg(CWnd* pParent = NULL);	// standard constructor

	/*0x060*/ short	m_nMode;		// 0 = PRE timing list, else AVPRE; set by CMainFrame 0x41cf98
									// (never initialised by the ctor)

// Dialog Data
	//{{AFX_DATA(CFactPresetDlg)
	enum { IDD = IDD_FACT_PRESET };
	/*0x064*/ CStatic	m_stTimingLbl;		// IDC_TIMING
	/*0x0a4*/ CStatic	m_stRestoreLbl;		// IDC_RESTORE_1075
	/*0x0e4*/ CStatic	m_stOkLbl;			// IDC_OK
	/*0x124*/ CStatic	m_stSaveLbl;		// IDC_SAVE_1074
	/*0x164*/ CButton	m_btnSave;			// IDC_SAVE
	/*0x1a4*/ CButton	m_btnRestore;		// IDC_RESTORE
	/*0x1e4*/ CButton	m_btnOk;			// IDOK
	/*0x224*/ CStatic	m_stSync;			// IDC_EXT
	/*0x264*/ CStatic	m_stModel;			// IDC_STATIC_1051
	/*0x2a4*/ CStatic	m_stMarks;			// IDC_STATIC_1048
	/*0x2e4*/ CStatic	m_stReg8;			// IDC_REG8
	/*0x324*/ CStatic	m_stReg7;			// IDC_REG7
	/*0x364*/ CStatic	m_stReg6;			// IDC_REG6
	/*0x3a4*/ CStatic	m_stReg5;			// IDC_REG5
	/*0x3e4*/ CStatic	m_stReg4;			// IDC_DISPLAY_DATA
	/*0x424*/ CStatic	m_stReg3;			// IDC_GO
	/*0x464*/ CStatic	m_stReg2;			// IDC_DATA_LIST
	/*0x4a4*/ CStatic	m_stReg1;			// IDC_REG1
	/*0x4e4*/ CScrollBar	m_scroll8;		// IDC_SCROLLBAR_1009
	/*0x524*/ CScrollBar	m_scroll7;
	/*0x564*/ CScrollBar	m_scroll6;
	/*0x5a4*/ CScrollBar	m_scroll5;
	/*0x5e4*/ CScrollBar	m_scroll4;
	/*0x624*/ CScrollBar	m_scroll3;
	/*0x664*/ CScrollBar	m_scroll2;
	/*0x6a4*/ CScrollBar	m_scroll1;		// IDC_SCROLLBAR_1002
	/*0x6e4*/ CStatic	m_stDispSize;		// IDC_STATIC_1028
	/*0x724*/ CStatic	m_stHFreq;			// IDC_N0_KHZ
	/*0x764*/ CStatic	m_stVFreq;			// IDC_N0_HZ
	/*0x7a4*/ CStatic	m_stModeNo;			// IDC_MODE_NO
	/*0x7e4*/ CStatic	m_stSigNo;			// IDC_STATIC_1029
	/*0x824*/ CEdit		m_edit8;			// IDC_EDIT_1024
	/*0x864*/ CEdit		m_edit7;
	/*0x8a4*/ CEdit		m_edit6;
	/*0x8e4*/ CEdit		m_edit5;
	/*0x924*/ CEdit		m_edit4;
	/*0x964*/ CEdit		m_edit3;
	/*0x9a4*/ CEdit		m_edit2;
	/*0x9e4*/ CEdit		m_edit1;			// IDC_EDIT_1010
	/*0xa24*/ CStatic	m_stName8;			// IDC_STATIC_1025
	/*0xa64*/ CStatic	m_stName7;
	/*0xaa4*/ CStatic	m_stName6;
	/*0xae4*/ CStatic	m_stName5;
	/*0xb24*/ CStatic	m_stName4;
	/*0xb64*/ CStatic	m_stName3;
	/*0xba4*/ CStatic	m_stName2;
	/*0xbe4*/ CStatic	m_stName1;			// IDC_STATIC_1011
	/*0xc24*/ CListBox	m_listTiming;		// IDC_COMBOBOX_1001 (a list box here)
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFactPresetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	int SelectTiming();
	void MoveTimingSelection(char nDir);
	int StepValue();
	void ApplyEditValue();
	void ReadAllValues();
	void RefreshValues();
	void ShowSignalInfo();
	void ShowTimingName(int nIndex);
	int SignExtend8(int nValue);
	void NextField();
	virtual ~CFactPresetDlg();

protected:

	// Generated message map functions
	//{{AFX_MSG(CFactPresetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkTiming();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnRestore();
	afx_msg void OnSave();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FACTPRESETDLG_H__WINDAS__INCLUDED_)
