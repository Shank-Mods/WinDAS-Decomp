// OnInitDialog @ 0042abbe  block .text  size 3380

/* NAMES.md: CProcSelDlg::OnInitDialog  [sure] */

undefined4 __fastcall CProcSelDlg::OnInitDialog(CDialog *param_1)

{
  bool bVar1;
  size_t sVar2;
  CString *pCVar3;
  char *pcVar4;
  LPARAM LVar5;
  void *pvVar6;
  int iVar7;
  CString *this;
  CString *this_00;
  CString *this_01;
  uint uVar8;
  CFileException *pCVar9;
  uchar *puVar10;
  uint uVar11;
  CString local_228 [4];
  CString local_224 [4];
  uint local_220;
  CString local_21c [4];
  CString local_218 [4];
  CString local_214 [4];
  CString local_210 [4];
  CString local_20c [4];
  uint local_208;
  CString local_204 [4];
  CString local_200 [4];
  CString local_1fc [4];
  CString local_1f8 [4];
  CString local_1f4 [4];
  CString local_1f0 [4];
  CString local_1ec [4];
  CString local_1e8 [4];
  CString local_1e4 [4];
  CString local_1e0 [4];
  short local_1dc;
  CFile local_1d8 [16];
  CString local_1c8 [4];
  CString local_1c4 [4];
  CString local_1c0 [4];
  int local_1bc;
  CString local_1b8 [4];
  undefined4 local_1b4 [2];
  CString *local_1ac;
  CHAR local_1a8 [256];
  undefined1 local_a8 [132];
  CFileException local_24 [20];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d143;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CString::CString((CString *)&local_1ac);
  local_8 = 0;
  CString::CString(local_1c8);
  local_8._0_1_ = 1;
  CString::CString(local_1b8);
  local_8._0_1_ = 2;
  CGlobals::CGlobals(local_1b4);
  local_8._0_1_ = 3;
  CFile::CFile(local_1d8);
  local_8._0_1_ = 4;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8._0_1_ = 5;
  CWnd::SetFont((CWnd *)(param_1 + 0x60),0x460040,1);
  CString::CString(local_1c4);
  local_8._0_1_ = 6;
  CString::CString(local_1c0);
  local_8._0_1_ = 7;
  GetModuleFileNameA((HMODULE)0x0,local_1a8,0xff);
  sVar2 = strlen(local_1a8);
  local_1dc = (short)sVar2;
  CString::operator=(local_1c4,local_1a8);
  pCVar3 = (CString *)CString::Left(local_1c4,(int)local_1e0);
  local_8._0_1_ = 8;
  CString::operator=(local_1c0,pCVar3);
  local_8._0_1_ = 7;
  CString::~CString(local_1e0);
  pcVar4 = (char *)operator+(local_1e4,(char *)local_1c0);
  local_8._0_1_ = 9;
  pCVar3 = (CString *)operator+(local_1e8,pcVar4);
  local_8._0_1_ = 10;
  CString::operator=((CString *)&g_strPrcDir,pCVar3);
  local_8._0_1_ = 9;
  CString::~CString(local_1e8);
  local_8._0_1_ = 7;
  CString::~CString(local_1e4);
  MonitorEnterService();
  if (g_bEcsLinkFailed == 0) {
    CListBox::ResetContent((int)(param_1 + 0x60));
    if (g_procMode == 1) {
      for (local_1bc = 0; local_1bc < *(int *)(g_mdlBlock + 0x7ed4); local_1bc = local_1bc + 1) {
        CString::Format((CString *)&local_1ac,(char *)&local_1ac);
        pCVar3 = (CString *)operator+(local_1ec,&g_strPrcDir);
        local_8._0_1_ = 0xb;
        pcVar4 = (char *)operator+(local_1f0,pCVar3);
        local_8._0_1_ = 0xc;
        pCVar3 = (CString *)operator+(local_1f4,pcVar4);
        local_8._0_1_ = 0xd;
        CString::operator=((CString *)&g_strPrcPath,pCVar3);
        local_8._0_1_ = 0xc;
        CString::~CString(local_1f4);
        local_8._0_1_ = 0xb;
        CString::~CString(local_1f0);
        local_8._0_1_ = 7;
        CString::~CString(local_1ec);
        pCVar9 = local_24;
        uVar8 = 0;
        pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
        iVar7 = CFile::Open(local_1d8,pcVar4,uVar8,pCVar9);
        if (iVar7 == 0) {
          CString::Format(g_strPrcPath,(char *)&local_1ac);
          uVar11 = 0;
          uVar8 = 0;
          pcVar4 = (char *)FUN_00404940(&local_1ac);
          AfxMessageBox(pcVar4,uVar8,uVar11);
          CString::Format((CString *)&local_1ac,(char *)&local_1ac);
          LVar5 = FUN_00404940(&local_1ac);
          CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
          *(undefined4 *)(&DAT_0045ffac + local_1bc * 4) = 0xffffffff;
        }
        else {
          CFile::Read(local_1d8,local_a8,0x80);
          CString::Format(this,(char *)local_1b8);
          CFile::Close(local_1d8);
          CString::Format(local_1ac,(char *)local_1c8);
          pCVar3 = (CString *)operator+(local_1f8,local_1c8);
          local_8._0_1_ = 0xe;
          CString::operator=((CString *)&local_1ac,pCVar3);
          local_8._0_1_ = 7;
          CString::~CString(local_1f8);
          LVar5 = FUN_00404940(&local_1ac);
          CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
          *(undefined4 *)(&DAT_0045ffac + local_1bc * 4) = 0;
        }
        *(int *)(&DAT_0045ff20 + local_1bc * 4) = local_1bc;
      }
      CListBox::SetCurSel((CListBox *)(param_1 + 0x60),0);
    }
    else if (g_procMode == 2) {
      if (*(int *)(g_mdlBlock + 0x80b8) == 0) {
        CString::operator=((CString *)&local_1ac,s___Touch_up_procedure_is_nothing___0045b5b4);
        LVar5 = FUN_00404940(&local_1ac);
        CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
      }
      else {
        local_1dc = -1;
        for (local_1bc = 0; local_1bc < *(int *)(g_mdlBlock + 0x80b8); local_1bc = local_1bc + 1) {
          CString::Format(g_mdlBlock,(char *)&local_1ac);
          pCVar3 = (CString *)operator+(local_1fc,&g_strPrcDir);
          local_8._0_1_ = 0xf;
          pcVar4 = (char *)operator+(local_200,pCVar3);
          local_8._0_1_ = 0x10;
          pCVar3 = (CString *)operator+(local_204,pcVar4);
          local_8._0_1_ = 0x11;
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          local_8._0_1_ = 0x10;
          CString::~CString(local_204);
          local_8._0_1_ = 0xf;
          CString::~CString(local_200);
          local_8._0_1_ = 7;
          CString::~CString(local_1fc);
          puVar10 = (uchar *)0x8;
          pvVar6 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_20c);
          local_8._0_1_ = 0x12;
          bVar1 = FUN_00406e00(pvVar6,puVar10);
          local_208 = CONCAT31(local_208._1_3_,bVar1);
          local_8._0_1_ = 7;
          CString::~CString(local_20c);
          if ((local_208 & 0xff) != 0) {
            local_1dc = local_1dc + 1;
            pCVar9 = local_24;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar7 = CFile::Open(local_1d8,pcVar4,uVar8,pCVar9);
            if (iVar7 == 0) {
              CString::Format(this_00,(char *)&local_1ac);
              uVar11 = 0;
              uVar8 = 0;
              pcVar4 = (char *)FUN_00404940(&local_1ac);
              AfxMessageBox(pcVar4,uVar8,uVar11);
              CString::Format((CString *)(local_1bc + 1),(char *)&local_1ac);
              LVar5 = FUN_00404940(&local_1ac);
              CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
              *(undefined4 *)(&DAT_0045ffac + local_1dc * 4) = 0xffffffff;
            }
            else {
              CFile::Read(local_1d8,local_a8,0x80);
              CString::Format(local_1b8,(char *)local_1b8);
              CFile::Close(local_1d8);
              CString::Format(local_1c8,(char *)local_1c8);
              pCVar3 = (CString *)operator+(local_210,local_1c8);
              local_8._0_1_ = 0x13;
              CString::operator=((CString *)&local_1ac,pCVar3);
              local_8._0_1_ = 7;
              CString::~CString(local_210);
              LVar5 = FUN_00404940(&local_1ac);
              CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
              *(undefined4 *)(&DAT_0045ffac + local_1dc * 4) = 0;
            }
            *(int *)(&DAT_0045ff20 + local_1dc * 4) = local_1bc;
          }
        }
        CListBox::SetCurSel((CListBox *)(param_1 + 0x60),0);
      }
    }
    else if (g_procMode == 3) {
      local_1dc = 0;
      if (*(int *)(g_mdlBlock + 0x80b8) == 0) {
        CString::operator=((CString *)&local_1ac,s___Touch_up_procedure_is_nothing___0045b670);
        LVar5 = FUN_00404940(&local_1ac);
        CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
      }
      else {
        for (local_1bc = 0; local_1bc < *(int *)(g_mdlBlock + 0x80b8); local_1bc = local_1bc + 1) {
          CString::Format((CString *)&local_1ac,(char *)&local_1ac);
          pCVar3 = (CString *)operator+(local_214,&g_strPrcDir);
          local_8._0_1_ = 0x14;
          pcVar4 = (char *)operator+(local_218,pCVar3);
          local_8._0_1_ = 0x15;
          pCVar3 = (CString *)operator+(local_21c,pcVar4);
          local_8._0_1_ = 0x16;
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          local_8._0_1_ = 0x15;
          CString::~CString(local_21c);
          local_8._0_1_ = 0x14;
          CString::~CString(local_218);
          local_8._0_1_ = 7;
          CString::~CString(local_214);
          puVar10 = (uchar *)0x8;
          pvVar6 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_224);
          local_8._0_1_ = 0x17;
          bVar1 = operator(pvVar6,puVar10);
          local_220 = CONCAT31(local_220._1_3_,bVar1);
          local_8._0_1_ = 7;
          CString::~CString(local_224);
          if ((local_220 & 0xff) != 0) {
            pCVar9 = local_24;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar7 = CFile::Open(local_1d8,pcVar4,uVar8,pCVar9);
            if (iVar7 == 0) {
              CString::Format(this_01,(char *)&local_1ac);
              uVar11 = 0;
              uVar8 = 0;
              pcVar4 = (char *)FUN_00404940(&local_1ac);
              AfxMessageBox(pcVar4,uVar8,uVar11);
              CString::Format((CString *)(local_1bc + 1),(char *)&local_1ac);
              LVar5 = FUN_00404940(&local_1ac);
              CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
              *(undefined4 *)(&DAT_0045ffac + local_1dc * 4) = 0xffffffff;
            }
            else {
              CFile::Read(local_1d8,local_a8,0x80);
              CString::Format(local_1b8,(char *)local_1b8);
              CFile::Close(local_1d8);
              CString::Format(local_1c8,(char *)local_1c8);
              pCVar3 = (CString *)operator+(local_228,local_1c8);
              local_8._0_1_ = 0x18;
              CString::operator=((CString *)&local_1ac,pCVar3);
              local_8._0_1_ = 7;
              CString::~CString(local_228);
              LVar5 = FUN_00404940(&local_1ac);
              CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar5);
              *(undefined4 *)(&DAT_0045ffac + local_1dc * 4) = 0;
            }
            *(int *)(&DAT_0045ff20 + local_1dc * 4) = local_1bc;
            break;
          }
        }
        CListBox::SetCurSel((CListBox *)(param_1 + 0x60),0);
      }
    }
    else {
      AfxMessageBox(s_PRC_index_is_not_selected___0045b72c,0,0);
    }
  }
  else {
    (**(code **)(*(int *)param_1 + 0xd0))();
  }
  local_8._0_1_ = 6;
  CString::~CString(local_1c0);
  local_8._0_1_ = 5;
  CString::~CString(local_1c4);
  local_8._0_1_ = 4;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8._0_1_ = 3;
  CFile::~CFile(local_1d8);
  local_8._0_1_ = 2;
  CGlobals::~CGlobals(local_1b4);
  local_8._0_1_ = 1;
  CString::~CString(local_1b8);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_1c8);
  local_8 = 0xffffffff;
  CString::~CString((CString *)&local_1ac);
  ExceptionList = local_10;
  return 1;
}

