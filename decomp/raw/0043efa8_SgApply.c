// SgApply @ 0043efa8  block .text  size 461

/* NAMES.md: CSgCtrl::SgApply  [likely] */

void CSgCtrl::SgApply(void)

{
  short sVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd99;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (g_sgType == 9) {
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else {
    iVar2 = SgCheckTimingLimits();
    if (iVar2 == 0) {
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else {
      switch(g_sgType) {
      case 0:
      case 1:
      case 2:
      case 3:
        AstroSg_SetTimingAndPattern(0x45e4f8);
        break;
      case 4:
      case 5:
        VtgSg_WriteTimingFile();
        iVar2 = VtgSg_SetPattern();
        if ((short)iVar2 == 1) {
          AfxMessageBox(s_VTG_File_is_nothing___0045e928,0,0);
        }
        break;
      case 6:
      case 7:
        iVar2 = QdSg_SetTimingAndPattern(g_sgTiming);
        sVar1 = (short)iVar2;
        if (sVar1 != 1) {
          if (sVar1 == 0x82b) {
            CString::Format((CString *)0x82b,(char *)local_14);
          }
          else {
            CString::Format((CString *)(int)sVar1,(char *)local_14);
          }
          uVar5 = 0;
          uVar4 = 0;
          pcVar3 = (char *)FUN_00404940((undefined4 *)local_14);
          AfxMessageBox(pcVar3,uVar4,uVar5);
        }
        break;
      case 8:
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return;
      case 10:
        iVar2 = QdSg_SetTimingAndPattern(g_sgTiming);
        if ((short)iVar2 != 1) {
          if ((short)iVar2 == 0x82b) {
            CString::Format((CString *)0x82b,(char *)local_14);
          }
          else {
            CString::Format(local_14,(char *)local_14);
          }
          uVar5 = 0;
          uVar4 = 0;
          pcVar3 = (char *)FUN_00404940((undefined4 *)local_14);
          AfxMessageBox(pcVar3,uVar4,uVar5);
        }
      }
      Sleep(500);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
  }
  ExceptionList = local_10;
  return;
}

