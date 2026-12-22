// GetColAlignment @ 00429a0d  block .text  size 50

/* NAMES.md: CMSFlexGrid::GetColAlignment  [likely] */

undefined4 __fastcall CMSFlexGrid::GetColAlignment(long param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  CWnd::InvokeHelper((CWnd *)local_8,param_1,0x38,2,(void *)0x2,(uchar *)local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

