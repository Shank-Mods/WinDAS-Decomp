// GetTextArray @ 00429958  block .text  size 135

/* NAMES.md: CMSFlexGrid::GetTextArray  [likely] */

CString * __thiscall CMSFlexGrid::GetTextArray(CMSFlexGrid *this,CString *param_1)

{
  CString local_14 [4];
  void *local_10;
  
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  CWnd::InvokeHelper((CWnd *)local_14,(long)this,0x37,2,(void *)0x8,(uchar *)local_14);
  local_10 = (void *)0x4299b7;
  CString::CString(param_1,local_14);
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

