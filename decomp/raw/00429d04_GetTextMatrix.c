// GetTextMatrix @ 00429d04  block .text  size 139

/* NAMES.md: CMSFlexGrid::GetTextMatrix  [likely] */

CString * __thiscall CMSFlexGrid::GetTextMatrix(CMSFlexGrid *this,CString *param_1,CWnd *param_2)

{
  CString local_14 [4];
  void *local_10;
  
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  CWnd::InvokeHelper(param_2,(long)this,0x41,2,(void *)0x8,(uchar *)local_14);
  local_10 = (void *)0x429d67;
  CString::CString(param_1,local_14);
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

