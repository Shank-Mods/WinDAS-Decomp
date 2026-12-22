// GetText @ 004286d4  block .text  size 127

/* NAMES.md: CMSFlexGrid::GetText  [sure] */

CString * __thiscall CMSFlexGrid::GetText(CMSFlexGrid *this,CString *param_1)

{
  CString local_14 [4];
  void *local_10;
  
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  CWnd::InvokeHelper((CWnd *)this,(long)this,0,2,(void *)0x8,(uchar *)local_14);
  local_10 = (void *)0x42872c;
  CString::CString(param_1,local_14);
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

