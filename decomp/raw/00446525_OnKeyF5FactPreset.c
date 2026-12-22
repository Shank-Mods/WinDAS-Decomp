// OnKeyF5FactPreset @ 00446525  block .text  size 104

/* NAMES.md: CWINDASView::OnKeyF5FactPreset  [sure] */

void __fastcall CWINDASView::OnKeyF5FactPreset(CWnd *param_1)

{
  CFactPresetDlg local_c74 [3172];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e57c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFactPresetDlg::CFactPresetDlg(local_c74,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_c74);
  local_8 = 0xffffffff;
  CFactPresetDlg::~CFactPresetDlg((CDialog *)local_c74);
  ExceptionList = local_10;
  return;
}

