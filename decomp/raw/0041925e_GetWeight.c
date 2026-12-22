// GetWeight @ 0041925e  block .text  size 33

/* NAMES.md: COleFont::GetWeight  [sure] */

undefined4 __fastcall COleFont::GetWeight(COleDispatchDriver *param_1)

{
  undefined2 extraout_var;
  undefined2 local_8 [2];
  
  COleDispatchDriver::GetProperty(param_1,7,2,local_8);
  return CONCAT22(extraout_var,local_8[0]);
}

