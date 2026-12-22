// GetAllowUserResizing @ 0042960c  block .text  size 40

/* NAMES.md: CMSFlexGrid::GetAllowUserResizing  [likely] */

undefined4 __fastcall CMSFlexGrid::GetAllowUserResizing(CWnd *param_1)

{
  undefined4 local_8;
  
  CWnd::InvokeHelper(param_1,(long)param_1,0x34,2,(void *)0x3,(uchar *)&local_8);
  return local_8;
}

