// ProcStepDlg.h : interface of the CStepDlg class (the .prc procedure step dialog / runner)
//
// Matching source for TU #39 (tu_map.md: 0x42d310-0x43892f, file name a guess: "ProcStepDlg.cpp").
// NAMES.md uses both CStepDlg and CPrcRunDlg for this one class (vtable 0x451db8); CStepDlg is used.
// Layout: layouts/prc.h L_CStepDlg (size 0x84b0, CDialog base 0x60 bytes in MFC 4.2).
// vtable 0x451db8 (vtables_ordered.md): overrides = 1 scalar deleting dtor (0x4387a0, COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 38 PreTranslateMessage, 49 OnInitDialog, 51 OnOK, 52 OnCancel.
// Message map 0x451cc0 (msgmaps_ordered.md, 9 entries): OnCtlColor, OnHScroll, OnButton1..5
// (ON_COMMAND 129..133), OnTimer, OnGotoStep (ON_MESSAGE WM_USER+0x64).
// UNSURE: method names come from NAMES.md / tu_map.csv; only decorated names depend on them.

#if !defined(AFX_PROCSTEPDLG_H__WINDAS__INCLUDED_)
#define AFX_PROCSTEPDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Integration (integration.md 5.5): the stand-ins this header carried for CDcnvPointDlg, CMdlData,
// CStdData / STD_*, CGlobals, CMsgFile, CFailureDlg, CFactPresetDlg, CFactPresetSimpleDlg and
// CManualSgDlg, and SgPrcShared.h, are gone; ProcStepDlg.cpp includes the real headers. Only a
// pointer to CDcnvPointDlg is needed here.
class CDcnvPointDlg;

/////////////////////////////////////////////////////////////////////////////
// Resource IDs (values and names from src/ui/resource.h; the original resource.h is lost)

#ifndef IDD_STEP
#define IDD_STEP						135
#define IDD_DCNV_POINT					153
#define IDC_LIST_1069					1069	// CListBox: step log
#define IDC_STEP_NO						1070	// CStatic: step number
#define IDC_STEP_EDIT					1071	// CEdit: signal status
#define IDC_STEP_NAME					1072	// CStatic: step name
#endif
// The F1..F5 buttons are created at run time with IDs 129..133 (ON_COMMAND entries 2..6).
// UNSURE: symbol names; resource.h has only IDC_BUTTON_129 for 129 (130..133 are reused names).
#define IDC_STEP_BUTTON1				129
#define IDC_STEP_BUTTON2				130
#define IDC_STEP_BUTTON3				131
#define IDC_STEP_BUTTON4				132
#define IDC_STEP_BUTTON5				133
#define WM_STEP_GOTO					(WM_USER + 0x64)

/////////////////////////////////////////////////////////////////////////////
// CStepDlg dialog

class CStepDlg : public CDialog
{
// Construction
public:
	CStepDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CStepDlg)
	enum { IDD = IDD_STEP };
	//}}AFX_DATA

// Attributes
public:
	CButton*	m_pButton[5];			/*0x0060*/	// F1..F5
	CEdit*		m_pJumpLabel[5];		/*0x0074*/	// debug: jump target per button
	CScrollBar*	m_pSlider[8];			/*0x0088*/
	CEdit*		m_pSliderEdit[8];		/*0x00a8*/
	CStatic*	m_pSliderName[8];		/*0x00c8*/
	CStatic*	m_pReadbackValue[8];	/*0x00e8*/
	CStatic*	m_pReadbackName[8];		/*0x0108*/
	CDcnvPointDlg*	m_pDcnvDlg;			/*0x0128*/
	CEdit*		m_pProductEdit[3];		/*0x012c*/	// year / week / serial
	short		m_nToggleFlag[3];		/*0x0138*/	// SG type 9 colour toggles (never initialised)
	short		m_nToggleReg[3];		/*0x013e*/
	short		m_nLayout[10];			/*0x0144*/	// slider-row layout saved by OnInitDialog (g_nSldLeft..g_nNameRight); SetupSliders reads it
	BYTE		m_byUnk158[6];			/*0x0158*/	// UNSURE: no access found
	BYTE		m_byRec[0x100][0x82];	/*0x015e*/	// .prc records (0x80 used, 0x82 stride)
	BYTE*		m_pRec;					/*0x8360*/	// = m_byRec[0] (OnInitDialog)
	CString		m_strTitle;				/*0x8364*/	// UNSURE: use not traced
	short		m_n8368;				/*0x8368*/	// 1 in OnInitDialog; OnGotoStep 0x434c47 reads/writes it. UNSURE: meaning

	//{{AFX_DATA(CStepDlg)
	CEdit		m_editSignal;			/*0x836c*/	// IDC_STEP_EDIT
	CStatic		m_staticStepName;		/*0x83ac*/	// IDC_STEP_NAME
	CListBox	m_listLog;				/*0x83ec*/	// IDC_LIST_1069
	CStatic		m_staticStepNo;			/*0x842c*/	// IDC_STEP_NO
	CButton		m_btnDebug;				/*0x846c*/	// IDOK, shown in debug mode only
	//}}AFX_DATA

	short		m_nProductMode;			/*0x84ac*/	// 1 while the 0x1C product-info screen is up

