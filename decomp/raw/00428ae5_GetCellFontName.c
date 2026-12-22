// GetCellFontName @ 00428ae5  block .text  size 127

/* NAMES.md: CMSFlexGrid::GetCellFontName  [likely] */

CString * __thiscall CMSFlexGrid::GetCellFontName(CMSFlexGrid *this,CString *param_1)

{
  CString local_14 [4];
  void *local_10;
  
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  CWnd::InvokeHelper((CWnd *)this,(long)this,0x4d,2,(void *)0x8,(uchar *)local_14);
  local_10 = (void *)0x428b3d;
  CString::CString(param_1,local_14);
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

