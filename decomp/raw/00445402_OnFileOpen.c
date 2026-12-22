// OnFileOpen @ 00445402  block .text  size 412

/* NAMES.md: CWINDASDoc::OnFileOpen  [sure] */

void __fastcall CWINDASDoc::OnFileOpen(CDocument *param_1)

{
  int iVar1;
  CString *pCVar2;
  CString aCStack_23a [26];
  CString local_220 [4];
  CString local_21c [4];
  CString local_218 [4];
  CString local_214 [4];
  CString local_210 [4];
  CFileDialog local_20c [508];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e3d9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_214);
  local_8 = 0;
  CString::CString(local_210);
  local_8._0_1_ = 1;
  CString::CString(local_218);
  local_8._0_1_ = 2;
  CFileDialog::CFileDialog
            (local_20c,1,s___mdl_0045f694,(char *)0x0,6,s_Model_FILE___mdl____mdl_ALL_FILE_0045f66c,
             (CWnd *)0x0);
  local_8._0_1_ = 3;
  iVar1 = CFileDialog::DoModal(local_20c);
  if (iVar1 == 1) {
    pCVar2 = (CString *)CFileDialog::GetFileTitle(local_20c);
    local_8._0_1_ = 4;
    CString::operator=(local_218,pCVar2);
    local_8._0_1_ = 3;
    CString::~CString(local_21c);
    pCVar2 = (CString *)operator+(local_220,(char *)local_218);
    local_8._0_1_ = 5;
    CString::operator=((CString *)(param_1 + 0x68),pCVar2);
    local_8._0_1_ = 3;
    CString::~CString(local_220);
    pCVar2 = (CString *)(param_1 + 0x68);
    CString::CString(aCStack_23a + -0xe,pCVar2);
    LoadModel(param_1,SUB41(pCVar2,0));
  }
  local_8._0_1_ = 2;
  CFileDialog::~CFileDialog(local_20c);
  local_8._0_1_ = 1;
  CString::~CString(local_218);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_210);
  local_8 = 0xffffffff;
  CString::~CString(local_214);
  ExceptionList = local_10;
  return;
}

