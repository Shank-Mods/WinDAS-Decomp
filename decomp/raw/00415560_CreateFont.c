// CreateFont @ 00415560  block .text  size 130

/* NAMES.md: CFont::CreateFont  [sure] */

void __thiscall
CFont::CreateFont(CFont *this,int param_1,int param_2,int param_3,int param_4,int param_5,
                 uint param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,
                 uint param_12,uint param_13,LPCSTR param_14)

{
  HFONT pHVar1;
  
  pHVar1 = CreateFontA(param_1,param_2,param_3,param_4,param_5,param_6 & 0xff,param_7 & 0xff,
                       param_8 & 0xff,param_9 & 0xff,param_10 & 0xff,param_11 & 0xff,param_12 & 0xff
                       ,param_13 & 0xff,param_14);
  CGdiObject::Attach((CGdiObject *)this,pHVar1);
  return;
}

