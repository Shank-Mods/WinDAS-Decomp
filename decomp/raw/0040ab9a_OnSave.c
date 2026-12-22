// OnSave @ 0040ab9a  block .text  size 182

/* NAMES.md: CDcnvPointDlg::OnSave  [likely] */

void CDcnvPointDlg::OnSave(void)

{
  char *pcVar1;
  CString *this;
  uint uVar2;
  uint uVar3;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044abcc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (g_bDebug != 0) {
    CEcsBus::GetRegName(g_pEcs,(int)DAT_0046050c);
    CString::Format(this,(char *)local_14);
    uVar3 = 0;
    uVar2 = 0;
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
    AfxMessageBox(pcVar1,uVar2,uVar3);
  }
  CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)DAT_0046050c,0,1);
  CWnd::ShowWindow((CWnd *)0xe4,0);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

