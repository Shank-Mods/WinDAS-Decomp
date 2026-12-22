// Create @ 0040ad20  block .text  size 56

/* NAMES.md: CMSFlexGrid::Create  [sure] */

void __thiscall
CMSFlexGrid::Create(CMSFlexGrid *this,undefined4 param_1,char *param_2,ulong param_3,
                   tagRECT *param_4,CWnd *param_5,uint param_6)

{
  _GUID *p_Var1;
  CFile *pCVar2;
  int iVar3;
  ushort *puVar4;
  
  puVar4 = (ushort *)0x0;
  iVar3 = 0;
  pCVar2 = (CFile *)0x0;
  p_Var1 = (_GUID *)GetClsid();
  CWnd::CreateControl((CWnd *)this,p_Var1,param_2,param_3,param_4,param_5,param_6,pCVar2,iVar3,
                      puVar4);
  return;
}

