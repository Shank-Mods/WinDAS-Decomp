// GetSize @ 00419109  block .text  size 48

/* NAMES.md: COleFont::GetSize  [sure] */

undefined4 * __thiscall COleFont::GetSize(COleFont *this,undefined4 *param_1)

{
  undefined4 local_c;
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty((COleDispatchDriver *)this,2,6,&local_c);
  *param_1 = local_c;
  param_1[1] = local_8;
  return param_1;
}

