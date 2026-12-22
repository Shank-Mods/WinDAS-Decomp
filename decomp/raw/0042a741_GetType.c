// GetType @ 0042a741  block .text  size 33

/* NAMES.md: CPicture::GetType  [sure] */

undefined4 __fastcall CPicture::GetType(COleDispatchDriver *param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  COleDispatchDriver::GetProperty(param_1,3,2,local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

