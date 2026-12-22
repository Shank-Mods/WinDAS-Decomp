// GetWidth @ 0042a762  block .text  size 32

/* NAMES.md: CPicture::GetWidth  [sure] */

undefined4 __fastcall CPicture::GetWidth(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,4,3,&local_8);
  return local_8;
}