// Operations
public:
	void LoadPrc();
	void SetInternalColor(BYTE byRgb);
	void RunSteps();
	void ShowSignalStatus();
	void ExecStep();
	void ShowMessages();
	void HideMessageRows(short nFrom);
	void HideSliderRows(short nFrom);
	void HideButtons(short nFrom);
	void ShowButtons();
	void ShowReadback();
	void ShowProductInfo(int nUnused);
	void HideProductInfo(int nUnused);
	void SetupSliders(short bWide);
	void FixupButtonJumps();
	void OnStepButton(short nButton);
	void WriteProductInfo();
	int SignExtend8(int nValue);
	void ResetJobRegs();
	int SgSetSignalPatternRgb(short nSignal, short nPattern, short nRgb);
	void PrcWait(BYTE byCode);
	void JobMath(char* pszExpr);
	int ApplySliderStep();
	void ApplySliderEdit();
	void HandleTabKey();
	void JobPolaritySweep();
	void JobPolarityShow();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStepDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CStepDlg();

protected:
	// Generated message map functions
	//{{AFX_MSG(CStepDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnGotoStep(WPARAM wParam, LPARAM lParam);	// UNSURE: void (no return value set, 0x434c47); MFC14 ON_MESSAGE needs a cast
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	afx_msg void OnButton3();
	afx_msg void OnButton4();
	afx_msg void OnButton5();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// Globals defined in ProcStepDlg.cpp (.bss 0x460058-0x460533). Names follow layouts/prc.h where it
// names them, else the address. Defined in ProcStepDlg.cpp in reverse address order (VC6 placed this
// TU's .bss in reverse declaration order: the $E order g_stepFont1..5 / g_fontStepBig / g_prcButtonLabels
// runs from high to low addresses). UNSURE: array-vs-scalar for the address-named ones.

// .data (initialised, before this TU's first string literal 0x45bab8 "NON"): the CDcnvPointDlg grid
// size. Integration (integration.md group D): defined nowhere before. UNSURE: could be the tail of
// ProcSelDlg's .data instead.
extern short	g_nGridCols;			// 0x45bab4  (initial 3)
extern short	g_nGridRows;			// 0x45bab6  (initial 3)

// 0x460514..0x460533 are NOT globals: they are the "" string literals of ExecStep (1, 0x460514) and
// JobMath (7, 0x460518..0x460530, in source order). VC6 emits all-zero string literals into .bss
// (4-byte aligned, after the TU's globals). Write "" in the source.
extern short	g_nDcnvX;				// 0x460510
extern short	g_nDcnvY;				// 0x46050e
extern short	g_nDcnvResetReg;		// 0x46050c  also CDcnvPointDlg::OnSave
extern BYTE		g_byRowJumps[16];		// 0x4604fc  UNSURE: 15 used
extern CStepDlg*	g_pStepDlg;			// 0x4604f8
extern CStepDlg*	g_nDcnv4f4;			// 0x4604f4  = this at the end of OnInitDialog; read by CDcnvPointDlg (prc.h: holder).
										// UNSURE: type (CDcnvPointDlg::OnClickGrid only calls CWnd::SendMessage on it, so
										// CWnd* would give the same code; one type now, CStepDlg*)
