// GetHPal @ 0042a700  block .text  size 32

/* NAMES.md: CPicture::GetHPal  [sure] */

undefined4 __fastcall CPicture::GetHPal(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,2,3,&local_8);
  return local_8;
}

