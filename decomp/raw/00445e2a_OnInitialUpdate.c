// OnInitialUpdate @ 00445e2a  block .text  size 727

/* NAMES.md: CWINDASView::OnInitialUpdate  [likely] */

void __fastcall CWINDASView::OnInitialUpdate(CFormView *param_1)

{
  short sVar1;
  short sVar2;
  short extraout_AX;
  CFrameWnd *pCVar3;
  int iVar4;
  char *pcVar5;
  HDC pHVar6;
  int iVar7;
  CWnd *this;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  short local_48;
  uint local_44;
  undefined4 local_40;
  int local_3c;
  short local_38;
  short local_34;
  int local_30;
  CGlobals local_2c [8];
  undefined4 local_24;
  short local_20;
  undefined4 local_1c;
  CString local_18 [4];
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e50b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFormView::OnInitialUpdate(param_1);
  uVar12 = 1;
  pCVar3 = CWnd::GetParentFrame((CWnd *)param_1);
  (**(code **)(*(int *)pCVar3 + 0xd0))(uVar12);
  CScrollView::ResizeParentToFit((CScrollView *)param_1,1);
  CGlobals::CGlobals((undefined4 *)local_2c);
  local_8 = 0;
  iVar4 = GetDocument((int)param_1);
  CGlobals::SetEcs(local_2c,*(undefined4 *)(iVar4 + 0x54));
  iVar4 = GetDocument((int)param_1);
  CGlobals::SetStd(*(int *)(iVar4 + 0x60));
  iVar4 = GetDocument((int)param_1);
  SetChassisGlobals(*(int *)(iVar4 + 0x5c));
  iVar4 = GetDocument((int)param_1);
  CGlobals::SetMdl(*(int *)(iVar4 + 0x58));
  pcVar5 = (char *)FUN_00404940(&g_strModelName);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x180),pcVar5);
  if (g_bDebug == 0) {
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x100),&DAT_004607c4);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xc0),&DAT_004607c8);
  }
  else {
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x100),s_File_Name___0045f6f8);
    pcVar5 = (char *)FUN_00404940(&g_strMdlFile);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xc0),pcVar5);
  }
  iVar4 = 0x58;
  pHVar6 = GetDC((HWND)0x0);
  iVar4 = GetDeviceCaps(pHVar6,iVar4);
  iVar10 = 0x5a;
  local_14 = (short)iVar4;
  pHVar6 = GetDC((HWND)0x0);
  iVar4 = GetDeviceCaps(pHVar6,iVar10);
  local_48 = 0;
  local_38 = 0;
  sVar1 = (short)((local_14 * 800) / 0x60);
  sVar2 = (short)(((short)iVar4 * 0x23f) / 0x60);
  local_20 = (short)iVar4;
  iVar4 = GetSystemMetrics(0x10);
  extraout_AX = (short)iVar4;
  iVar4 = GetSystemMetrics(0x11);
  if (0 < (int)extraout_AX - (int)sVar1) {
    local_48 = (short)(((int)extraout_AX - (int)sVar1) / 2);
    local_38 = (short)(((int)(short)iVar4 - (int)sVar2) / 2);
  }
  iVar11 = 1;
  iVar10 = (int)sVar2;
  iVar8 = (int)sVar1;
  iVar9 = (int)local_38;
  iVar7 = (int)local_48;
  local_34 = (short)iVar4;
  this = (CWnd *)CWnd::GetParent((int)param_1);
  CWnd::MoveWindow(this,iVar7,iVar9,iVar8,iVar10,iVar11);
  if ((extraout_AX < 0x321) && (0x60 < local_14)) {
    AfxMessageBox(s_Resolution_is_under_800_600_or_S_0045f708,0,0);
  }
  local_1c = HASP_PASS1;
  local_24 = HASP_PASS2;
  CString::CString(local_18);
  HaspSeed(local_24,local_1c,2,0x3039,0,local_1c,local_24,&local_30,&local_3c,&local_40,&local_44);
  local_30 = local_30 + 1;
  local_44 = local_44 - 1;
  DAT_0046058a = (short)((local_44 & 0xff) / 2) + -0x67;
  CString::~CString(local_18);
  local_8 = 0xffffffff;
  CGlobals::~CGlobals((undefined4 *)local_2c);
  ExceptionList = local_10;
  return;
}

