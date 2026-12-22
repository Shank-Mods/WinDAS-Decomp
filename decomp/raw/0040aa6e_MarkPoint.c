// MarkPoint @ 0040aa6e  block .text  size 300

/* NAMES.md: CDcnvPointDlg::MarkPoint  [likely] */

void __thiscall CDcnvPointDlg::MarkPoint(CDcnvPointDlg *this,short param_1,short param_2)

{
  CString *this_00;
  CString *this_01;
  CDcnvPointDlg *local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044abb9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString((CString *)&local_14);
  local_8 = 0;
  local_18 = this;
  if ((*(short *)(this + 0x168) != 0) && (*(short *)(this + 0x16a) != 0)) {
    CMSFlexGrid::SetCol((CWnd *)(this + 0x124));
    CMSFlexGrid::SetRow((CWnd *)(this + 0x124));
    CString::Format(this_00,(char *)&local_14);
    local_18 = (CDcnvPointDlg *)FUN_00404940(&local_14);
    CMSFlexGrid::SetText((CWnd *)(local_18 + 0x124));
  }
  *(short *)(local_18 + 0x168) = param_1;
  *(short *)(local_18 + 0x16a) = param_2;
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x124));
  CMSFlexGrid::SetRow((CWnd *)(param_2 + 0x124));
  CString::Format(this_01,(char *)&local_14);
  local_14 = 0x40ab6c;
  local_14 = FUN_00404940(&local_14);
  CMSFlexGrid::SetText((CWnd *)0x459a50);
  local_8 = 0xffffffff;
  local_14 = 0x40ab8a;
  CString::~CString((CString *)&local_14);
  ExceptionList = local_10;
  return;
}

