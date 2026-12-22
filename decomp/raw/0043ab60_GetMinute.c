// GetMinute @ 0043ab60  block .text  size 24

/* NAMES.md: CTime::GetMinute  [sure] */

undefined4 __fastcall CTime::GetMinute(CTime *param_1)

{
  tm *ptVar1;
  
  ptVar1 = CTime::GetLocalTm(param_1,(tm *)0x0);
  return *(undefined4 *)(ptVar1 + 4);
}