extern int		g_nDcnv4f0;				// 0x4604f0
extern int		g_nDcnv4ec;				// 0x4604ec
extern int		g_nDcnv4e8;				// 0x4604e8
extern short	g_nDcnvTable[48][4];	// 0x460368
extern short	g_nSgCacheSignal;		// 0x460366  UNSURE: which of the four is which
extern short	g_nSgCachePattern;		// 0x460364
extern short	g_nSgCacheRgb;			// 0x460362
extern short	g_nSgCache360;			// 0x460360
extern short	g_nAutoAdvance;			// 0x46035e
extern short	g_nCurStep;				// 0x46035c
extern short	g_nStepCount;			// 0x46035a
// 0x460358 is g_nBtnIds[4] (ExecStep case 0x19 stores 0 there), not a separate global
extern short	g_nBtnIds[5];			// 0x460350
extern short	g_nJumps[5];			// 0x460344
extern short	g_nMsgIds[8];			// 0x460334
extern short	g_nAdjRegs[8];			// 0x460324
extern short	g_nMonRegs[8];			// 0x460314
extern short	g_nMonDelays[8];		// 0x460304
extern short	g_nMonVals[4];			// 0x4602fc
extern short	g_nProductRegs[6];		// 0x4602f0
extern short	g_nLinked[8];			// 0x4602e0
extern short	g_nButtonsShown;		// 0x4602dc
extern short	g_nSlidersShown;		// 0x4602da
extern short	g_nReadbacksShown;		// 0x4602d8
extern CFont	g_stepFont1, g_stepFont2, g_stepFont3, g_stepFont4, g_stepFont5;	// 0x4602d0 .. 0x4602b0
extern CFont	g_fontStepBig;			// 0x4602a8
extern short	g_nV[104];				// 0x4601d8  V1..V100 (V[0] unused); UNSURE: 101 + padding
extern char		g_byVSet[104];			// 0x460170  V set flags (char: every read is movsx byte)
extern short	g_nRsvRegs[26];			// 0x46013c  UNSURE: 25 + padding
extern short	g_nRsvVals[26];			// 0x460108
extern char		g_byRsvValid;			// 0x460106
extern short	g_nRgbVals[3];			// 0x460100
extern short	g_nDcnvCond;			// 0x4600fc
extern CString	g_prcButtonLabels[24];	// 0x46009c
extern short	g_nBtnLeft, g_nBtnTop, g_nBtnRight, g_nBtnBottom, g_nBtnDx, g_nBtnDy, g_nJmpLeft, g_nJmpRight,
				g_nSldLeft, g_nSldTop, g_nSldRight, g_nSldBottom, g_nSldDx, g_nSldDy, g_nEdtLeft, g_nEdtRight,
				g_nNameLeft, g_nNameRight, g_nPrdLeft, g_nPrdRight;
										// 0x46009a .. 0x460074  OnInitDialog layout values
extern CBrush*	g_pBrush1;				// 0x460070  RGB(0xc8,0x8c,0xbe)  (prc.h: 0xbe8cc8)
extern CBrush*	g_pBrush2;				// 0x46006c
extern CBrush*	g_pBrush3;				// 0x460068
extern CBrush*	g_pBrush4;				// 0x460064
extern CBrush*	g_pBrush5;				// 0x460060
extern CBrush*	g_pBrush6;				// 0x46005c
extern CBrush*	g_pBrush7;				// 0x460058

/////////////////////////////////////////////////////////////////////////////
// Declarations of other TUs used by this TU (hoisted from the four parts)

/////////////////////////////////////////////////////////////////////////////
// .prc records held in CStepDlg::m_byRec (layouts/prc.h L_PrcHeader / L_PrcStep / L_PrcSlot).
// UNSURE: the original's struct names, and whether the member was declared as `PRC_REC m_rec[0x100]`
// (word fields are addressed in the struct-member form `lea r,[this + n*0x82 + 0x15e]; [r + i*2 + d]`).
// STEPREC() keeps the BYTE m_byRec[0x100][0x82] member declaration.

typedef struct tagPRC_HEADER {			// record 0, 0x80 bytes
	char	szChassis[0xc];				/*0x00*/
	char	szTitle[0x1e];				/*0x0c*/
	short	nStepCount;					/*0x2a*/	// includes the END record
	BYTE	byUnk2c[0x54];				/*0x2c*/
} PRC_HEADER;

