// OnWrite @ 0040fcbc  block .text  size 255

/* NAMES.md: CExpertDlg::OnWrite  [sure] */

void __fastcall CExpertDlg::OnWrite(int param_1)

{
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044afcd;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459bf8,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    for (local_18 = 0; local_18 < 5; local_18 = local_18 + 1) {
      CEcsMonitor::WriteReg
                (g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_18 * 2),
                 *(int *)(&g_presetValues + DAT_0045fb98 * 4 + local_18 * 0x78),1);
    }
    if (g_ecsType == 2) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1a),0,1);
    }
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

