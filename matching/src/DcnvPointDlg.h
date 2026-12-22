// DcnvPointDlg.h : header file for the CDcnvPointDlg dialog (DCnv point grid, IDD 153)
//
// Matching source for TU #11 (tu_map.md: 0x40a630-0x40ae7f). Layout: layouts/dlgpreset.h
// L_CDcnvPointDlg (size 0x16c). vtable 0x4502f8: slot 1 = scalar deleting dtor 0x40acd0 (COMDAT),
// 12 GetMessageMap, 17 GetEventSinkMap, 35 DoDataExchange, 49 OnInitDialog.
// A modeless child of CStepDlg (CStepDlg::m_pDcnvDlg, ProcStepDlg.cpp): a click in the grid is
// passed to the step dialog with WM_USER+100.
// No destructor is declared: the implicit one is the COMDAT 0x40ad70, emitted in this TU.
// UNSURE: member names are ours.

#if !defined(AFX_DCNVPOINTDLG_H__WINDAS__INCLUDED_)
#define AFX_DCNVPOINTDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// The ProcStepDlg.cpp globals used here (g_nGridCols/Rows, g_nDcnvResetReg, g_nDcnv4e8..4f4) are
// declared in ProcStepDlg.h, their owner's header (g_nDcnv4f4 is CStepDlg* now, one type).

//{{AFX_INCLUDES()
#include "msflexgrid.h"
//}}AFX_INCLUDES

/////////////////////////////////////////////////////////////////////////////
// CDcnvPointDlg dialog

class CDcnvPointDlg : public CDialog
{
// Construction
public:
	CDcnvPointDlg(CWnd* pParent = NULL);   // standard constructor
	BOOL DrawGrid();
	void MarkPoint(short nCol, short nRow);

	/*0x060*/ short m_nCellW;
	/*0x062*/ short m_nCellH;

// Dialog Data
	//{{AFX_DATA(CDcnvPointDlg)
	enum { IDD = IDD_DCNV_POINT };
	/*0x064*/ CButton	m_btnClear;
	/*0x0a4*/ CButton	m_btnJump;
	/*0x0e4*/ CButton	m_btnSave;
	/*0x124*/ CMSFlexGrid	m_grid;
	//}}AFX_DATA

	/*0x164*/ CDcnvPointDlg* m_pSelf;	// = this in the ctor; DrawGrid moves the window through it
	/*0x168*/ short m_nMarkCol;
	/*0x16a*/ short m_nMarkRow;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDcnvPointDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDcnvPointDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSave();
	afx_msg void OnClickGrid();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DCNVPOINTDLG_H__WINDAS__INCLUDED_)
