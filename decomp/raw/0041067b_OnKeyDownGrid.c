// OnKeyDownGrid @ 0041067b  block .text  size 411

/* NAMES.md: CExpertDlg::OnKeyDownGrid  [sure] */

void __thiscall CExpertDlg::OnKeyDownGrid(CExpertDlg *this,short *param_1)

{
  bool bVar1;
  CString *pCVar2;
  undefined4 uVar3;
  CString local_20 [4];
  CString local_1c [4];
  short local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b077;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  DAT_0045f938 = CMSFlexGrid::GetCol((CWnd *)(this + 0x2e0));
  DAT_0045f934 = CMSFlexGrid::GetRow((CWnd *)(this + 0x2e0));
  if ((DAT_0045f938 < 4) || (5 < DAT_0045f938)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    if ((DAT_0045f934 < 1) || (g_nUserModes + 1 < DAT_0045f934)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      CString::CString(local_14);
      local_8 = 0;
      DAT_0045f93c = *param_1;
      pCVar2 = CMSFlexGrid::GetText((CMSFlexGrid *)(this + 0x2e0),local_1c);
      local_8._0_1_ = 1;
      CString::operator=(local_14,pCVar2);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_1c);
      uVar3 = CString::GetLength((int *)local_14);
      local_18 = (short)uVar3;
      if (DAT_0045f93c == 8) {
        if (local_18 < 2) {
          CString::operator=(local_14,&DAT_0045fbb0);
        }
        pCVar2 = (CString *)CString::Left(local_14,(int)local_20);
        local_8._0_1_ = 2;
        CString::operator=(local_14,pCVar2);
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_20);
      }
      FUN_00404940((undefined4 *)local_14);
      CMSFlexGrid::SetText((CWnd *)(this + 0x2e0));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
  }
  ExceptionList = local_10;
  return;
}

