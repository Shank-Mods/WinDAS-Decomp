// OnInitDialog @ 00411b39  block .text  size 1884

/* NAMES.md: CFactPresetDlg::OnInitDialog  [sure] */

undefined4 CFactPresetDlg::OnInitDialog(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  CDialog *extraout_var;
  CDialog *this;
  undefined *puVar4;
  CString *this_00;
  undefined4 uVar5;
  int iVar6;
  undefined4 local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b77b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString((CString *)((int)register0x00000010 + -0x14));
  local_8 = 0;
  this = extraout_var;
  CSgModeGuard::CSgModeGuard((undefined4 *)((int)register0x00000010 + -0x28));
  local_8._0_1_ = 1;
  CDialog::OnInitDialog(this);
  CWnd::SetFont((CWnd *)(this + 0xc24),0x45fbb8,1);
  CWnd::SetFont((CWnd *)(this + 0x2a4),0x45fbb8,1);
  CWnd::ShowWindow((CWnd *)(this + 0x124),0);
  CWnd::ShowWindow((CWnd *)(this + 0xa4),0);
  CWnd::ShowWindow((CWnd *)(this + 0xe4),0);
  CGlobals::CGlobals((undefined4 *)((int)register0x00000010 + -0x1c));
  local_8 = CONCAT31(local_8._1_3_,2);
  pcVar1 = (char *)FUN_00404940(&g_strModelName);
  CWnd::SetWindowTextA((CWnd *)(this + 0x264),pcVar1);
  g_curItem = 0xffff;
  g_focusState = 0;
  DAT_004605b4 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 2));
  DAT_004605a4 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 2));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x6a4),(int)DAT_004605a4,(int)DAT_004605b4,1);
  DAT_004605b6 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 4));
  DAT_004605a6 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 4));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x664),(int)DAT_004605a6,(int)DAT_004605b6,1);
  DAT_004605b8 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 6));
  DAT_004605a8 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 6));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x624),(int)DAT_004605a8,(int)DAT_004605b8,1);
  DAT_004605ba = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 8));
  DAT_004605aa = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 8));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x5e4),(int)DAT_004605aa,(int)DAT_004605ba,1);
  DAT_004605bc = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 10));
  DAT_004605ac = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 10));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x5a4),(int)DAT_004605ac,(int)DAT_004605bc,1);
  DAT_004605be = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
  DAT_004605ae = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x564),(int)DAT_004605ae,(int)DAT_004605be,1);
  DAT_004605c0 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
  DAT_004605b0 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x524),(int)DAT_004605b0,(int)DAT_004605c0,1);
  DAT_004605c2 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
  DAT_004605b2 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
  CScrollBar::SetScrollRange((CScrollBar *)(this + 0x4e4),(int)DAT_004605b2,(int)DAT_004605c2,1);
  if (g_bProcOpen == 0) {
    MonitorEnterService();
  }
  if (g_bEcsLinkFailed == 0) {
    MdlEnterSgMode(0);
    MonitorUmtOnOffA();
    if (*(short *)(this + 0x60) == 0) {
      CListBox::ResetContent((int)(this + 0xc24));
      iVar3 = (int)*(short *)(g_mdlBlock + 0x10);
      for (iVar6 = 0; iVar6 < iVar3; iVar6 = iVar6 + 1) {
        CString::Format((CString *)(iVar6 + 1),(char *)((int)register0x00000010 + -0x14));
        iVar2 = FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
        CListBox::InsertString((CListBox *)(iVar2 + 0xc24),0xffffffff,iVar2);
        CString::operator=((CString *)(&g_regNameStrings + iVar6 * 4),&DAT_0045fbf8);
      }
    }
    else {
      CListBox::ResetContent((int)(this + 0xc24));
      iVar6 = (int)*(short *)(g_mdlBlock + 0x88d8);
      for (iVar3 = 0; iVar3 < iVar6; iVar3 = iVar3 + 1) {
        CString::Format((CString *)(g_mdlBlock + 0x88dc + iVar3 * 0x50),
                        (char *)((int)register0x00000010 + -0x14));
        iVar2 = FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
        CListBox::InsertString((CListBox *)(iVar2 + 0xc24),0xffffffff,iVar2);
        CString::operator=((CString *)(&g_regNameStrings + iVar3 * 4),&DAT_0045fbfc);
      }
    }
    DAT_004605cc = 0xffffffff;
    DAT_004605d0 = 0xffffffff;
    DAT_004605d4 = 0;
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 2));
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0xbe4),pcVar1);
    iVar3 = CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 4));
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(iVar3 + 0xba4),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 6));
    puVar4 = &DAT_00459d24;
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(puVar4 + 0xb64),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 8));
    this_00 = (CString *)((int)register0x00000010 + -0x14);
    CString::Format(this_00,(char *)this_00);
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(this_00 + 0xb24),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 10));
    iVar3 = 0x412177;
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(iVar3 + 0xae4),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0xc));
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(iVar3 + 0xaa4),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0xe));
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(iVar3 + 0xa64),pcVar1);
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsTiming + 0x10));
    CString::Format((CString *)((int)register0x00000010 + -0x14),
                    (char *)((int)register0x00000010 + -0x14));
    pcVar1 = (char *)FUN_00404940((undefined4 *)((int)register0x00000010 + -0x14));
    CWnd::SetWindowTextA((CWnd *)(iVar3 + 0xa24),pcVar1);
    ShowSignalInfo(iVar3);
  }
  else {
    (**(code **)(*(int *)this + 0xcc))();
  }
  uVar5 = 1;
  local_8._0_1_ = 1;
  CGlobals::~CGlobals((undefined4 *)((int)register0x00000010 + -0x1c));
  local_8 = (uint)local_8._1_3_ << 8;
  CSgModeGuard::~CSgModeGuard((undefined4 *)((int)register0x00000010 + -0x28));
  local_8 = 0xffffffff;
  CString::~CString((CString *)((int)register0x00000010 + -0x14));
  ExceptionList = local_10;
  return uVar5;
}

