// ReadAllLines @ 0042179f  block .text  size 460

/* NAMES.md: CMsgFile::ReadAllLines  [guess] */

void CMsgFile::ReadAllLines(CString *param_1)

{
  CString *pCVar1;
  char *pcVar2;
  int iVar3;
  undefined1 auStack_16e [38];
  CString local_148 [4];
  CString local_144 [8];
  CStdioFile local_13c [20];
  AFX_EXCEPTION_LINK local_128 [8];
  CString local_120 [4];
  undefined4 local_11c;
  CHAR local_118 [256];
  short local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c82c;
  pvStack_10 = ExceptionList;
  local_14 = auStack_16e + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_120);
  local_8 = 0;
  local_11c = 0xfe;
  GetCurrentDirectoryA(0xfe,local_118);
  CString::operator=(local_120,local_118);
  pCVar1 = (CString *)operator+(local_144,(char *)local_120);
  local_8._0_1_ = 1;
  CString::operator=(local_120,pCVar1);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_144);
  pCVar1 = (CString *)operator+(local_148,(char *)local_120);
  local_8._0_1_ = 2;
  CString::operator=(local_120,pCVar1);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_148);
  local_18 = 0;
  AFX_EXCEPTION_LINK::AFX_EXCEPTION_LINK(local_128);
  local_8._1_3_ = (uint3)((uint)local_8 >> 8);
  local_8._0_1_ = 4;
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_120);
  CStdioFile::CStdioFile(local_13c,pcVar2,0);
  local_8._0_1_ = 5;
  while( true ) {
    iVar3 = CStdioFile::ReadString(local_13c,param_1);
    if (iVar3 == 0) break;
    param_1 = param_1 + 4;
    local_18 = local_18 + 1;
  }
  local_8._0_1_ = 4;
  CStdioFile::~CStdioFile(local_13c);
  local_8 = (uint)local_8._1_3_ << 8;
  AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK();
  local_8 = 0xffffffff;
  CString::~CString(local_120);
  FUN_004219bc();
  return;
}

