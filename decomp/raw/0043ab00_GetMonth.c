// GetMonth @ 0043ab00  block .text  size 27

/* NAMES.md: CTime::GetMonth  [sure] */

int __fastcall CTime::GetMonth(CTime *param_1)

{
  tm *ptVar1;
  
  ptVar1 = CTime::GetLocalTm(param_1,(tm *)0x0);
  return *(int *)(ptVar1 + 0x10) + 1;
}

