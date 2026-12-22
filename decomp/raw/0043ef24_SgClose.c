// SgClose @ 0043ef24  block .text  size 104

/* NAMES.md: CSgCtrl::SgClose  [likely] */

undefined4 __fastcall CSgCtrl::SgClose(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = g_sgType + -4;
  switch(iVar1) {
  case 0:
  case 1:
    g_vtgCard = VTG_CloseCard(g_vtgCard);
    break;
  case 2:
  case 3:
    port_close(iVar1,param_1);
    Sleep(1000);
    break;
  case 6:
    port_close(iVar1,param_1);
    Sleep(1000);
  }
  return 1;
}

