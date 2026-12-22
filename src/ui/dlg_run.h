// Entry points for the dialogs whose MFC classes wrap portable logic (src/core/dlgpreset,
// src/core/dlgdata). The class declarations live in PresetDlgs.h / DataDlgs.h; those two headers
// cannot be included together (see apphost.h), so the callers (CMainFrame, CWINDASView, CStepDlg,
// CWINDASApp, the other dialogs) open them through these functions. Each one is what the original
// caller does inline: `CXxxDlg dlg(parent); dlg.DoModal();`.
#pragma once
#include <string>

class CWnd;
class CDcnvPointDlg;

// ---- dlgpreset (PresetDlgs.cpp) ----
void RunFactPresetDlg(CWnd* parent, int mode);   // dialog 133; mode = word +0x60 (0 = PRE timings)
void RunFactPresetSimpleDlg(CWnd* parent);       // 108
void RunContSgPatternDlg(CWnd* parent);          // 102
void RunControlSgDlg(CWnd* parent);              // 139
void RunManualSgDlg(CWnd* parent);               // 141
// From the procedure interpreter: sets the "Information" flag/text (0x45fc3c / 0x45fc28) first.
void RunManualSgDlg(CWnd* parent, bool ireMode, const std::string& ireText);
void RunUmtInitDlg(CWnd* parent);                // 111
void RunDownloadTimingDlg(CWnd* parent);         // 144

// The modeless DCnv point dialog (153) owned by CStepDlg (+0x128).
// new + Create(0x99, parent); a grid click sends WM_USER+0x64 to notifyTarget (the CStepDlg, 0x4604f4).
// nullptr when no model is loaded.
CDcnvPointDlg* CreateDcnvPointDlg(CWnd* parent, CWnd* notifyTarget);
void DestroyDcnvPointDlg(CDcnvPointDlg* dlg);              // DestroyWindow + delete
// JOB_DCNV_COND (ExecStep 0x43324b): ShowWindow(SW_SHOW), grid size / save register globals, DrawGrid.
void DcnvShowGrid(CDcnvPointDlg* dlg, int cols, int rows, int saveReg);
void DcnvMarkPoint(CDcnvPointDlg* dlg, int col, int row);  // 0x40aa6e
// What CStepDlg::OnGotoStep reads after WM_USER+0x64 (globals 0x4604f0, 0x4604e8, 0x4604ec).
void DcnvClickResult(int& row, int& colsMinus1, int& col);

// ---- dlgdata (DataDlgs.cpp) ----
void RunAboutDlg(CWnd* parent);                  // 100
void RunConfigDlg(CWnd* parent);                 // 131
void RunSaveDataDlg(CWnd* parent);               // 136
void RunLoadDataDlg(CWnd* parent);               // 137
void RunExpertDlg(CWnd* parent);                 // 143
void RunModelSelDlg(CWnd* parent);               // 130 (CMainFrame::OnModelSel 0x41cec8, View F2)
void RunFailureDlg(CWnd* parent);                // 132 (menu 0x41d26a, CStepDlg)
void RunMaintenanceDlg(CWnd* parent);            // 134
void RunMpuDlg(CWnd* parent);                    // 138
void RunViewerDlg(CWnd* parent);                 // 140
