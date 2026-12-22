// MpuDlg.h : header file for the CMpuDlg dialog (write the model's MPU defaults, IDD 138)
//
// Matching source for TU #33 (tu_map.md: 0x425f70-0x42824f). Layout: layouts/dlgdata.h
// L_CMpuDlg (size 0x160). vtable 0x4519a8: 1 scalar deleting dtor 0x428220 (COMDAT),
// 12 GetMessageMap, 35 DoDataExchange, 49 OnInitDialog, 51 OnOK.
// Message map 0x451940: ON_BN_CLICKED(1039) OnGo, ON_BN_CLICKED(1040) OnDisplayData, ON_WM_CTLCOLOR.
// Writes every .std block from the .mdl MPU_DATA pages / MPU_MODE grids to the monitor.
// UNSURE: member and method names are ours (tu_map.csv / names.tsv where they exist).

#if !defined(AFX_MPUDLG_H__WINDAS__INCLUDED_)
#define AFX_MPUDLG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// ECS transaction result (CEcsMonitor::WriteReg), as in SaveDataDlg.h / Service.cpp. UNSURE: name.
#ifndef ECS_ERR_LINK
#define ECS_ERR_LINK	0x20000001		// no answer on the bus ("Check RS232C line")
#endif

// Globals used here: SaveDataDlg.h (data-dialog globals) and Service.h (brushes).

/////////////////////////////////////////////////////////////////////////////
// CMpuDlg dialog

class CMpuDlg : public CDialog
{
// Construction
public:
	void MpuWriteBlockType4(short nBlock, int nMode);
	void MpuWriteBlockType3(short nBlock, int nMode);
	void MpuWriteBlockType2(short nBlock, int nData);
	void MpuWriteBlock(short nBlock, int nData, int nMode);
	BOOL MpuWriteDefaults();
	CMpuDlg(CWnd* pParent = NULL);   // standard constructor
	~CMpuDlg();

// Dialog Data
	//{{AFX_DATA(CMpuDlg)
	enum { IDD = IDD_MPU };
	/*0x060*/ CButton		m_btnGo;
	/*0x0a0*/ CButton		m_btnDisplay;
	/*0x0e0*/ CProgressCtrl	m_progress;
	/*0x120*/ CListBox		m_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMpuDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMpuDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGo();
	afx_msg void OnDisplayData();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MPUDLG_H__WINDAS__INCLUDED_)
