// OnInitDialog @ 0042e3e7  block .text  size 3188

/* NAMES.md: CStepDlg::OnInitDialog  [sure] */

undefined4 __fastcall CStepDlg::OnInitDialog(CDialog *param_1)

{
  short sVar1;
  tagRECT *ptVar2;
  char *pcVar3;
  tagRECT *ptVar4;
  uint uVar5;
  ulong uVar6;
  CWnd *pCVar7;
  undefined *puVar8;
  CString *pCVar9;
  undefined4 uVar10;
  CRect aCStack_da [10];
  CRect local_d0 [16];
  CRect local_c0 [16];
  CRect local_b0 [16];
  CRect local_a0 [16];
  CRect local_90 [16];
  CRect local_80 [16];
  CRect local_70 [16];
  CRect local_60 [16];
  CRect local_50 [16];
  CWnd local_40 [8];
  CString *local_38;
  int local_30;
  tagRECT local_2c;
  CString local_1c [4];
  short local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d54d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CString::CString(local_1c);
  local_8 = 0;
  CRect::CRect(&local_2c);
  CRect::CRect(local_40);
  DAT_0046035e = 0;
  CWnd::SetFont((CWnd *)(param_1 + 0x836c),0x4602b8,1);
  CWnd::SetFont((CWnd *)(param_1 + 0x83ec),0x4602b0,1);
  *(undefined2 *)(param_1 + 0x8368) = 1;
  *(undefined2 *)(param_1 + 0x84ac) = 0;
  CWnd::GetClientRect((CWnd *)param_1,&local_2c);
  CString::Format((CString *)local_2c.left,(char *)local_1c);
  CWnd::GetWindowRect(local_40,(LPRECT)local_40);
  CString::Format(local_38,(char *)local_1c);
  local_18 = 0x28e;
  DAT_0046009a = (short)((local_2c.right * 0x6e) / 0x28e);
  sVar1 = (short)((local_2c.right * 0x43) / 100);
  DAT_00460098 = sVar1 + -0x9e;
  DAT_00460094 = sVar1 + -0x88;
  DAT_00460096 = (short)((local_2c.right * 0xd2) / 0x28e);
  DAT_00460092 = 0;
  DAT_00460090 = (short)((local_2c.right * 0x1e) / 0x28e);
  DAT_0046008e = (short)((local_2c.right * 0xf0) / 0x28e);
  DAT_0046008c = (short)((local_2c.right * 0x11d) / 0x28e);
  pCVar7 = (CWnd *)local_38;
  for (local_30 = 0; local_30 < 5; local_30 = local_30 + 1) {
    pCVar7 = (CWnd *)&DAT_0045bbdc;
    CString::Format(local_1c,(char *)local_1c);
    uVar5 = local_30 + 0x81;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_50,(int)DAT_0046009a,(int)DAT_00460098,(int)DAT_00460096,
                          (int)DAT_00460094);
    uVar6 = 0x10010000;
    pcVar3 = (char *)FUN_00404940((undefined4 *)local_1c);
    CButton::Create((CButton *)(&ptVar2[6].left)[local_30],pcVar3,uVar6,ptVar2,pCVar7,uVar5);
    uVar5 = local_30 + 0xa1;
    ptVar4 = (tagRECT *)
             CRect::CRect(local_60,(int)DAT_0046008e,(int)DAT_00460098,(int)DAT_0046008c,
                          (int)DAT_00460094);
    CEdit::Create((CEdit *)(&ptVar4[7].top)[local_30],0x10810000,ptVar4,(CWnd *)ptVar2,uVar5);
    DAT_00460098 = DAT_00460098 + DAT_00460090;
    DAT_00460094 = DAT_00460094 + DAT_00460090;
    pCVar7 = (CWnd *)0x42e725;
    CWnd::SetFont((CWnd *)(&ptVar4[6].left)[local_30],0x4602c0,1);
  }
  DAT_0046008a = (short)((local_2c.right * 0x1a4) / (int)local_18);
  DAT_00460088 = (short)((local_2c.right * 0x32) / (int)local_18);
  DAT_00460086 = (short)((local_2c.right * 0x230) / (int)local_18);
  DAT_00460084 = (short)((local_2c.right * 0x41) / (int)local_18);
  DAT_00460082 = (undefined2)(0 / (int)local_18);
  DAT_00460080 = (short)((local_2c.right * 0x1e) / (int)local_18);
  DAT_0046007e = (short)((local_2c.right * 0x23a) / (int)local_18);
  DAT_0046007c = (short)((local_2c.right * 0x267) / (int)local_18);
  DAT_0046007a = (short)((local_2c.right * 0x159) / (int)local_18);
  DAT_00460078 = (short)((local_2c.right * 0x19f) / (int)local_18);
  DAT_00460076 = (short)((local_2c.right * 0x1a4) / (int)local_18);
  DAT_00460074 = (short)((local_2c.right * 500) / (int)local_18);
  *(short *)(pCVar7 + 0x144) = DAT_0046008a;
  *(short *)(pCVar7 + 0x146) = DAT_00460088;
  *(short *)(pCVar7 + 0x148) = DAT_00460086;
  *(short *)(pCVar7 + 0x14a) = DAT_00460084;
  *(undefined2 *)(pCVar7 + 0x14c) = DAT_00460082;
  *(short *)(pCVar7 + 0x14e) = DAT_00460080;
  *(short *)(pCVar7 + 0x150) = DAT_0046007e;
  *(short *)(pCVar7 + 0x152) = DAT_0046007c;
  *(short *)(pCVar7 + 0x154) = DAT_0046007a;
  *(short *)(pCVar7 + 0x156) = DAT_00460078;
  for (local_30 = 0; local_30 < 8; local_30 = local_30 + 1) {
    uVar5 = local_30 + 0x89;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_70,(int)DAT_0046008a,(int)DAT_00460088,(int)DAT_00460086,
                          (int)DAT_00460084);
    CScrollBar::Create(*(CScrollBar **)(pCVar7 + local_30 * 4 + 0x88),0x10110000,ptVar2,pCVar7,uVar5
                      );
    uVar5 = local_30 + 0x91;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_80,(int)DAT_0046007e,(int)DAT_00460088,(int)DAT_0046007c,
                          (int)DAT_00460084);
    CEdit::Create(*(CEdit **)(pCVar7 + local_30 * 4 + 0xa8),0x10810000,ptVar2,pCVar7,uVar5);
    uVar5 = local_30 + 0x99;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_90,(int)DAT_0046007a,(int)DAT_00460088,(int)DAT_00460078,
                          (int)DAT_00460084);
    CStatic::Create(*(CStatic **)(pCVar7 + local_30 * 4 + 200),s_1234567_0045bbe4,0x1000000b,ptVar2,
                    pCVar7,uVar5);
    DAT_00460088 = DAT_00460088 + DAT_00460080;
    DAT_00460084 = DAT_00460084 + DAT_00460080;
    CWnd::SetFont(*(CWnd **)(local_30 * 4 + 0x460398),0x4602d0,1);
    pCVar7 = (CWnd *)&DAT_004602c8;
    CWnd::SetFont(*(CWnd **)(local_30 * 4 + 0x460370),0x4602c8,1);
  }
  DAT_0046008a = *(short *)(pCVar7 + 0x144);
  DAT_00460086 = *(short *)(pCVar7 + 0x148);
  DAT_00460082 = *(undefined2 *)(pCVar7 + 0x14c);
  DAT_00460080 = *(short *)(pCVar7 + 0x14e);
  DAT_0046007e = *(short *)(pCVar7 + 0x150);
  DAT_0046007c = *(short *)(pCVar7 + 0x152);
  DAT_0046007a = *(short *)(pCVar7 + 0x154);
  DAT_00460078 = *(short *)(pCVar7 + 0x156);
  DAT_00460088 = *(short *)(pCVar7 + 0x146) + DAT_00460080;
  DAT_00460084 = *(short *)(pCVar7 + 0x14a) + DAT_00460080;
  for (local_30 = 0; local_30 < 4; local_30 = local_30 + 1) {
    uVar5 = local_30 + 0x99;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_a0,(int)DAT_0046007a,(int)DAT_00460088,(int)DAT_00460078,
                          (int)DAT_00460084);
    CStatic::Create(*(CStatic **)(pCVar7 + local_30 * 4 + 0x108),s_1234567_0045bbec,0x1000000b,
                    ptVar2,pCVar7,uVar5);
    uVar5 = local_30 + 0x99;
    ptVar2 = (tagRECT *)
             CRect::CRect(local_b0,(int)DAT_0046008a,(int)DAT_00460088,(int)DAT_00460086,
                          (int)DAT_00460084);
    CStatic::Create(*(CStatic **)(pCVar7 + local_30 * 4 + 0xe8),s_1234567_0045bbf4,0x1000000b,ptVar2
                    ,pCVar7,uVar5);
    DAT_00460088 = DAT_00460088 + DAT_00460080 * 2;
    DAT_00460084 = DAT_00460084 + DAT_00460080 * 2;
    CWnd::SetFont(*(CWnd **)(local_30 * 4 + 0x4603d8),0x4602d0,1);
    pCVar7 = (CWnd *)&g_fontStepBig;
    CWnd::SetFont(*(CWnd **)(local_30 * 4 + 0x460390),0x4602a8,1);
  }
  DAT_00460088 = *(short *)(pCVar7 + 0x146);
  DAT_00460086 = *(short *)(pCVar7 + 0x148);
  DAT_00460080 = *(short *)(pCVar7 + 0x14e);
  DAT_00460084 = *(short *)(pCVar7 + 0x14a);
  uVar5 = 0x9a;
  ptVar2 = (tagRECT *)
           CRect::CRect(local_c0,(int)DAT_00460076,(int)DAT_00460088,(int)DAT_00460074,
                        (int)DAT_00460084);
  CEdit::Create(*(CEdit **)(pCVar7 + 300),0x10810000,ptVar2,pCVar7,uVar5);
  uVar5 = 0x9b;
  ptVar2 = (tagRECT *)
           CRect::CRect(local_d0,(int)DAT_00460076,(int)DAT_00460088 + (int)DAT_00460080,
                        (int)DAT_00460074,(int)DAT_00460084 + (int)DAT_00460080);
  CEdit::Create(*(CEdit **)(pCVar7 + 0x130),0x10810000,ptVar2,pCVar7,uVar5);
  uVar5 = 0x9c;
  ptVar2 = (tagRECT *)
           CRect::CRect(aCStack_da + -6,(int)DAT_00460076,(int)DAT_00460088 + DAT_00460080 * 2,
                        (int)DAT_00460074,(int)DAT_00460084 + DAT_00460080 * 2);
  CEdit::Create(*(CEdit **)(pCVar7 + 0x134),0x10810000,ptVar2,pCVar7,uVar5);
  CWnd::SetFont(pCRam004603f4,0x4602c8,1);
  CWnd::SetFont(pCRam004603f8,0x4602c8,1);
  puVar8 = &DAT_004602c8;
  CWnd::SetFont(pCRam004603fc,0x4602c8,1);
  pCVar9 = (CString *)0x42ef21;
  CWnd::ShowWindow((CWnd *)(puVar8 + 0x83ec),5);
  *(CString **)(pCVar9 + 0x8360) = pCVar9 + 0x15e;
  for (local_14 = 1; local_14 < 0x100; local_14 = local_14 + 1) {
    pCVar9[local_14 * 0x82 + 0x177] = (CString)0x63;
    pCVar9[local_14 * 0x82 + 0x15e] = (CString)0x0;
  }
  for (local_30 = 0; local_30 < 0x65; local_30 = local_30 + 1) {
    (&DAT_00460170)[local_30] = 0;
  }
  for (local_30 = 0; local_30 < 0x19; local_30 = local_30 + 1) {
    (&DAT_0046013c)[local_30] = 0xffff;
  }
  DAT_00460106 = 0;
  DAT_004600fc = 0;
  LoadPrc(pCVar9);
  DAT_0046035a = *(undefined2 *)(pCVar9 + 0x188);
  ResetSgCache();
  DAT_0046035c = 1;
  RunSteps();
  DAT_004604f4 = pCVar9;
  local_8 = 0xffffffff;
  uVar10 = 0x42f047;
  CString::~CString(local_1c);
  ExceptionList = local_10;
  return uVar10;
}

