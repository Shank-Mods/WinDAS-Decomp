// GetMessage @ 00421da8  block .text  size 1123

/* NAMES.md: CMsgFile::GetMessage  [likely] */

void CMsgFile::GetMessage(undefined4 param_1,short param_2,CString *param_3)

{
  CString *pCVar1;
  char *pcVar2;
  int iVar3;
  undefined1 auStack_3b6 [82];
  CString local_364 [4];
  CString local_360 [4];
  CString local_35c [4];
  CString local_358 [8];
  CStdioFile local_350 [20];
  AFX_EXCEPTION_LINK local_33c [8];
  short local_334;
  CString local_330 [4];
  char *local_32c;
  char local_328 [256];
  CHAR local_228 [256];
  char local_128 [4];
  short local_124 [2];
  short local_120;
  short local_11c;
  char local_118 [256];
  CString local_18 [4];
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c912;
  pvStack_10 = ExceptionList;
  local_14 = auStack_3b6 + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_330);
  local_8 = 0;
  CString::CString(local_18);
  local_8._0_1_ = 1;
  GetModuleFileNameA((HMODULE)0x0,local_228,0xff);
  local_32c = strrchr(local_228,0x5c);
  local_334 = (short)local_32c - (short)local_228;
  strncpy(local_118,local_228,(int)local_334);
  local_118[local_334] = '\0';
  CString::operator=(local_330,local_118);
  pCVar1 = (CString *)operator+(local_358,(char *)local_330);
  local_8._0_1_ = 2;
  CString::operator=(local_330,pCVar1);
  local_8._0_1_ = 1;
  CString::~CString(local_358);
  pCVar1 = (CString *)operator+(local_35c,local_330);
  local_8._0_1_ = 3;
  CString::operator=(local_330,pCVar1);
  local_8._0_1_ = 1;
  CString::~CString(local_35c);
  CString::Empty(param_3);
  AFX_EXCEPTION_LINK::AFX_EXCEPTION_LINK(local_33c);
  local_8._0_1_ = 5;
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_330);
  CStdioFile::CStdioFile(local_350,pcVar2,0);
  local_8._0_1_ = 6;
  do {
    do {
      iVar3 = CStdioFile::ReadString(local_350,local_330);
      if (iVar3 == 0) {
        local_8 = CONCAT31(local_8._1_3_,5);
        CStdioFile::~CStdioFile(local_350);
        FUN_004222c4();
        return;
      }
      local_120 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_330);
      strcpy(local_328,pcVar2);
    } while (local_328[0] != '$');
    for (local_11c = 1; local_11c < 10; local_11c = local_11c + 1) {
      if (local_328[local_11c] == ':') {
        local_128[local_120] = '\0';
        sscanf(local_128,&DAT_0045ad70,local_124);
        if (param_2 == local_124[0]) {
          pCVar1 = (CString *)operator+(local_360,param_3);
          local_8._0_1_ = 7;
          CString::operator=(param_3,pCVar1);
          local_8 = CONCAT31(local_8._1_3_,6);
          CString::~CString(local_360);
          while( true ) {
            iVar3 = CStdioFile::ReadString(local_350,local_330);
            if (iVar3 == 0) {
              local_8._0_1_ = 5;
              CStdioFile::~CStdioFile(local_350);
              local_8._0_1_ = 1;
              AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK();
              local_8 = (uint)local_8._1_3_ << 8;
              CString::~CString(local_18);
              local_8 = 0xffffffff;
              CString::~CString(local_330);
              ExceptionList = pvStack_10;
              return;
            }
            pcVar2 = (char *)FUN_00404940((undefined4 *)local_330);
            strcpy(local_328,pcVar2);
            if (local_328[0] == '$') break;
            pCVar1 = (CString *)operator+(local_364,param_3);
            local_8._0_1_ = 8;
            CString::operator=(param_3,pCVar1);
            local_8 = CONCAT31(local_8._1_3_,6);
            CString::~CString(local_364);
          }
          local_8._0_1_ = 5;
          CStdioFile::~CStdioFile(local_350);
          local_8._0_1_ = 1;
          AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK();
          local_8 = (uint)local_8._1_3_ << 8;
          CString::~CString(local_18);
          local_8 = 0xffffffff;
          CString::~CString(local_330);
          ExceptionList = pvStack_10;
          return;
        }
        break;
      }
      local_128[local_120] = local_328[local_11c];
      local_120 = local_120 + 1;
    }
  } while( true );
}

