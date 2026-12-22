// OnInitDialog @ 0041652d  block .text  size 1470

/* NAMES.md: CFactPresetSimpleDlg::OnInitDialog  [sure] */

undefined4 __fastcall CFactPresetSimpleDlg::OnInitDialog(CDialog *param_1)

{
  char *pcVar1;
  int iVar2;
  CString *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  CString *this_05;
  CString *this_06;
  undefined4 auStackY_234 [128];
  undefined *puVar3;
  CString *pCVar4;
  undefined4 uVar5;
  void *pvVar6;
  CString aCStack_6 [2];
  
  pvVar6 = ExceptionList;
  ExceptionList = aCStack_6 + -10;
  CDialog::OnInitDialog(param_1);
  CString::CString(aCStack_6 + -0xe);
  CSgModeGuard::CSgModeGuard(auStackY_234 + 0x85);
  CGlobals::CGlobals((undefined4 *)(aCStack_6 + -0x16));
  CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
  g_curItem = 0xffff;
  g_focusState = 0;
  DAT_004605b4 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 2));
  DAT_004605a4 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 2));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x7e0),(int)DAT_004605a4,(int)DAT_004605b4,1);
  DAT_004605b6 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 4));
  DAT_004605a6 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 4));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x7a0),(int)DAT_004605a6,(int)DAT_004605b6,1);
  DAT_004605b8 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 6));
  DAT_004605a8 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 6));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x760),(int)DAT_004605a8,(int)DAT_004605b8,1);
  DAT_004605ba = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 8));
  DAT_004605aa = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 8));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x720),(int)DAT_004605aa,(int)DAT_004605ba,1);
  DAT_004605bc = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 10));
  DAT_004605ac = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 10));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x6e0),(int)DAT_004605ac,(int)DAT_004605bc,1);
  DAT_004605be = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
  DAT_004605ae = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x6a0),(int)DAT_004605ae,(int)DAT_004605be,1);
  DAT_004605c0 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
  DAT_004605b0 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x660),(int)DAT_004605b0,(int)DAT_004605c0,1);
  DAT_004605c2 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
  DAT_004605b2 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
  CScrollBar::SetScrollRange((CScrollBar *)(param_1 + 0x620),(int)DAT_004605b2,(int)DAT_004605c2,1);
  if (g_bProcOpen == 0) {
    MonitorEnterService();
  }
  if (g_bEcsLinkFailed == 0) {
    MdlEnterSgMode(0);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 2));
    CString::Format(this,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0x560),pcVar1);
    iVar2 = CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 4));
    CString::Format(this_00,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x520),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 6));
    puVar3 = &DAT_00459ee0;
    CString::Format(this_01,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(puVar3 + 0x4e0),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 8));
    pCVar4 = aCStack_6 + -0xe;
    CString::Format(this_02,(char *)pCVar4);
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(pCVar4 + 0x4a0),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 10));
    param_1 = (CDialog *)0x4169cd;
    CString::Format(this_03,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x460),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
    CString::Format(this_04,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x420),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
    CString::Format(this_05,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x3e0),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
    CString::Format(this_06,(char *)(aCStack_6 + -0xe));
    pcVar1 = (char *)FUN_00404940((undefined4 *)(aCStack_6 + -0xe));
    pvVar6 = (void *)0x416aa4;
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x3a0),pcVar1);
  }
  else {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  ReadAllValues((int)param_1);
  uVar5 = 1;
  CGlobals::~CGlobals((undefined4 *)(aCStack_6 + -0x16));
  CSgModeGuard::~CSgModeGuard(auStackY_234 + 0x85);
  CString::~CString(aCStack_6 + -0xe);
  ExceptionList = pvVar6;
  return uVar5;
}

