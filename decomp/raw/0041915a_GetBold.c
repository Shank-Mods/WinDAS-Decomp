// GetBold @ 0041915a  block .text  size 32

/* NAMES.md: COleFont::GetBold  [sure] */

undefined4 __fastcall COleFont::GetBold(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,3,0xb,&local_8);
  return local_8;
}