// Step record (records 1..stepCount): 0x80 bytes from the file + 2 unused bytes (0x82 stride).
typedef struct tagPRC_REC {
	char	szName[20];					/*0x00*/
	BYTE	bySignal;					/*0x14*/
	BYTE	byPattern;					/*0x15*/
	BYTE	byRgb;						/*0x16*/
	BYTE	byWait;						/*0x17*/
	BYTE	byUnk18;					/*0x18*/
	BYTE	byCode;						/*0x19*/
	union {								/*0x1a*/
		BYTE	raw[0x66];
		struct {						// 0x01, 0x02, 0x1B, 0x1E, 0x1F
			short	nMsgIds[8];			/*0x1a*/
			BYTE	byBtnIds[5];		/*0x2a*/
			BYTE	byJumps[5];			/*0x2f*/
			short	nAdjRegs[8];		/*0x34*/
			short	nMonRegs[8];		/*0x44*/
			short	nMonDelays[8];		/*0x54*/
		} screen;
		struct {						// 0x1D
			short	nMsgIds[8];			/*0x1a*/
			BYTE	byBtnIds[5];		/*0x2a*/
			BYTE	byJumps[5];			/*0x2f*/
			short	nAdjRegs[8];		/*0x34*/
			short	nUnk44;				/*0x44*/
			short	nMonRegs[2];		/*0x46*/
			short	nTriggerReg;		/*0x4a*/
			short	nTriggerValue;		/*0x4c*/
		} result;
		struct {						// 0x1C
			short	nMsgIds[8];			/*0x1a*/
			BYTE	byBtnIds[5];		/*0x2a*/
			BYTE	byJumps[5];			/*0x2f*/
			short	nRegs[6];			/*0x34*/
		} product;
		struct {						// 0x07, 0x08
			short	nRegs[25];			/*0x1a*/
			BYTE	byV[25];			/*0x4c*/
		} regVar;
		struct {						// 0x09
			short	nRegs[25];			/*0x1a*/
			short	nValues[25];		/*0x4c*/
		} regWrite;
		struct {						// 0x0C
			char	szExpr[0x66];		/*0x1a*/
		} math;
		struct {						// 0x0E
			BYTE	byV;				/*0x1a*/
		} abl;
		struct {						// 0x0F
			short	nRegs[25];			/*0x1a*/
		} rsv;
		struct {						// 0x12, 0x13
			short	nRegs[3];			/*0x1a*/
			BYTE	byJumps[3];			/*0x20*/
		} rgb;
		struct {						// 0x14
			short	nIre;				/*0x1a*/
			short	nBox;				/*0x1c*/
		} ire;
		struct {						// 0x15
			short	nMode;				/*0x1a*/
			BYTE	byV[25];			/*0x1c*/
			BYTE	byResultV;			/*0x35*/
		} maxMin;
		struct {						// 0x16
			short	nSetReg;			/*0x1a*/
			short	nToggleReg[3];		/*0x1c*/
		} sgSet;
		struct {						// 0x17
			BYTE	byCols;				/*0x1a*/
			BYTE	byRows;				/*0x1b*/
			BYTE	byRowJumps[15];		/*0x1c*/
			BYTE	byUnk2b[11];		/*0x2b*/
			short	nResetReg;			/*0x36*/
		} dcnvCond;
		struct {						// 0x18
			short	nBaseRegs[11];		/*0x1a*/
			short	nValues[11];		/*0x30*/
			BYTE	byCounts[11];		/*0x46*/
		} dcnvRst;
		struct {						// 0x19
			BYTE	byX;				/*0x1a*/
			BYTE	byY;				/*0x1b*/
			short	nAdjRegs[8];		/*0x1c*/
			BYTE	byBtnIds[5];		/*0x2c*/
			BYTE	byJumps[5];			/*0x31*/
			short	nMsgIds[5];			/*0x36*/
		} dcnvAdj;
		struct {						// 0x1A (RunSteps)
			short	nColumn;			/*0x1a*/	// 1..4
			short	nRegs[48];			/*0x1c*/
		} dcnvTable;
	} p;
	BYTE	byPad80[2];					/*0x80*/	// never read or written
} PRC_REC;

#define STEPREC(n)	(((PRC_REC*)m_byRec)[n])

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROCSTEPDLG_H__WINDAS__INCLUDED_)
