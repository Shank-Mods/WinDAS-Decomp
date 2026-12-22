// OnKeyPressGrid @ 00410816  block .text  size 469

/* NAMES.md: CExpertDlg::OnKeyPressGrid  [sure] */

void __thiscall CExpertDlg::OnKeyPressGrid(CExpertDlg *this,short *param_1)

{
  bool bVar1;
  CString *pCVar2;
  char *_Str;
  int iVar3;
  CString local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b093;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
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
      pCVar2 = CMSFlexGrid::GetText((CMSFlexGrid *)(this + 0x2e0),local_18);
      local_8._0_1_ = 1;
      CString::operator=(local_14,pCVar2);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_18);
      DAT_0045f93c = *param_1;
      if ((0x2f < DAT_0045f93c) && (DAT_0045f93c < 0x61)) {
        CString::operator+=(local_14,(char)DAT_0045f93c);
        FUN_00404940((undefined4 *)local_14);
        CMSFlexGrid::SetText((CWnd *)(this + 0x2e0));
      }
      _Str = (char *)FUN_00404940((undefined4 *)local_14);
      iVar3 = atoi(_Str);
      *(int *)(&DAT_0045f93c + (DAT_0045f938 + -1) * 0x3c + DAT_0045f934 * 2) = iVar3;
      CMSFlexGrid::SetCol((CWnd *)(this + 0x2e0));
      CMSFlexGrid::SetText((CWnd *)(this + 0x2e0));
      CMSFlexGrid::SetCol((CWnd *)(this + 0x2e0));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else {
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
  }
  else {
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

