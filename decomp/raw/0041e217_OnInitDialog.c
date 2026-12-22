// OnInitDialog @ 0041e217  block .text  size 2002

/* NAMES.md: CManualSgDlg::OnInitDialog  [sure] */

undefined4 __fastcall CManualSgDlg::OnInitDialog(CDialog *param_1)

{
  bool bVar1;
  CString *pCVar2;
  CString *pCVar3;
  short sVar4;
  CString *extraout_ECX;
  CString *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  CString *this_05;
  int iVar5;
  undefined4 uVar6;
  char acStack_34 [4];
  undefined *puVar7;
  undefined4 *puVar8;
  int iVar9;
  void *pvVar10;
  char acStack_a [6];
  
  ExceptionList = acStack_a + -6;
  CDialog::OnInitDialog(param_1);
  CSgCtrl::CSgCtrl((undefined4 *)(acStack_a + -0x1a));
  pCVar2 = (CString *)CSgCtrl::GetSgTiming();
  CSgCtrl::GetSgPatternState();
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x60),(CWnd *)0x0);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x60),(CWnd *)0x1);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x60),(CWnd *)0x2);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x60),(CWnd *)0x3);
  CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x60));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x60));
  if ((*(int *)(pCVar2 + 0x20) < 0x65) || (199 < *(int *)(pCVar2 + 0x20))) {
    CString::Format(pCVar2,&DAT_0045fc50);
  }
  else {
    CString::Format(pCVar2,&DAT_0045fc50);
  }
  if (*(int *)(pCVar2 + 0x20) == 0xc9) {
    CString::operator=((CString *)&DAT_0045fc50,s_Prime_Mode_0045a78c);
  }
  CString::operator=((CString *)&DAT_0045fc5c,(char *)pCVar2);
  CString::operator=((CString *)&DAT_0045fc68,(char *)(pCVar2 + 0x10));
  if (*(int *)(pCVar2 + 0x7c) == 0) {
    pCVar3 = CString::operator=((CString *)&DAT_0045fc74,s_NON_Interlace_0045a798);
    pCVar3 = *(CString **)pCVar3;
  }
  else {
    CString::operator=((CString *)&DAT_0045fc74,s_Interlace_0045a7a8);
    pCVar3 = extraout_ECX;
  }
  CString::Format(pCVar3,&DAT_0045fc80);
  CString::Format(pCVar2,&DAT_0045fc8c);
  CString::Format(this,&DAT_0045fc98);
  CString::Format(this_00,&DAT_0045fca4);
  CString::Format(pCVar2,&DAT_0045fcb0);
  CString::Format(this_01,&DAT_0045fcbc);
  iVar5 = 0x41e49c;
  CString::Format(this_02,&DAT_0045fcc8);
  CString::Format(pCVar2,&DAT_0045fcd4);
  CString::Format(this_03,&DAT_0045fce0);
  CString::Format(*(CString **)(pCVar2 + 0x48),&DAT_0045fcec);
  CString::Format(this_04,&DAT_0045fcf8);
  CString::Format(pCVar2,&DAT_0045fd04);
  CString::Format(*(CString **)(pCVar2 + 0x54),&DAT_0045fd10);
  pCVar2 = *(CString **)(pCVar2 + 0x58);
  CString::Format(this_05,&DAT_0045fd1c);
  puVar7 = &DAT_0045a810;
  CString::Format(pCVar2,&DAT_0045fd28);
  if (*(int *)(puVar7 + 100) == 1) {
    CString::operator=((CString *)&DAT_0045fd34,s_External_0045a814);
  }
  else {
    CString::operator=((CString *)&DAT_0045fd40,s_dummy_0045a820);
  }
  if (*(int *)(puVar7 + 0x68) == 1) {
    CString::operator=((CString *)&DAT_0045fd34,s_Composite_0045a828);
  }
  else {
    CString::operator=((CString *)&DAT_0045fd40,s_dummy_0045a834);
  }
  if (*(int *)(puVar7 + 0x60) == 1) {
    CString::operator=((CString *)&DAT_0045fd34,s_Sync_on_Green_0045a83c);
  }
  else {
    CString::operator=((CString *)&DAT_0045fd40,s_dummy_0045a84c);
  }
  if (*(int *)(puVar7 + 0x6c) == 0) {
    CString::operator=((CString *)&DAT_0045fd40,&DAT_0045a854);
  }
  else {
    CString::operator=((CString *)&DAT_0045fd40,&DAT_0045a858);
  }
  if (*(int *)(puVar7 + 0x70) == 0) {
    puVar8 = (undefined4 *)0x41e655;
    CString::operator=((CString *)&DAT_0045fd4c,&DAT_0045a85c);
  }
  else {
    puVar8 = (undefined4 *)0x41e66b;
    CString::operator=((CString *)&DAT_0045fd4c,&DAT_0045a860);
  }
  switch(*puVar8) {
  case 0:
    iVar9 = 0x41e69b;
    CString::operator=((CString *)&DAT_0045fd58,s_CROSSHATCH_0045a864);
    break;
  case 1:
    iVar9 = 0x41e6af;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_MEME_0045a870);
    break;
  case 2:
    iVar9 = 0x41e6c3;
    CString::operator=((CString *)&DAT_0045fd58,s_GRAYSCALE_0045a87c);
    break;
  case 3:
    iVar9 = 0x41e6d7;
    CString::operator=((CString *)&DAT_0045fd58,s_WHITE_0045a888);
    break;
  case 4:
    iVar9 = 0x41e6eb;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_USER_1_0045a890);
    break;
  case 5:
    iVar9 = 0x41e6ff;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_MOIRE_0045a89c);
    break;
  case 6:
    iVar9 = 0x41e713;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_43_HATCH_0045a8a8);
    break;
  case 7:
    iVar9 = 0x41e727;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_54_HATCH_0045a8b8);
    break;
  case 8:
    iVar9 = 0x41e738;
    CString::operator=((CString *)&DAT_0045fd58,s_SMALL_HATCH_0045a8c8);
    break;
  case 9:
    iVar9 = 0x41e749;
    CString::operator=((CString *)&DAT_0045fd58,s_GRAY_30IRE__0045a8d4);
    break;
  case 10:
    iVar9 = 0x41e75a;
    CString::operator=((CString *)&DAT_0045fd58,s_BLACK_0045a8e0);
    break;
  case 0xb:
    iVar9 = 0x41e76b;
    CString::operator=((CString *)&DAT_0045fd58,s_6__WHITE_0045a8e8);
    break;
  case 0xc:
    iVar9 = 0x41e77c;
    CString::operator=((CString *)&DAT_0045fd58,s_PATT_USER_2_0045a8f4);
    break;
  case 0xd:
    iVar9 = 0x41e78d;
    CString::operator=((CString *)&DAT_0045fd58,s_Special_WHITE_0045a900);
    break;
  default:
    iVar9 = 0x41e79e;
    CString::operator=((CString *)&DAT_0045fd58,s_CROSSHATCH_0045a910);
  }
  switch(*(undefined4 *)(iVar9 + 4)) {
  case 0:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_R_0045a91c);
    break;
  case 1:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_G_0045a924);
    break;
  case 2:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_B_0045a92c);
    break;
  default:
    CString::operator=((CString *)&DAT_0045fd64,s_Normal_RGB__0045a94c);
    break;
  case 4:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_RB_0045a934);
    break;
  case 5:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_RG_0045a93c);
    break;
  case 6:
    CString::operator=((CString *)&DAT_0045fd64,s_GUN_BG_0045a944);
  }
  if (DAT_0045fc3c == 1) {
    CString::operator=((CString *)&DAT_0045fd6c,s_Information_0045a958);
    CString::operator=((CString *)&DAT_0045fd78,&DAT_0045a964);
    CString::operator=((CString *)&DAT_0045fd70,(CString *)&DAT_0045fc28);
  }
  else {
    CString::operator=((CString *)&DAT_0045fd6c,&DAT_0045a968);
  }
  sVar4 = 1;
  do {
    if (0x1d < sVar4) {
LAB_0041e9c2:
      uVar6 = 1;
      pvVar10 = (void *)0x41e9d8;
      CSgCtrl::~CSgCtrl((undefined4 *)(acStack_a + -0x1a));
      ExceptionList = pvVar10;
      return uVar6;
    }
    CMSFlexGrid::SetRow((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(iVar5 + 0x60),(CWnd *)(int)sVar4);
    bVar1 = operator(&g_manualSgLabels + sVar4 * 0xc,&DAT_0045a96c);
    if (bVar1) {
      CMSFlexGrid::SetRows((CWnd *)(iVar5 + 0x60));
      goto LAB_0041e9c2;
    }
    _itoa((int)sVar4,acStack_a + -0x12,10);
    CMSFlexGrid::SetCol((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetText((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetCol((CWnd *)(iVar5 + 0x60));
    FUN_00404940((undefined4 *)(&g_manualSgLabels + sVar4 * 0xc));
    CMSFlexGrid::SetText((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetCol((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetCellAlignment((CWnd *)(iVar5 + 0x60));
    FUN_00404940((undefined4 *)(&DAT_0045fc44 + sVar4 * 0xc));
    CMSFlexGrid::SetText((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetCol((CWnd *)(iVar5 + 0x60));
    CMSFlexGrid::SetCellAlignment((CWnd *)(iVar5 + 0x60));
    FUN_00404940((undefined4 *)(&DAT_0045fc48 + sVar4 * 0xc));
    CMSFlexGrid::SetText((CWnd *)(iVar5 + 0x60));
    sVar4 = sVar4 + 1;
  } while( true );
}

