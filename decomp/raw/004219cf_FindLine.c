// FindLine @ 004219cf  block .text  size 720

/* NAMES.md: CMsgFile::FindLine  [guess] */

void CMsgFile::FindLine(undefined4 param_1,char *param_2)

{
  CString *pCVar1;
  char *pcVar2;
  int iVar3;
  undefined1 auStack_29a [66];
  CString local_258 [4];
  CString local_254 [8];
  CStdioFile local_24c [20];
  AFX_EXCEPTION_LINK local_238 [8];
  CString local_230 [4];
  char local_22c [256];
  char local_12c [4];
  undefined4 local_128;
  short local_124;
  short local_120;
  CHAR local_11c [256];
  short local_1c;
  CString local_18 [4];
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c893;
  pvStack_10 = ExceptionList;
  local_14 = auStack_29a + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_230);
  local_8 = 0;
  CString::CString(local_18);
  local_8._0_1_ = 1;
  local_128 = 0xfe;
  GetCurrentDirectoryA(0xfe,local_11c);
  CString::operator=(local_230,local_11c);
  pCVar1 = (CString *)operator+(local_254,(char *)local_230);
  local_8._0_1_ = 2;
  CString::operator=(local_230,pCVar1);
  local_8._0_1_ = 1;
  CString::~CString(local_254);
  pCVar1 = (CString *)operator+(local_258,local_230);
  local_8._0_1_ = 3;
  CString::operator=(local_230,pCVar1);
  local_8._0_1_ = 1;
  CString::~CString(local_258);
  local_1c = 0;
  AFX_EXCEPTION_LINK::AFX_EXCEPTION_LINK(local_238);
  local_8._0_1_ = 5;
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_230);
  CStdioFile::CStdioFile(local_24c,pcVar2,0);
  local_8._0_1_ = 6;
  do {
    do {
      iVar3 = CStdioFile::ReadString(local_24c,local_230);
      if (iVar3 == 0) {
        local_8._0_1_ = 5;
        CStdioFile::~CStdioFile(local_24c);
        local_8._0_1_ = 1;
        AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK();
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_18);
        local_8 = 0xffffffff;
        CString::~CString(local_230);
        FUN_00421d95();
        return;
      }
      local_124 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_230);
      strcpy(local_22c,pcVar2);
    } while (local_22c[0] != '$');
    for (local_120 = 1; local_120 < 10; local_120 = local_120 + 1) {
      if (local_22c[local_120] == ':') {
        local_12c[local_124] = '\0';
        local_1c = local_1c + 1;
        strcpy(param_2,local_12c);
        param_2 = param_2 + 4;
        break;
      }
      local_12c[local_124] = local_22c[local_120];
      local_124 = local_124 + 1;
    }
  } while( true );
}

