// GetCellPictureAlignment @ 004293ee  block .text  size 41

/* NAMES.md: CMSFlexGrid::GetCellPictureAlignment  [likely] */

undefined4 __fastcall CMSFlexGrid::GetCellPictureAlignment(CWnd *param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  CWnd::InvokeHelper(param_1,(long)param_1,0x2b,2,(void *)0x2,(uchar *)local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

