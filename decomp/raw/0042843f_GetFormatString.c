// GetFormatString @ 0042843f  block .text  size 127

/* NAMES.md: CMSFlexGrid::GetFormatString  [likely] */

CString * __thiscall CMSFlexGrid::GetFormatString(CMSFlexGrid *this,CString *param_1)

{
  CString local_14 [4];
  void *local_10;
  
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  CWnd::InvokeHelper((CWnd *)this,(long)this,2,2,(void *)0x8,(uchar *)local_14);
  local_10 = (void *)0x428497;
  CString::CString(param_1,local_14);
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

