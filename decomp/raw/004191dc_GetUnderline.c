// GetUnderline @ 004191dc  block .text  size 32

/* NAMES.md: COleFont::GetUnderline  [sure] */

undefined4 __fastcall COleFont::GetUnderline(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,5,0xb,&local_8);
  return local_8;
}

