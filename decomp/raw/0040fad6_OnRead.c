// OnRead @ 0040fad6  block .text  size 486

/* NAMES.md: CExpertDlg::OnRead  [sure] */

void CExpertDlg::OnRead(void)

{
  int iVar1;
  int extraout_var;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044afba;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459bc8,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    iVar1 = extraout_var;
    for (local_18 = 0; local_18 < 5; local_18 = local_18 + 1) {
      CEcsMonitor::ReadReg
                (g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_18 * 2),
                 (uint *)(&g_presetValues + DAT_0045fb98 * 4 + local_18 * 0x78),1);
      CMSFlexGrid::SetCol((CWnd *)(iVar1 + 0x2e0));
      CString::Format(*(CString **)(&g_presetValues + DAT_0045fb98 * 4 + local_18 * 0x78),
                      (char *)local_14);
      if (local_18 == 0) {
        if (*(int *)(&g_presetValues + DAT_0045fb98 * 4) == 0) {
          CString::operator=(local_14,&DAT_00459bdc);
        }
        if (*(int *)(&g_presetValues + DAT_0045fb98 * 4) == 2) {
          CString::operator=(local_14,&DAT_00459be0);
        }
        if (*(int *)(&g_presetValues + DAT_0045fb98 * 4) == 3) {
          CString::operator=(local_14,&DAT_00459be8);
        }
      }
      if ((local_18 == 1) || (local_18 == 2)) {
        if (*(int *)(&g_presetValues + DAT_0045fb98 * 4 + local_18 * 0x78) == 0) {
          CString::operator=(local_14,&DAT_00459bf0);
        }
        else {
          CString::operator=(local_14,&DAT_00459bf4);
        }
      }
      iVar1 = FUN_00404940((undefined4 *)local_14);
      CMSFlexGrid::SetText((CWnd *)(iVar1 + 0x2e0));
    }
    CMSFlexGrid::SetCol((CWnd *)(iVar1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(iVar1 + 0x2e0));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

