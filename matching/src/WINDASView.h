// WINDASView.h : interface of the CWINDASView class
//
// Matching source for TU #53 (tu_map.md: 0x445b90-0x44674a). Layout: layouts/ui.h L_CWINDASView
// (size 0x1c4). vtable 0x452698 (25 PreCreateWindow, 35 DoDataExchange, 38 PreTranslateMessage,
// 58 OnInitialUpdate, 61 OnUpdate, 62 OnDraw, 63..66 printing); message map 0x4525d0.
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_WINDASVIEW_H__WINDAS__INCLUDED_)
#define AFX_WINDASVIEW_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWINDASView;
// Globals defined in WINDASView.cpp
// UNSURE: owner TU and name (.bss 0x4607c0). g_nHaspViewCheck (0x46058a): Service.h.
extern CWINDASView*	g_pView;			// 0x4607c0

class CWINDASView : public CFormView
{
protected: // create from serialization only
	CWINDASView();
	DECLARE_DYNCREATE(CWINDASView)

public:
	//{{AFX_DATA(CWINDASView)
	enum { IDD = IDD_WINDAS_FORM };
	/*0x080*/ CAnimateCtrl	m_animate;
	/*0x0c0*/ CStatic	m_stFileName;
	/*0x100*/ CStatic	m_stFileLabel;
	/*0x140*/ CStatic	m_stBackground;
	/*0x180*/ CStatic	m_stModelName;
	//}}AFX_DATA
	/*0x1c0*/ CWINDASView*	m_pSelf;	// = this (ctor)

// Attributes
public:
	CWINDASDoc* GetDocument();

// Operations
public:
	CWINDASView* GetSelf();
	void LoadModel(CString strMdlFile);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWINDASView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWINDASView();

protected:
	void OnKeyF2ModelSel();
	void OnKeyF3Config();
	void OnKeyF5FactPreset();
	void OnKeyF6ContSg();

// Generated message map functions
protected:
	//{{AFX_MSG(CWINDASView)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnButton1();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in WINDASView.cpp
inline CWINDASDoc* CWINDASView::GetDocument()
   { return (CWINDASDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WINDASVIEW_H__WINDAS__INCLUDED_)
