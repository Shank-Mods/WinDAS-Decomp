// GetGridLineWidth @ 00429f91  block .text  size 41

/* NAMES.md: CMSFlexGrid::GetGridLineWidth  [likely] */

undefined4 __fastcall CMSFlexGrid::GetGridLineWidth(CWnd *param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  CWnd::InvokeHelper(param_1,(long)param_1,0x59,2,(void *)0x2,(uchar *)local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

