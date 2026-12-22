// GetYear @ 0043aae0  block .text  size 29

/* NAMES.md: CTime::GetYear  [sure] */

int __fastcall CTime::GetYear(CTime *param_1)

{
  tm *ptVar1;
  
  ptVar1 = CTime::GetLocalTm(param_1,(tm *)0x0);
  return *(int *)(ptVar1 + 0x14) + 0x76c;
}

