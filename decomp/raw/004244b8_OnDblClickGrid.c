// OnDblClickGrid @ 004244b8  block .text  size 340

/* NAMES.md: CModelSelDlg::OnDblClickGrid  [sure] */

void __fastcall CModelSelDlg::OnDblClickGrid(int param_1)

{
  short sVar1;
  int iVar2;
  CWinApp *this;
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044caf9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  iVar2 = CMSFlexGrid::GetRow((CWnd *)(param_1 + 0x120));
  iVar2 = iVar2 + -1;
  if (iVar2 < -1) {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_18);
  }
  else if (iVar2 < *(short *)(param_1 + 0x6a)) {
    sVar1 = *(short *)(*(int *)(param_1 + 0x60) + 0x2c + iVar2 * 0x80);
    EcsSetType((int)sVar1);
    this = (CWinApp *)AfxGetApp();
    CWinApp::WriteProfileInt(this,s_WINDAS_0045afa8,s_ECS_TYPE_0045af9c,(int)sVar1);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xa0),(char *)(g_modelDisplayTable + iVar2 * 0xaa));
    CString::operator=((CString *)&g_strModelName,(char *)(g_modelDisplayTable + iVar2 * 0xaa));
    CString::operator=((CString *)&g_strMdlFile,(char *)(g_modelDisplayTable + 0x1e + iVar2 * 0xaa))
    ;
    CString::operator+=((CString *)&g_strMdlFile,&DAT_0045afb0);
    SaveLastModelToRegistry();
    ReloadCurrentModel(SUB41(local_18,0));
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_18);
  }
  else {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_18);
  }
  ExceptionList = local_10;
  return;
}

