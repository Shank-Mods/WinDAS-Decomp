// ReadReg @ 0040b8d0  block .text  size 435

/* NAMES.md: CEcsMonitor::ReadReg  [likely] */

int __thiscall CEcsMonitor::ReadReg(CEcsMonitor *this,uint param_1,uint *param_2,uint param_3)

{
  undefined4 *puVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined4 local_b0 [8];
  undefined4 local_90 [9];
  int local_6c;
  int local_68;
  undefined4 local_64 [6];
  char local_4b;
  int local_40;
  int local_3c;
  short local_38;
  CString local_34 [4];
  undefined4 local_30 [5];
  char local_1b;
  char local_1a;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044acd9;
  local_10 = ExceptionList;
  local_6c = (int)(param_1 & 0xff00) >> 8;
  ExceptionList = &local_10;
  local_68 = CEcsBus::GetBlockStart((CEcsBus *)this,local_6c);
  local_68 = local_68 + (param_1 & 0xff);
  puVar1 = CEcsBus::GetReg((CEcsBus *)this,local_90,local_68);
  puVar4 = local_64;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar4 = puVar4 + 1;
  }
  if (local_4b == '\0') {
    *param_2 = 0;
    iVar3 = 1;
  }
  else {
    puVar1 = CEcsBus::GetGroup((CEcsBus *)this,local_b0,(int)local_4b);
    puVar4 = local_30;
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = *puVar1;
      puVar1 = puVar1 + 1;
      puVar4 = puVar4 + 1;
    }
    if (local_1b == '\x06') {
      CSerialPort::Configure((CSerialPort *)this,0x2580,'\b','\0','\0',20000);
    }
    local_3c = 0;
    while ((local_3c < 2 &&
           (local_40 = CEcsBus::ReadRegRaw((CEcsBus *)this,local_68,(int)local_1a,param_2,param_3),
           local_40 != 1))) {
      local_3c = local_3c + 1;
    }
    CString::CString(local_34);
    local_8 = 0;
    if ((local_40 != 1) && (g_ecsType == 2)) {
      local_38 = (short)local_40 + -0x1000;
      CString::Format((CString *)(int)local_38,(char *)local_34);
      uVar6 = 0;
      uVar5 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_34);
      AfxMessageBox(pcVar2,uVar5,uVar6);
    }
    CSerialPort::Configure((CSerialPort *)this,0x2580,'\b','\0','\0',3000);
    iVar3 = local_40;
    local_8 = 0xffffffff;
    CString::~CString(local_34);
  }
  ExceptionList = local_10;
  return iVar3;
}

