// GetItalic @ 0041919b  block .text  size 32

/* NAMES.md: COleFont::GetItalic  [sure] */

undefined4 __fastcall COleFont::GetItalic(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,4,0xb,&local_8);
  return local_8;
}

