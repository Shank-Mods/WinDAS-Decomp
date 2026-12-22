// ExecStep @ 004302e2  block .text  size 14328

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CStepDlg::ExecStep  [sure] */

void CStepDlg::ExecStep(void)

{
  short sVar1;
  undefined4 *puVar2;
  LPARAM LVar3;
  CString *pCVar4;
  char *pcVar5;
  char *pcVar6;
  CWnd *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  CString *this_05;
  CString *this_06;
  CString local_194c [4];
  CString local_1948 [4];
  CString local_1944 [4];
  short asStackY_1940 [12];
  short local_1928;
  CWnd aCStackY_1924 [12];
  short local_1918;
  short asStackY_1914 [12];
  CFactPresetDlg local_18fc [96];
  undefined2 local_189c;
  CFailureDlg local_c98 [288];
  int local_b78;
  uint local_b74;
  undefined4 local_b70;
  CString *local_b6c;
  short local_b68;
  CManualSgDlg local_b64 [160];
  undefined4 local_ac4 [2];
  uint local_abc;
  CString local_ab8 [4];
  ushort local_ab4 [26];
  ushort local_a80;
  short local_a7c;
  CFactPresetSimpleDlg local_a78 [2632];
  undefined4 uStackY_30;
  short sVar7;
  uint uVar8;
  uint uVar9;
  undefined1 uVar10;
  undefined1 auStack_6 [2];
  
  uVar10 = SUB41(ExceptionList,0);
  pcVar6 = ExceptionList;
  ExceptionList = auStack_6 + -10;
  FUN_00449db0(uVar10);
  local_abc = 0;
  CString::CString(local_ab8);
  CFailureDlg::CFailureDlg(local_c98,this);
  CFactPresetDlg::CFactPresetDlg(local_18fc,this);
  CFactPresetSimpleDlg::CFactPresetSimpleDlg(local_a78,(CWnd *)0x0);
  CManualSgDlg::CManualSgDlg(local_b64,(CWnd *)0x0);
  CSgCtrl::CSgCtrl(&local_b70);
  CSgCtrl::GetSgPatternState();
  CGlobals::CGlobals(local_ac4);
  switch(this[DAT_0046035c * 0x82 + 0x177]) {
  case (CWnd)0x1:
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460324 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x192);
      *(undefined2 *)(&DAT_00460314 + (int)local_b6c * 2) = 0xffff;
      *(undefined2 *)(&DAT_00460304 + (int)local_b6c * 2) = 0xffff;
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowButtons(this);
    SetupSliders(0);
    ShowMessages((int)this);
    break;
  case (CWnd)0x2:
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowButtons(this);
    DAT_004602da = 0;
    ShowMessages((int)this);
    break;
  case (CWnd)0x3:
    if (*(short *)(g_chsItems + 0x14) == 0) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bdd0);
    }
    else {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bdf8);
      local_b78 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x14),local_abc,1);
      if (local_b78 != 1) {
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45be18);
      }
    }
    break;
  case (CWnd)0x4:
    if (*(short *)(g_chsItems + 0x16) == 0) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45be34);
    }
    else {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45be58);
      local_b78 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x16),local_abc,1);
      if (local_b78 != 1) {
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45be74);
      }
    }
    break;
  case (CWnd)0x5:
    if (*(short *)(g_chsItems + 0x22) == 0) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45be90);
    }
    else {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45beb4);
      local_b78 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x22),local_abc,1);
      if (local_b78 != 1) {
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bed4);
      }
    }
    break;
  case (CWnd)0x6:
    if (*(short *)(g_chsItems + 0x18) == 0) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bef0);
    }
    else {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bf14);
      local_b78 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x18),local_abc,1);
      if (local_b78 != 1) {
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bf34);
      }
    }
    break;
  case (CWnd)0x7:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45bf50);
    local_b6c = (CString *)0x0;
    while (((int)local_b6c < 0x19 &&
           (*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178) != -1))) {
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                          (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
      CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
      if ((this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa] == (CWnd)0x0) ||
         (100 < (byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa])) {
        pcVar6 = (char *)0x0;
        AfxMessageBox(s_V_XX_data_is_NG__>_can_t_read___S_0045bf84,0,0);
      }
      else {
        local_b78 = CEcsMonitor::ReadReg
                              (g_pEcs,(int)*(short *)(this + (int)local_b6c * 2 +
                                                             DAT_0046035c * 0x82 + 0x178),&local_abc
                               ,1);
        if (local_b78 == 1) {
          CString::Format(local_ab8,(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          pcVar6 = (char *)0xffffffff;
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          *(undefined2 *)
           (&DAT_004601d8 + (uint)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa] * 2) =
               (undefined2)local_abc;
          (&DAT_00460170)[(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa]] = 1;
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                              (int)*(short *)(this + (int)local_b6c * 2 +
                                                     DAT_0046035c * 0x82 + 0x178));
          CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          pcVar6 = (char *)0x0;
          AfxMessageBox(s_REG_read_is_NG__>_can_t_access___0045bfe4,0,0);
          (&DAT_00460170)[(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa]] = 0;
        }
      }
      local_b6c = (CString *)((int)local_b6c + 1);
    }
    break;
  case (CWnd)0x8:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c030);
    local_b6c = (CString *)0x0;
    while (((int)local_b6c < 0x19 &&
           (*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178) != -1))) {
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                          (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
      CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
      if ((this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa] == (CWnd)0x0) ||
         (100 < (byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa])) {
        pcVar6 = (char *)0x0;
        AfxMessageBox(s_V_XX_data_is_NG__>_can_t_write___0045c064,0,0);
      }
      else if ((&DAT_00460170)[(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa]] == '\0') {
        CString::Format((CString *)(uint)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa],
                        (char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        uVar8 = 0;
        pcVar5 = s_Check_DasEdit_data___0045c0c4;
        puVar2 = (undefined4 *)operator+(local_1944,(char *)local_ab8);
        pcVar6 = (char *)FUN_00404940(puVar2);
        AfxMessageBox(pcVar6,(uint)pcVar5,uVar8);
        pcVar6 = (char *)0x4313c9;
        CString::~CString(local_1944);
      }
      else {
        local_abc = (uint)*(short *)(&DAT_004601d8 +
                                    (uint)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1aa] *
                                    2);
        local_b78 = CEcsMonitor::WriteReg
                              (g_pEcs,(int)*(short *)(this + (int)local_b6c * 2 +
                                                             DAT_0046035c * 0x82 + 0x178),local_abc,
                               1);
        if (local_b78 == 1) {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                              (int)*(short *)(this + (int)local_b6c * 2 +
                                                     DAT_0046035c * 0x82 + 0x178));
          CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          pcVar6 = (char *)0xffffffff;
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                              (int)*(short *)(this + (int)local_b6c * 2 +
                                                     DAT_0046035c * 0x82 + 0x178));
          CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          pcVar6 = (char *)0x0;
          AfxMessageBox(s_REG_write_is_NG__>_can_t_access___0045c0fc,0,0);
        }
      }
      local_b6c = (CString *)((int)local_b6c + 1);
    }
    break;
  case (CWnd)0x9:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c154);
    local_b6c = (CString *)0x0;
    while (((int)local_b6c < 0x19 &&
           (*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178) != -1))) {
      local_b78 = CEcsMonitor::WriteReg
                            (g_pEcs,(int)*(short *)(this + (int)local_b6c * 2 +
                                                           DAT_0046035c * 0x82 + 0x178),
                             (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x1aa
                                            ),1);
      if (local_b78 == 1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                            (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178)
                           );
        CString::Format(local_ab8,(char *)local_ab8);
        pcVar6 = (char *)FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,(LPARAM)pcVar6);
      }
      else {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                            (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178)
                           );
        CString::Format(local_ab8,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        pcVar6 = (char *)0x0;
        AfxMessageBox(s_REG_write_is_NG__>_can_t_access___0045c190,0,0);
      }
      local_b6c = (CString *)((int)local_b6c + 1);
    }
    break;
  case (CWnd)0xa:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c1e8);
    sVar1 = CSgCtrl::GetSgType();
    if (sVar1 == 9) {
      CDialog::DoModal((CDialog *)local_a78);
    }
    else {
      local_189c = 0;
      CDialog::DoModal((CDialog *)local_18fc);
    }
    break;
  case (CWnd)0xb:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c204);
    CDialog::DoModal((CDialog *)local_c98);
    break;
  case (CWnd)0xc:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c220);
    JobMath((CStepDlg *)this,(char *)(this + DAT_0046035c * 0x82 + 0x178));
    break;
  case (CWnd)0xe:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c238);
    CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x28));
    CString::Format(this_00,(char *)local_ab8);
    LVar3 = FUN_00404940((undefined4 *)local_ab8);
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    if ((this[DAT_0046035c * 0x82 + 0x178] == (CWnd)0x0) ||
       (100 < (byte)this[DAT_0046035c * 0x82 + 0x178])) {
      AfxMessageBox(s_V_XX_data_is_NG__>_can_t_read___S_0045c26c,0,0);
    }
    local_b78 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x28),&local_abc,1);
    if (local_b78 == 1) {
      *(undefined2 *)(&DAT_004601d8 + (uint)(byte)this[DAT_0046035c * 0x82 + 0x178] * 2) =
           (undefined2)local_abc;
      (&DAT_00460170)[(byte)this[DAT_0046035c * 0x82 + 0x178]] = 1;
      CString::Format((CString *)this,(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      pcVar6 = (char *)0xffffffff;
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    }
    else {
      CString::Format(this_01,(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
      pcVar6 = (char *)0x0;
      AfxMessageBox(s_ABL_read_is_NG__>_can_t_read___C_0045c2cc,0,0);
    }
    break;
  case (CWnd)0xf:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c314);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 0x19;
        local_b6c = (CString *)((int)local_b6c + 1)) {
      (&DAT_0046013c)[(int)local_b6c] =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
      if ((&DAT_0046013c)[(int)local_b6c] != -1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c]);
        CString::Format(local_ab8,(char *)local_ab8);
        pcVar6 = (char *)FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,(LPARAM)pcVar6);
      }
    }
    break;
  case (CWnd)0x10:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c344);
    if (DAT_0046013c == -1) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c360);
      AfxMessageBox(s_Reserve_read_is_NG__>_not_set_re_0045c38c,0,0);
    }
    else {
      DAT_00460106 = '\x01';
      for (local_b6c = (CString *)0x0;
          ((int)local_b6c < 0x19 && ((&DAT_0046013c)[(int)local_b6c] != -1));
          local_b6c = (CString *)((int)local_b6c + 1)) {
        local_b78 = CEcsMonitor::ReadReg(g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c],&local_abc,1);
        *(undefined2 *)(&DAT_00460108 + (int)local_b6c * 2) = (undefined2)local_abc;
        if (local_b78 == 1) {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c]);
          CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
          pcVar6 = (char *)FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,(LPARAM)pcVar6);
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c]);
          CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          pcVar6 = (char *)0x0;
          AfxMessageBox(s_REG_read_is_NG__>_can_t_read___C_0045c3f8,0,0);
          DAT_00460106 = '\0';
        }
      }
    }
    break;
  case (CWnd)0x11:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c454);
    if (DAT_00460106 == '\0') {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c470);
      AfxMessageBox(s_Reserve_write_is_NG__>_not_read_r_0045c4a0,0,0);
    }
    else {
      for (local_b6c = (CString *)0x0;
          ((int)local_b6c < 0x19 && ((&DAT_0046013c)[(int)local_b6c] != -1));
          local_b6c = (CString *)((int)local_b6c + 1)) {
        local_abc = (uint)*(short *)(&DAT_00460108 + (int)local_b6c * 2);
        local_b78 = CEcsMonitor::WriteReg(g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c],local_abc,1);
        if (local_b78 == 1) {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c]);
          CString::Format(this_02,(char *)local_ab8);
          pcVar6 = (char *)FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,(LPARAM)pcVar6);
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)(&DAT_0046013c)[(int)local_b6c]);
          CString::Format(local_ab8,(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          pcVar6 = (char *)0x0;
          AfxMessageBox(s_REG_write_is_NG__>_can_t_write___0045c51c,0,0);
        }
      }
    }
    break;
  case (CWnd)0x12:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c73c);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 3; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      if (*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178) == -1) {
        CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_JOB_RGB_MIN_JMP_is_NG__>_not_reg_0045c774,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      if ((this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e] == (CWnd)0x0) ||
         (DAT_0046035a <= (short)(ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e]))
      {
        CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_JOB_RGB_MIN_JMP_is_NG__>_data_is_0045c7d0,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      local_b78 = CEcsMonitor::ReadReg
                            (g_pEcs,(int)*(short *)(this + (int)local_b6c * 2 +
                                                           DAT_0046035c * 0x82 + 0x178),&local_abc,1
                            );
      if (local_b78 != 1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                            (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178)
                           );
        CString::Format(this_03,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_Read_access_is_NG__Check_conditi_0045c830,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      (&DAT_00460100)[(int)local_b6c] = (undefined2)local_abc;
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e];
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                          (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
      uStackY_30 = 0x43282d;
      CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    }
    if (DAT_00460102 <= DAT_00460100) {
      local_1918 = DAT_00460102;
    }
    else {
      local_1918 = DAT_00460100;
    }
    local_b6c = (CString *)(uint)(DAT_00460102 <= DAT_00460100);
    if (DAT_00460104 < local_1918) {
      local_1918 = DAT_00460104;
      local_b6c = (CString *)0x2;
    }
    CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                        (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
    CString::Format(this_04,(char *)local_ab8);
    LVar3 = FUN_00404940((undefined4 *)local_ab8);
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    DAT_0046035c = *(short *)(&DAT_00460344 + (int)local_b6c * 2) + -1;
    break;
  case (CWnd)0x13:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c8b4);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 3; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      if (*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178) == -1) {
        CString::Format(local_ab8,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_JOB_RGB_MAX_JMP_is_NG__>_not_reg_0045c8ec,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      if ((this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e] == (CWnd)0x0) ||
         (DAT_0046035a <= (short)(ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e]))
      {
        CString::Format(local_ab8,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_JOB_RGB_MAX_JMP_is_NG__>_data_is_0045c948,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      local_b78 = CEcsMonitor::ReadReg
                            (g_pEcs,(int)*(short *)(this + (int)local_b6c * 2 +
                                                           DAT_0046035c * 0x82 + 0x178),&local_abc,1
                            );
      if (local_b78 != 1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                            (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178)
                           );
        CString::Format((CString *)((int)local_b6c + 1),(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        AfxMessageBox(s_Write_access_is_NG__Check_condit_0045c9a8,0,0);
        CGlobals::~CGlobals(local_ac4);
        CSgCtrl::~CSgCtrl(&local_b70);
        CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
        CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
        CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
        CFailureDlg::~CFailureDlg((CDialog *)local_c98);
        CString::~CString(local_ab8);
        ExceptionList = pcVar6;
        return;
      }
      (&DAT_00460100)[(int)local_b6c] = (undefined2)local_abc;
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17e];
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                          (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
      uStackY_30 = 0x432da4;
      CString::Format(local_ab8,(char *)local_ab8);
      LVar3 = FUN_00404940((undefined4 *)local_ab8);
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    }
    if (DAT_00460100 <= DAT_00460102) {
      local_1928 = DAT_00460102;
    }
    else {
      local_1928 = DAT_00460100;
    }
    local_b6c = (CString *)(uint)(DAT_00460100 <= DAT_00460102);
    if (local_1928 < DAT_00460104) {
      local_1928 = DAT_00460104;
      local_b6c = (CString *)0x2;
    }
    CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                        (int)*(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178));
    CString::Format(this_05,(char *)local_ab8);
    LVar3 = FUN_00404940((undefined4 *)local_ab8);
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    DAT_0046035c = *(short *)(&DAT_00460344 + (int)local_b6c * 2) + -1;
    break;
  case (CWnd)0x14:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45ca30);
    CString::Format((CString *)(int)*(short *)(this + DAT_0046035c * 0x82 + 0x178),(char *)local_ab8
                   );
    LVar3 = FUN_00404940((undefined4 *)local_ab8);
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    CString::Format((CString *)this,(char *)local_ab8);
    LVar3 = FUN_00404940((undefined4 *)local_ab8);
    pcVar6 = (char *)0xffffffff;
    pcVar5 = (char *)0x432f88;
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
    if ((*(short *)(this + DAT_0046035c * 0x82 + 0x178) < 0) ||
       (100 < *(short *)(this + DAT_0046035c * 0x82 + 0x178))) {
      pcVar6 = (char *)0x0;
      pcVar5 = s_IRE_data_is_NG__>_can_t_set___Se_0045ca6c;
      AfxMessageBox(s_IRE_data_is_NG__>_can_t_set___Se_0045ca6c,0,0);
    }
    if ((*(short *)(this + DAT_0046035c * 0x82 + 0x17a) < 0) ||
       (100 < *(short *)(this + DAT_0046035c * 0x82 + 0x17a))) {
      pcVar6 = (char *)0x0;
      pcVar5 = s_IRE_data_is_NG__>_can_t_set___Se_0045caa4;
      AfxMessageBox(s_IRE_data_is_NG__>_can_t_set___Se_0045caa4,0,0);
    }
    DAT_004606b2 = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x17a);
    DAT_004606b0 = *(short *)(this + DAT_0046035c * 0x82 + 0x178);
    pcVar5[0] = '\r';
    pcVar5[1] = '\0';
    pcVar5[2] = '\0';
    pcVar5[3] = '\0';
    DAT_00460364 = 0xd;
    CSgCtrl::SgApply();
    sVar1 = CSgCtrl::GetSgType();
    if (sVar1 == 8) {
      DAT_0045fc3c = 1;
      pcVar6 = (char *)(int)DAT_004606b0;
      CString::Format((CString *)pcVar6,&DAT_0045fc28);
      CDialog::DoModal((CDialog *)local_b64);
      DAT_0045fc3c = 0;
    }
    break;
  case (CWnd)0x15:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c57c);
    if ((*(short *)(this + DAT_0046035c * 0x82 + 0x178) < 1) ||
       (2 < *(short *)(this + DAT_0046035c * 0x82 + 0x178))) {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c598);
      AfxMessageBox(s_JOB_MAX_MIN_is_NG__>_not_read_ma_0045c5c4,0,0);
    }
    else {
      local_a80 = (ushort)(byte)this[DAT_0046035c * 0x82 + 0x193];
      if ((byte)this[DAT_0046035c * 0x82 + 0x193] == 0) {
        CString::Format((CString *)0x0,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        pcVar6 = s_Check_DasEdit_data__0045c630;
        pCVar4 = (CString *)operator+(local_1948,(char *)local_ab8);
        CString::operator=(local_ab8,pCVar4);
        CString::~CString(local_1948);
        uVar9 = 0;
        uVar8 = 0;
        pcVar5 = (char *)FUN_00404940((undefined4 *)local_ab8);
        AfxMessageBox(pcVar5,uVar8,uVar9);
      }
      else {
        local_b6c = (CString *)0x0;
        while( true ) {
          if ((0x18 < (int)local_b6c) ||
             (local_ab4[(int)local_b6c] =
                   (ushort)(byte)(this + 0x17a)[(int)(local_b6c + DAT_0046035c * 0x82)],
             local_ab4[(int)local_b6c] == 0)) goto LAB_00432150;
          if ((&DAT_00460170)[(short)local_ab4[(int)local_b6c]] == '\0') break;
          uStackY_30 = 0x432129;
          CString::Format(local_b6c,(char *)local_ab8);
          LVar3 = FUN_00404940((undefined4 *)local_ab8);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
          local_b6c = local_b6c + 1;
        }
        CString::Format((CString *)(int)(short)local_ab4[(int)local_b6c],(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        pCVar4 = (CString *)operator+(local_194c,(char *)local_ab8);
        CString::operator=(local_ab8,pCVar4);
        CString::~CString(local_194c);
        uVar9 = 0;
        uVar8 = 0;
        pcVar5 = (char *)FUN_00404940((undefined4 *)local_ab8);
        AfxMessageBox(pcVar5,uVar8,uVar9);
LAB_00432150:
        local_a7c = *(short *)(&DAT_004601d8 + (short)local_ab4[0] * 2);
        local_b68 = *(short *)(&DAT_004601d8 + (short)local_ab4[0] * 2);
        uVar8 = 0;
        uVar9 = 0;
        local_b6c = (CString *)0x1;
        while( true ) {
          sVar7 = (short)uVar9;
          sVar1 = (short)uVar8;
          if ((0x18 < (int)local_b6c) || (local_ab4[(int)local_b6c] == 0)) break;
          if (local_a7c < *(short *)(&DAT_004601d8 + (short)local_ab4[(int)local_b6c] * 2)) {
            local_a7c = *(short *)(&DAT_004601d8 + (short)local_ab4[(int)local_b6c] * 2);
            uVar8 = (uint)local_b6c & 0xffff;
          }
          if (*(short *)(&DAT_004601d8 + (short)local_ab4[(int)local_b6c] * 2) < local_b68) {
            local_b68 = *(short *)(&DAT_004601d8 + (short)local_ab4[(int)local_b6c] * 2);
            uVar9 = (uint)local_b6c & 0xffff;
          }
          local_b6c = (CString *)((int)local_b6c + 1);
        }
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c698);
        uStackY_30 = 0x43229c;
        CString::Format((CString *)(int)(short)local_ab4[sVar1],(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        CString::Format((CString *)(int)sVar7,(char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
        if (*(short *)(this + DAT_0046035c * 0x82 + 0x178) == 1) {
          *(short *)(&DAT_004601d8 + (short)local_a80 * 2) = local_a7c;
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c6e4);
        }
        else {
          *(short *)(&DAT_004601d8 + (short)local_a80 * 2) = local_b68;
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45c704);
        }
        (&DAT_00460170)[(short)local_a80] = 1;
        CString::Format((CString *)(int)*(short *)(&DAT_004601d8 + (short)local_a80 * 2),
                        (char *)local_ab8);
        LVar3 = FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar3);
      }
    }
    break;
  case (CWnd)0x16:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45caf0);
    if (*(short *)(this + DAT_0046035c * 0x82 + 0x178) != -1) {
      local_b78 = CEcsMonitor::WriteReg
                            (g_pEcs,(int)*(short *)(this + DAT_0046035c * 0x82 + 0x178),1,1);
    }
    if (*(short *)(this + DAT_0046035c * 0x82 + 0x17a) != -1) {
      *(undefined2 *)(this + 0x13e) = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x17a);
      *(undefined2 *)(this + 0x138) = 1;
    }
    if (*(short *)(this + DAT_0046035c * 0x82 + 0x17c) != -1) {
      *(undefined2 *)(this + 0x140) = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x17c);
      *(undefined2 *)(this + 0x13a) = 1;
    }
    if (*(short *)(this + DAT_0046035c * 0x82 + 0x17e) != -1) {
      *(undefined2 *)(this + 0x142) = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x17e);
      *(undefined2 *)(this + 0x13c) = 1;
    }
    break;
  case (CWnd)0x17:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45cb0c);
    DAT_004600fc = 1;
    CWnd::ShowWindow(*(CWnd **)(this + 0x128),5);
    CWnd::MoveWindow(g_pStepDlg,0,100,0x280,0x1e0,1);
    DAT_0045bab4 = (ushort)(byte)this[DAT_0046035c * 0x82 + 0x178];
    DAT_0045bab6 = (ushort)(byte)this[DAT_0046035c * 0x82 + 0x179];
    DAT_0046050c = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x194);
    CDcnvPointDlg::DrawGrid(*(int *)(this + 0x128));
    DAT_00460510 = 0;
    DAT_0046050e = 0;
    CDcnvPointDlg::MarkPoint(*(CDcnvPointDlg **)(this + 0x128),0,0);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 0xf;
        local_b6c = (CString *)((int)local_b6c + 1)) {
      *(CWnd *)(&DAT_004604fc + (int)local_b6c) = this[(int)local_b6c + DAT_0046035c * 0x82 + 0x17a]
      ;
    }
    break;
  case (CWnd)0x18:
    CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45cb28);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 0xb;
        local_b6c = (CString *)((int)local_b6c + 1)) {
      asStackY_1940[(int)local_b6c] =
           *(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
      asStackY_1914[(int)local_b6c] =
           *(short *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x18e);
      aCStackY_1924[(int)local_b6c] = this[(int)local_b6c + DAT_0046035c * 0x82 + 0x1a4];
    }
    for (local_b6c = (CString *)0x0; ((int)local_b6c < 0xb && (asStackY_1940[(int)local_b6c] != 0));
        local_b6c = (CString *)((int)local_b6c + 1)) {
      for (local_b74 = 0;
          ((int)local_b74 < 0x100 && ((byte)aCStackY_1924[(int)local_b6c] != local_b74));
          local_b74 = local_b74 + 1) {
        local_b78 = CEcsMonitor::WriteReg
                              (g_pEcs,(int)asStackY_1940[(int)local_b6c] + local_b74,
                               (int)asStackY_1914[(int)local_b6c],1);
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)asStackY_1940[(int)local_b6c] + local_b74);
        CString::Format(this_06,(char *)local_ab8);
        pcVar6 = (char *)FUN_00404940((undefined4 *)local_ab8);
        CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,(LPARAM)pcVar6);
      }
    }
    break;
  case (CWnd)0x19:
    if (DAT_004600fc == 1) {
      DAT_00460510 = (ushort)(byte)this[DAT_0046035c * 0x82 + 0x178];
      DAT_0046050e = (ushort)(byte)this[DAT_0046035c * 0x82 + 0x179];
      CDcnvPointDlg::MarkPoint(*(CDcnvPointDlg **)(this + 0x128),DAT_00460510,DAT_0046050e);
      for (local_b6c = (CString *)0x0; (int)local_b6c < 5;
          local_b6c = (CString *)((int)local_b6c + 1)) {
        *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
             (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18a];
        *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
             (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 399];
      }
      _DAT_00460358 = 0;
      for (local_b6c = (CString *)0x0; (int)local_b6c < 8;
          local_b6c = (CString *)((int)local_b6c + 1)) {
        *(undefined2 *)(&DAT_00460324 + (int)local_b6c * 2) =
             *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x17a);
      }
      _DAT_0046032c = 0;
      for (local_b6c = (CString *)0x0; (int)local_b6c < 5;
          local_b6c = (CString *)((int)local_b6c + 1)) {
        *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
             *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x194);
      }
      ShowButtons(this);
      SetupSliders(0);
      ShowMessages((int)this);
    }
    else {
      CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45cb64);
      AfxMessageBox(s_Dcnv_Condtion__JOB__is_not_set___0045cb88,0,0);
      for (local_b6c = (CString *)0x0; (int)local_b6c < 2;
          local_b6c = (CString *)((int)local_b6c + 1)) {
        *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
             (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18a];
        *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
             (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 399];
      }
      ShowButtons(this);
    }
    break;
  case (CWnd)0x1b:
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460324 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x192);
      *(undefined2 *)(&DAT_00460314 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x1a2);
      *(undefined2 *)(&DAT_00460304 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x1b2);
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowButtons(this);
    SetupSliders(1);
    ShowMessages((int)this);
    ShowReadback();
    break;
  case (CWnd)0x1c:
    *(undefined2 *)(this + 0x84ac) = 1;
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 6; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      (&DAT_004602f0)[(int)local_b6c] =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x192);
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowMessages((int)this);
    ShowButtons(this);
    ShowProductInfo((int)this);
    break;
  case (CWnd)0x1d:
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460324 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x192);
      *(undefined2 *)(&DAT_00460314 + (int)local_b6c * 2) = 0xffff;
      *(undefined2 *)(&DAT_00460304 + (int)local_b6c * 2) = 0xffff;
    }
    _DAT_00460314 = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x1a4);
    _DAT_00460316 = *(undefined2 *)(this + DAT_0046035c * 0x82 + 0x1a6);
    _DAT_00460304 = 300;
    _DAT_00460306 = 300;
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowButtons(this);
    SetupSliders(0);
    ShowMessages((int)this);
    CWnd::SetWindowTextA(*(CWnd **)(this + 0xf0),&DAT_00460514);
    CWnd::ShowWindow(*(CWnd **)(this + 0xf0),5);
    ShowReadback();
    CWnd::SetWindowTextA(*(CWnd **)(this + 0x110),s_Result_0045bdc8);
    CWnd::ShowWindow(*(CWnd **)(this + 0x110),5);
    break;
  case (CWnd)0x1e:
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    JobPolaritySweep();
    ShowButtons(this);
    ShowMessages((int)this);
    break;
  case (CWnd)0x1f:
    JobPolarityShow((int)this);
    for (local_b6c = (CString *)0x0; (int)local_b6c < 5; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(ushort *)(&DAT_00460350 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x188];
      *(ushort *)(&DAT_00460344 + (int)local_b6c * 2) =
           (ushort)(byte)this[(int)local_b6c + DAT_0046035c * 0x82 + 0x18d];
    }
    for (local_b6c = (CString *)0x0; (int)local_b6c < 8; local_b6c = (CString *)((int)local_b6c + 1)
        ) {
      *(undefined2 *)(&DAT_00460334 + (int)local_b6c * 2) =
           *(undefined2 *)(this + (int)local_b6c * 2 + DAT_0046035c * 0x82 + 0x178);
    }
    ShowButtons(this);
    ShowMessages((int)this);
  }
  CGlobals::~CGlobals(local_ac4);
  CSgCtrl::~CSgCtrl(&local_b70);
  CManualSgDlg::~CManualSgDlg((CDialog *)local_b64);
  CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a78);
  CFactPresetDlg::~CFactPresetDlg((CDialog *)local_18fc);
  CFailureDlg::~CFailureDlg((CDialog *)local_c98);
  CString::~CString(local_ab8);
  ExceptionList = pcVar6;
  return;
}

