// GetCharset @ 004192a1  block .text  size 33

/* NAMES.md: COleFont::GetCharset  [sure] */

undefined4 __fastcall COleFont::GetCharset(COleDispatchDriver *param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  COleDispatchDriver::GetProperty(param_1,8,2,local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

