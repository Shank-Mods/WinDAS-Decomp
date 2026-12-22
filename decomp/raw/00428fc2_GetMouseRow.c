// GetMouseRow @ 00428fc2  block .text  size 40

/* NAMES.md: CMSFlexGrid::GetMouseRow  [likely] */

undefined4 __fastcall CMSFlexGrid::GetMouseRow(CWnd *param_1)

{
  undefined4 local_8;
  
  CWnd::InvokeHelper(param_1,(long)param_1,0x1b,2,(void *)0x3,(uchar *)&local_8);
  return local_8;
}

