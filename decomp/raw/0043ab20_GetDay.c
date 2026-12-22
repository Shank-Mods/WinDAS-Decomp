// GetDay @ 0043ab20  block .text  size 24

/* NAMES.md: CTime::GetDay  [sure] */

undefined4 __fastcall CTime::GetDay(CTime *param_1)

{
  tm *ptVar1;
  
  ptVar1 = CTime::GetLocalTm(param_1,(tm *)0x0);
  return *(undefined4 *)(ptVar1 + 0xc);
}

