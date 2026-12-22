// GetStrikethrough @ 0041921d  block .text  size 32

/* NAMES.md: COleFont::GetStrikethrough  [sure] */

undefined4 __fastcall COleFont::GetStrikethrough(COleDispatchDriver *param_1)

{
  undefined4 local_8;
  
  COleDispatchDriver::GetProperty(param_1,6,0xb,&local_8);
  return local_8;
}

