// JobMath @ 00435ddf  block .text  size 3655

/* NAMES.md: CStepDlg::JobMath  [sure] */

void __thiscall CStepDlg::JobMath(CStepDlg *this,char *param_1)

{
  short sVar1;
  bool bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  LPARAM LVar7;
  int iVar8;
  undefined4 *puVar9;
  char *pcVar10;
  void *pvVar11;
  CString *extraout_ECX;
  CString *pCVar12;
  size_t sVar13;
  undefined4 uVar14;
  CString local_494 [4];
  CString local_490 [4];
  uint local_48c;
  CString local_488 [4];
  CString local_484 [4];
  CString local_480 [4];
  CString local_47c [4];
  CString local_478 [4];
  char local_474 [12];
  char local_468 [4];
  CString local_464 [120];
  CString local_3ec [4];
  short asStack_3e8 [2];
  CString local_3e4 [4];
  float local_3e0 [57];
  short local_2fc [2];
  undefined1 local_2f8 [400];
  CString local_168 [4];
  short local_164;
  short local_160;
  char local_15c;
  char local_15b [11];
  CString local_150 [4];
  CString local_14c [6];
  CString aCStack_146 [8];
  undefined2 local_13e;
  short local_5c;
  size_t local_58;
  short local_54;
  short local_50;
  char local_4c [60];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d859;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00449ddf(local_3ec,8,0x1e,Token::Token);
  local_8 = 0;
  CString::CString(local_150,&DAT_00460518);
  local_8._0_1_ = 1;
  CString::CString(local_478,&DAT_0046051c);
  local_8._0_1_ = 2;
  FUN_00449ddf(local_14c,8,0x1e,Token::Token);
  local_8._0_1_ = 3;
  FUN_00449ddf(local_464,4,0x1e,CString::CString);
  local_8._0_1_ = 4;
  CString::CString(local_168);
  local_8 = CONCAT31(local_8._1_3_,5);
  strcpy(local_4c,param_1);
  pCVar12 = extraout_ECX;
  for (local_160 = 0; local_160 < 0x1e; local_160 = local_160 + 1) {
    pCVar12 = (CString *)(int)local_160;
    asStack_3e8[(int)pCVar12 * 4] = 0;
  }
  CString::Format(pCVar12,(char *)local_168);
  LVar7 = FUN_00404940((undefined4 *)local_168);
  CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar7);
  local_54 = 1;
  local_58 = strlen(local_4c);
  for (local_160 = 0; (int)local_160 < (int)local_58; local_160 = local_160 + 1) {
    iVar8 = isalnum((int)local_4c[local_160]);
    if ((iVar8 == 0) && (local_4c[local_160] != '_')) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      iVar8 = isalpha((int)local_4c[local_160]);
      if ((iVar8 == 0) && (local_4c[local_160] != '_')) {
        iVar8 = isdigit((int)local_4c[local_160]);
        if (iVar8 != 0) {
          if (asStack_3e8[local_54 * 4] == 0) {
            asStack_3e8[local_54 * 4] = 3;
          }
          pCVar12 = (CString *)operator+(local_480,(char)local_150);
          local_8._0_1_ = 7;
          CString::operator=(local_150,pCVar12);
          local_8 = CONCAT31(local_8._1_3_,5);
          CString::~CString(local_480);
        }
      }
      else {
        asStack_3e8[local_54 * 4] = 1;
        pCVar12 = (CString *)operator+(local_47c,(char)local_150);
        local_8._0_1_ = 6;
        CString::operator=(local_150,pCVar12);
        local_8 = CONCAT31(local_8._1_3_,5);
        CString::~CString(local_47c);
      }
    }
    else {
      switch(local_4c[local_160]) {
      case '&':
      case '(':
      case ')':
      case '*':
      case '+':
      case '-':
      case '/':
        bVar2 = FUN_00438800(&DAT_00460520,local_150);
        if (bVar2) {
          CString::operator=(local_3ec + local_54 * 8,local_150);
          CString::operator=(local_3e4 + local_54 * 8,local_4c[local_160]);
          *(undefined2 *)(local_3e0 + local_54 * 2) = 2;
          CString::operator=(local_150,&DAT_00460524);
          local_54 = local_54 + 2;
        }
        else {
          CString::operator=(local_3ec + local_54 * 8,local_4c[local_160]);
          asStack_3e8[local_54 * 4] = 2;
          CString::operator=(local_150,&DAT_00460528);
          local_54 = local_54 + 1;
        }
        break;
      case '=':
        CString::operator=(local_478,local_150);
        CString::operator=(local_150,&DAT_0046052c);
      }
    }
  }
  bVar2 = FUN_00438800(&DAT_00460530,local_150);
  if (bVar2) {
    CString::operator=(local_3ec + local_54 * 8,local_150);
  }
  else {
    local_54 = local_54 + -1;
  }
  local_160 = 1;
  do {
    if (local_54 < local_160) {
      for (local_160 = 1; local_160 <= local_54; local_160 = local_160 + 1) {
        if ((asStack_3e8[local_160 * 4] == 1) &&
           (cVar3 = CString::GetAt(local_3ec + local_160 * 8,0), cVar3 == 'V')) {
          pcVar10 = (char *)FUN_00404940((undefined4 *)(local_3ec + local_160 * 8));
          strcpy(&local_15c,pcVar10);
          iVar8 = atoi(local_15b);
          local_2fc[0] = (short)iVar8;
          if ((0 < local_2fc[0]) && (local_2fc[0] < 0x65)) {
            if ((&DAT_00460170)[local_2fc[0]] == '\0') {
              CString::Format((CString *)(int)local_160,(char *)(local_3ec + local_160 * 8));
              CString::Format(local_168,(char *)local_168);
              LVar7 = FUN_00404940((undefined4 *)local_168);
              CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar7);
            }
            else {
              CString::Format((CString *)(int)local_160,(char *)(local_3ec + local_160 * 8));
              CString::Format((CString *)(int)*(short *)(&DAT_004601d8 + local_2fc[0] * 2),
                              (char *)local_168);
              LVar7 = FUN_00404940((undefined4 *)local_168);
              CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar7);
            }
          }
        }
      }
      local_5c = 1;
      local_50 = 1;
      CString::operator=(aCStack_146 + 2,s_BOTTOM_0045cdd4);
      local_13e = 0;
      for (local_160 = 1; local_160 <= local_54; local_160 = local_160 + 1) {
        sVar13 = 1;
        puVar9 = (undefined4 *)CString::Mid(local_3ec + local_160 * 8,(int)local_488,0);
        local_8._0_1_ = 9;
        pcVar10 = (char *)FUN_00404940(puVar9);
        strncpy(local_468,pcVar10,sVar13);
        local_8 = CONCAT31(local_8._1_3_,5);
        CString::~CString(local_488);
        local_468[1] = 0;
        if (local_468[0] == '(') {
          local_5c = local_5c + 1;
          CString::operator=(local_14c + local_5c * 8,local_3ec + local_160 * 8);
          *(short *)(local_14c + local_5c * 8 + 6) = asStack_3e8[local_160 * 4 + 1];
        }
        else if (local_468[0] == ')') {
          do {
            CString::operator=(local_464 + local_50 * 4,local_14c + local_5c * 8);
            local_50 = local_50 + 1;
            local_5c = local_5c + -1;
            pvVar11 = (void *)CString::Mid(local_14c + local_5c * 8,(int)local_490,0);
            local_8._0_1_ = 10;
            bVar2 = FUN_00438800(&DAT_0045cddc,pvVar11);
            local_48c = CONCAT31(local_48c._1_3_,bVar2);
            local_8 = CONCAT31(local_8._1_3_,5);
            CString::~CString(local_490);
          } while ((local_48c & 0xff) != 0);
          local_5c = local_5c + -1;
        }
        else {
          while ((local_5c != 1 &&
                 (asStack_3e8[local_160 * 4 + 1] <= *(short *)(local_14c + local_5c * 8 + 6)))) {
            CString::operator=(local_464 + local_50 * 4,local_14c + local_5c * 8);
            local_50 = local_50 + 1;
            local_5c = local_5c + -1;
          }
          local_5c = local_5c + 1;
          CString::operator=(local_14c + local_5c * 8,local_3ec + local_160 * 8);
          *(short *)(local_14c + local_5c * 8 + 6) = asStack_3e8[local_160 * 4 + 1];
        }
      }
      for (; local_5c != 1; local_5c = local_5c + -1) {
        CString::operator=(local_464 + local_50 * 4,local_14c + local_5c * 8);
        local_50 = local_50 + 1;
      }
      local_164 = 1;
      for (local_160 = 1; local_160 <= local_54; local_160 = local_160 + 1) {
        uVar14 = 1;
        sVar13 = 1;
        puVar9 = (undefined4 *)CString::Mid(local_464 + local_160 * 4,(int)local_494,0);
        local_8._0_1_ = 0xb;
        pcVar10 = (char *)FUN_00404940(puVar9);
        strncpy(local_468,pcVar10,sVar13);
        local_8 = CONCAT31(local_8._1_3_,5);
        CString::~CString(local_494);
        local_468[1] = 0;
        switch(local_468[0]) {
        case '&':
          uVar4 = ftol(uVar14);
          uVar5 = ftol();
          local_3e0[local_164 + 0x38] = (float)(int)(short)(uVar4 & uVar5);
          local_164 = local_164 + -1;
          break;
        default:
          pcVar10 = (char *)FUN_00404940((undefined4 *)(local_464 + local_160 * 4));
          strcpy(local_474,pcVar10);
          sscanf(local_474,&DAT_0045cde0,local_2f8 + local_164 * 4);
          local_164 = local_164 + 1;
          break;
        case '*':
          local_3e0[local_164 + 0x38] =
               local_3e0[local_164 + 0x38] * *(float *)(local_2fc + local_164 * 2);
          local_164 = local_164 + -1;
          break;
        case '+':
          local_3e0[local_164 + 0x38] =
               local_3e0[local_164 + 0x38] + *(float *)(local_2fc + local_164 * 2);
          local_164 = local_164 + -1;
          break;
        case '-':
          local_3e0[local_164 + 0x38] =
               local_3e0[local_164 + 0x38] - *(float *)(local_2fc + local_164 * 2);
          local_164 = local_164 + -1;
          break;
        case '/':
          local_3e0[local_164 + 0x38] =
               local_3e0[local_164 + 0x38] / *(float *)(local_2fc + local_164 * 2);
          local_164 = local_164 + -1;
        }
      }
      cVar3 = CString::GetAt(local_478,0);
      if (cVar3 == 'V') {
        pcVar10 = (char *)FUN_00404940((undefined4 *)local_478);
        strcpy(&local_15c,pcVar10);
        iVar8 = atoi(local_15b);
        local_2fc[0] = (short)iVar8;
        if ((0 < local_2fc[0]) && (local_2fc[0] < 100)) {
          uVar6 = ftol();
          *(undefined2 *)(&DAT_004601d8 + local_2fc[0] * 2) = uVar6;
          (&DAT_00460170)[local_2fc[0]] = 1;
          CString::Format((CString *)(int)*(short *)(&DAT_004601d8 + local_2fc[0] * 2),
                          (char *)local_168);
          LVar7 = FUN_00404940((undefined4 *)local_168);
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,LVar7);
        }
      }
      local_8._0_1_ = 4;
      CString::~CString(local_168);
      local_8._0_1_ = 3;
      FUN_00449cb2(local_464,4,0x1e,CString::~CString);
      local_8._0_1_ = 2;
      FUN_00449cb2(local_14c,8,0x1e,Token::~Token);
      local_8._0_1_ = 1;
      CString::~CString(local_478);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_150);
      local_8 = 0xffffffff;
      FUN_00449cb2(local_3ec,8,0x1e,Token::~Token);
      ExceptionList = local_10;
      return;
    }
    sVar1 = asStack_3e8[local_160 * 4];
    if (sVar1 == 1) {
LAB_004362a0:
      asStack_3e8[local_160 * 4 + 1] = 5;
    }
    else if (sVar1 == 2) {
      sVar13 = 1;
      puVar9 = (undefined4 *)CString::Mid(local_3ec + local_160 * 8,(int)local_484,0);
      local_8._0_1_ = 8;
      pcVar10 = (char *)FUN_00404940(puVar9);
      strncpy(local_468,pcVar10,sVar13);
      local_8 = CONCAT31(local_8._1_3_,5);
      CString::~CString(local_484);
      local_468[1] = 0;
      switch(local_468[0]) {
      case '&':
      case '+':
      case '-':
        asStack_3e8[local_160 * 4 + 1] = 2;
        break;
      case '(':
        asStack_3e8[local_160 * 4 + 1] = 1;
        break;
      case ')':
        asStack_3e8[local_160 * 4 + 1] = 5;
        break;
      case '*':
      case '/':
        asStack_3e8[local_160 * 4 + 1] = 3;
        break;
      case '^':
        asStack_3e8[local_160 * 4 + 1] = 4;
      }
    }
    else if (sVar1 == 3) goto LAB_004362a0;
    local_160 = local_160 + 1;
  } while( true );
}

