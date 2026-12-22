// LoadModel @ 0044559e  block .text  size 1364

/* NAMES.md: CWINDASDoc::LoadModel  [sure] */

void __thiscall CWINDASDoc::LoadModel(CDocument *param_1,CString param_2)

{
  int iVar1;
  CString *pCVar2;
  CDocument *pCVar3;
  CString CVar4;
  CString aCStackY_328 [128];
  CString aCStack_28a [62];
  CString local_24c [4];
  undefined1 *local_248;
  CString local_244 [4];
  undefined1 *local_240;
  CString local_23c [4];
  undefined1 *local_238;
  char *local_234;
  CString local_230 [4];
  CString local_22c [4];
  short local_228;
  char *local_224;
  CHAR local_220 [256];
  int local_120;
  CString local_11c [4];
  char local_118 [256];
  char *local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044e43d;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::CString(local_11c);
  local_8._0_1_ = 1;
  CString::CString(local_230);
  local_8._0_1_ = 2;
  CString::CString(local_14);
  local_8._0_1_ = 3;
  CString::CString(local_22c);
  local_8._0_1_ = 4;
  GetModuleFileNameA((HMODULE)0x0,local_220,0xff);
  local_224 = strrchr(local_220,0x5c);
  local_228 = (short)local_224 - (short)local_220;
  strncpy(local_118,local_220,(int)local_228);
  local_118[local_228] = '\0';
  strcat(local_118,s__data__0045f6a4);
  CString::operator=(local_230,local_118);
  local_238 = aCStack_28a + -6;
  pCVar2 = &param_2;
  operator+(aCStack_28a + -6,local_230);
  iVar1 = CMdlData::Load(*(CMdlData **)(param_1 + 0x58),pCVar2);
  if (iVar1 == 0) {
    AfxMessageBox(s_No_mdl_Files_0045f6ac,0,0);
    CString::operator=((CString *)(param_1 + 0x68),&DAT_004607ac);
    CString::operator=((CString *)(param_1 + 0x6c),&DAT_004607b0);
    local_8._0_1_ = 3;
    CString::~CString(local_22c);
    local_8._0_1_ = 2;
    CString::~CString(local_14);
    local_8._0_1_ = 1;
    CString::~CString(local_230);
    local_8 = (uint)local_8._1_3_ << 8;
    CString::~CString(local_11c);
    local_8 = 0xffffffff;
    CString::~CString(&param_2);
  }
  else {
    local_18 = (char *)CMdlData::GetData(*(int *)(param_1 + 0x58));
    pCVar2 = (CString *)CString::CString(local_23c,local_18);
    local_8._0_1_ = 5;
    CString::operator=((CString *)(param_1 + 0x6c),pCVar2);
    local_8._0_1_ = 4;
    CString::~CString(local_23c);
    pCVar3 = param_1 + 0x6c;
    local_240 = aCStack_28a + -10;
    operator+(aCStack_28a + -10,local_230);
    iVar1 = CChsData::Load(*(CChsData **)(param_1 + 0x5c),pCVar3);
    if (iVar1 == 0) {
      AfxMessageBox(s_No_chs_Files_0045f6bc,0,0);
      CString::operator=((CString *)(param_1 + 0x6c),&DAT_004607b4);
      local_8._0_1_ = 3;
      CString::~CString(local_22c);
      local_8._0_1_ = 2;
      CString::~CString(local_14);
      local_8._0_1_ = 1;
      CString::~CString(local_230);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_11c);
      local_8 = 0xffffffff;
      CString::~CString(&param_2);
    }
    else {
      local_234 = (char *)CChsData::GetData(*(int *)(param_1 + 0x5c));
      pCVar2 = (CString *)CString::CString(local_244,local_234);
      local_8._0_1_ = 6;
      CString::operator=((CString *)(param_1 + 0x74),pCVar2);
      local_8._0_1_ = 4;
      CString::~CString(local_244);
      CVar4 = (CString)((char)param_1 + 't');
      local_248 = aCStack_28a + -0xe;
      operator+(aCStack_28a + -0xe,local_230);
      iVar1 = CStdData::Load(*(void **)(param_1 + 0x60),CVar4);
      if (iVar1 == 0) {
        AfxMessageBox(s_No_std_Files_0045f6cc,0,0);
        CString::operator=((CString *)(param_1 + 0x74),&DAT_004607b8);
        local_8._0_1_ = 3;
        CString::~CString(local_22c);
        local_8._0_1_ = 2;
        CString::~CString(local_14);
        local_8._0_1_ = 1;
        CString::~CString(local_230);
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_11c);
        local_8 = 0xffffffff;
        CString::~CString(&param_2);
      }
      else {
        local_120 = CStdData::GetData(*(int *)(param_1 + 0x60));
        pCVar2 = (CString *)CString::CString(local_24c,(char *)(local_120 + 0x3fec));
        local_8._0_1_ = 7;
        CString::operator=((CString *)(param_1 + 0x70),pCVar2);
        local_8._0_1_ = 4;
        CString::~CString(local_24c);
        CVar4 = (CString)((char)param_1 + 'p');
        operator+(aCStackY_328 + 0x8c,local_230);
        iVar1 = CEcsBus::LoadFile(*(void **)(param_1 + 0x54),CVar4);
        if (iVar1 == 0) {
          AfxMessageBox(s_No_bus_Files_0045f6dc,0,0);
          CString::operator=((CString *)(param_1 + 0x70),&DAT_004607bc);
          local_8._0_1_ = 3;
          CString::~CString(local_22c);
          local_8._0_1_ = 2;
          CString::~CString(local_14);
          local_8._0_1_ = 1;
          CString::~CString(local_230);
          local_8 = (uint)local_8._1_3_ << 8;
          CString::~CString(local_11c);
          local_8 = 0xffffffff;
          CString::~CString(&param_2);
        }
        else {
          CDocument::UpdateAllViews(param_1,(CView *)0x0,0,(CObject *)0x0);
          local_8._0_1_ = 3;
          CString::~CString(local_22c);
          local_8._0_1_ = 2;
          CString::~CString(local_14);
          local_8._0_1_ = 1;
          CString::~CString(local_230);
          local_8 = (uint)local_8._1_3_ << 8;
          CString::~CString(local_11c);
          local_8 = 0xffffffff;
          CString::~CString(&param_2);
        }
      }
    }
  }
  ExceptionList = local_10;
  return;
}

