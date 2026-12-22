// GetHWnd @ 004296b6  block .text  size 43

/* NAMES.md: CMSFlexGrid::GetHWnd  [likely] */

undefined4 __fastcall CMSFlexGrid::GetHWnd(CWnd *param_1)

{
  undefined4 local_8;
  
  CWnd::InvokeHelper(param_1,(long)param_1,0xfdfd,2,(void *)0x3,(uchar *)&local_8);
  return local_8;
}

