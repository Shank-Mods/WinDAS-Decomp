// ModelSelDlg.h : header file for the CModelSelDlg dialog (model selection grid, IDD 130)
//
// Matching source for TU #30 (tu_map.md: 0x422960-0x42472f). Layout: layouts/dlgdata.h
// L_CModelSelDlg (size 0x160). vtable 0x451860: 1 scalar deleting dtor 0x424700 (COMDAT),
// 12 GetMessageMap, 17 GetEventSinkMap, 35 DoDataExchange, 38 PreTranslateMessage,
// 49 OnInitDialog, 51 OnOK, 52 OnCancel.
// Message map 0x4517a0: ON_WM_CTLCOLOR. Event sink map 0x4517d8: grid 1102 Click / DblClick.
// UNSURE: member and method names are ours (tu_map.csv / NAMES.md where they exist).

#if !defined(AFX_MODELSELDLG_H__WINDAS__INCLUDED_)
#define AFX_MODELSELDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "msflexgrid.h"
#include "ModelSelDisp.h"	// MODEL_ROW, CModelDisplayTable, MODEL_REC, LOOKUP_REC, CUSTOMER_REC

// The dialog brushes g_pBrush56c..580: Service.h (integration.md group B).

// Globals defined in ModelSelDlg.cpp
extern CString				g_unusedModelNames[8];		// 0x45fef4  never read
extern CModelDisplayTable	g_modelDisplayTableObj;		// 0x45fef0
extern MODEL_ROW*			g_modelDisplayTable;		// 0x45feec
extern short				g_nModelGridRows;			// 0x45fee8

/////////////////////////////////////////////////////////////////////////////
// CModelSelDlg dialog

class CModelSelDlg : public CDialog
{
// Construction
public:
	void SortByCustomer();
	void SortByChassis();
	void SortByName();
	void SaveLookups(short nKind);
	void LoadLookups(short nKind);
	void FillGrid(short nMode, short nCount);
	CModelSelDlg(CWnd* pParent = NULL);   // standard constructor
	~CModelSelDlg();

	/*0x060*/ MODEL_REC*	m_pModels;
	/*0x064*/ BYTE			m_unk064[6];	// UNSURE: never used
	/*0x06a*/ short			m_nModels;
	/*0x06c*/ LOOKUP_REC*	m_pCya;			// mdlsel.cya
	/*0x070*/ short			m_nCya;
	/*0x074*/ CUSTOMER_REC*	m_pCus;			// mdlsel.cus
	/*0x078*/ short			m_nCus;
	/*0x07c*/ LOOKUP_REC*	m_pCmm;			// mdlsel.cmm
	/*0x080*/ short			m_nCmm;
	/*0x084*/ LOOKUP_REC*	m_pMai;			// mdlsel.mai
	/*0x088*/ short			m_nMai;
	/*0x08a*/ BYTE			m_unk08a[6];	// UNSURE: never used
	/*0x090*/ short			m_nRows;
	/*0x092*/ short			m_nUnused092;	// UNSURE: never used; keeps m_nDisplay at +0x94
	/*0x094*/ short			m_nDisplay;
	/*0x098*/ short*		m_pOrder;
	/*0x09c*/ short*		m_pOrderCur;

// Dialog Data
	//{{AFX_DATA(CModelSelDlg)
	enum { IDD = IDD_MODEL_SEL };
	/*0x0a0*/ CStatic		m_stcModel;
	/*0x0e0*/ CListBox		m_list;
	/*0x120*/ CMSFlexGrid	m_grid;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModelSelDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModelSelDlg)
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnClickGrid();
	afx_msg void OnDblClickGrid();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODELSELDLG_H__WINDAS__INCLUDED_)
