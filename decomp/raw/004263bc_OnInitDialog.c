// OnInitDialog @ 004263bc  block .text  size 302

/* NAMES.md: CMpuDlg::OnInitDialog  [sure] */

undefined4 __fastcall CMpuDlg::OnInitDialog(CDialog *param_1)

{
  int iVar1;
  CString *this;
  CString local_1c [4];
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cce6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  g_downloadListShown = 0;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  MonitorEnterService();
  if (g_bEcsLinkFailed == 0) {
    CProgressCtrl::SetRange((CProgressCtrl *)(param_1 + 0xe0),0,100);
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
    CString::CString(local_1c);
    local_8._0_1_ = 1;
    DAT_00460558 = CStdData::GetBlockCount(g_pStd);
    g_groupCount = CEcsBus::GetGroupCount(g_pEcs);
    CListBox::ResetContent((int)(param_1 + 0x120));
    CString::Format(this,(char *)local_1c);
    iVar1 = FUN_00404940((undefined4 *)local_1c);
    CListBox::InsertString((CListBox *)(iVar1 + 0x120),0xffffffff,iVar1);
    local_8 = (uint)local_8._1_3_ << 8;
    CString::~CString(local_1c);
  }
  else {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return 1;
}

