// RunSelectedProcedure @ 0042b8f2  block .text  size 6309

/* NAMES.md: CProcSelDlg::RunSelectedProcedure  [likely] */

void CProcSelDlg::RunSelectedProcedure(void)

{
  undefined4 uVar1;
  bool bVar2;
  CString *pCVar3;
  char *pcVar4;
  void *pvVar5;
  int iVar6;
  LPARAM LVar7;
  CWnd *this;
  CString *this_00;
  CString *this_01;
  CString local_8630 [4];
  CString local_862c [4];
  uint local_8628;
  CString local_8624 [4];
  CString local_8620 [4];
  CString local_861c [4];
  CString local_8618 [4];
  CString local_8614 [4];
  uint local_8610;
  CString local_860c [4];
  CString local_8608 [4];
  CString local_8604 [4];
  CString local_8600 [4];
  CString local_85fc [4];
  CString local_85f8 [4];
  CString local_85f4 [4];
  CString local_85f0 [4];
  uint local_85ec;
  CString local_85e8 [4];
  CString local_85e4 [4];
  CString local_85e0 [4];
  CString local_85dc [4];
  CString local_85d8 [4];
  uint local_85d4;
  CString local_85d0 [4];
  CString local_85cc [4];
  CString local_85c8 [4];
  CString local_85c4 [4];
  CString local_85c0 [4];
  CString local_85bc [4];
  CString local_85b8 [4];
  CString local_85b4 [4];
  CString local_85b0 [4];
  CString local_85ac [4];
  CString local_85a8 [4];
  CString local_85a4 [4];
  CString local_85a0 [4];
  CString local_859c [4];
  CString local_8598 [4];
  CString local_8594 [4];
  CString local_8590 [4];
  short local_858c;
  short local_8588;
  CFile local_8584 [16];
  CString local_8574 [4];
  int local_8570;
  int local_856c;
  CString local_8568 [4];
  undefined4 local_8564 [2];
  CString *local_855c;
  CStepDlg local_8558 [33968];
  undefined1 local_a8 [12];
  CString local_9c [108];
  undefined4 uStackY_30;
  uint uVar8;
  uchar *puVar9;
  undefined1 uVar10;
  undefined4 local_10;
  undefined1 auStack_d [9];
  
  local_10 = ExceptionList;
  uVar1 = local_10;
  uVar10 = SUB41(ExceptionList,0);
  ExceptionList = (undefined1 *)((int)register0x00000010 + -0xd) + -3;
  FUN_00449db0(uVar10);
  CString::CString((CString *)&local_855c);
  CString::CString(local_8574);
  CString::CString(local_8568);
  CGlobals::CGlobals(local_8564);
  CFile::CFile(local_8584);
  CFileException::CFileException((CFileException *)(local_9c + 0x78),0,0xffffffff,(char *)0x0);
  local_8570 = 0;
  CStepDlg::CStepDlg(local_8558,this);
  local_8588 = CListBox::GetCurSel((int)(this + 0x60));
  local_856c = *(int *)(&DAT_0045ff20 + local_8588 * 4);
  local_10 = uVar1;
  if (local_856c == -1) {
    CStepDlg::~CStepDlg((CDialog *)local_8558);
    CFileException::~CFileException((undefined4 *)(local_9c + 0x78));
    CFile::~CFile(local_8584);
    CGlobals::~CGlobals(local_8564);
    CString::~CString(local_8568);
    CString::~CString(local_8574);
    CString::~CString((CString *)&local_855c);
  }
  else {
    CCmdTarget::BeginWaitCursor((CCmdTarget *)this);
    if (g_procMode == 1) {
      CString::Format((CString *)&local_855c,(char *)&local_855c);
      local_10 = &DAT_0045b74c;
      pCVar3 = (CString *)operator+(local_8590,&g_strPrcDir);
      pcVar4 = (char *)operator+(local_8594,pCVar3);
      pCVar3 = (CString *)operator+(local_8598,pcVar4);
      CString::operator=((CString *)&g_strPrcPath,pCVar3);
      CString::~CString(local_8598);
      CString::~CString(local_8594);
      CString::~CString(local_8590);
      CDialog::DoModal((CDialog *)local_8558);
      *(undefined4 *)(&DAT_0045ffac + local_856c * 4) = 1;
      CListBox::ResetContent((int)(this + 0x60));
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x7ed4); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) != 1) {
          CString::Format(g_mdlBlock + local_856c * 0x10 + 0x7ed8,(char *)&local_855c);
          local_10 = &DAT_0045b75c;
          pCVar3 = (CString *)operator+(local_859c,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_85a0,pCVar3);
          pCVar3 = (CString *)operator+(local_85a4,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_85a4);
          CString::~CString(local_85a0);
          CString::~CString(local_859c);
          pCVar3 = local_9c + 0x78;
          uVar8 = 0;
          pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
          iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
          if (iVar6 == 0) {
            CString::Format((CString *)(local_856c + 1),(char *)&local_855c);
            LVar7 = FUN_00404940(&local_855c);
            CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
          }
          else {
            CFile::Read(local_8584,local_a8,0x80);
            CString::Format(local_8568,(char *)local_8568);
            CFile::Close(local_8584);
            CString::Format(local_8574,(char *)local_8574);
            pCVar3 = (CString *)operator+(local_85a8,local_8574);
            CString::operator=((CString *)&local_855c,pCVar3);
            CString::~CString(local_85a8);
            LVar7 = FUN_00404940(&local_855c);
            CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
          }
          *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
          local_8570 = local_8570 + 1;
        }
      }
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x460048);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b7a0);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b7d0);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b800);
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x7ed4); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) == 1) {
          CString::Format(g_mdlBlock,(char *)&local_855c);
          local_10 = &DAT_0045b834;
          pCVar3 = (CString *)operator+(local_85ac,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_85b0,pCVar3);
          pCVar3 = (CString *)operator+(local_85b4,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_85b4);
          CString::~CString(local_85b0);
          CString::~CString(local_85ac);
          pCVar3 = local_9c + 0x78;
          uVar8 = 0;
          pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
          iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
          if (iVar6 != 0) {
            CFile::Read(local_8584,local_a8,0x80);
            CString::Format(local_9c,(char *)local_8568);
            CFile::Close(local_8584);
            CString::Format((CString *)(local_856c + 1),(char *)local_8574);
            pCVar3 = (CString *)operator+(local_85b8,local_8574);
            CString::operator=((CString *)&local_855c,pCVar3);
            CString::~CString(local_85b8);
            LVar7 = FUN_00404940(&local_855c);
            CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
          }
          *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
          local_8570 = local_8570 + 1;
        }
      }
      CListBox::SetCurSel((CListBox *)(this + 0x60),0);
    }
    else if (g_procMode == 2) {
      CString::Format(g_mdlBlock + local_856c * 0x10 + 0x80bc,(char *)&local_855c);
      local_10 = &DAT_0045b858;
      pCVar3 = (CString *)operator+(local_85bc,&g_strPrcDir);
      pcVar4 = (char *)operator+(local_85c0,pCVar3);
      pCVar3 = (CString *)operator+(local_85c4,pcVar4);
      CString::operator=((CString *)&g_strPrcPath,pCVar3);
      CString::~CString(local_85c4);
      CString::~CString(local_85c0);
      CString::~CString(local_85bc);
      CDialog::DoModal((CDialog *)local_8558);
      *(undefined4 *)(&DAT_0045ffac + local_856c * 4) = 1;
      CListBox::ResetContent((int)(this + 0x60));
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x80b8); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) != 1) {
          CString::Format(g_mdlBlock,(char *)&local_855c);
          local_10 = &DAT_0045b868;
          pCVar3 = (CString *)operator+(local_85c8,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_85cc,pCVar3);
          pCVar3 = (CString *)operator+(local_85d0,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_85d0);
          CString::~CString(local_85cc);
          CString::~CString(local_85c8);
          puVar9 = (uchar *)0x8;
          pvVar5 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_85d8);
          bVar2 = FUN_00406e00(pvVar5,puVar9);
          local_85d4 = CONCAT31(local_85d4._1_3_,bVar2);
          CString::~CString(local_85d8);
          if ((local_85d4 & 0xff) != 0) {
            pCVar3 = local_9c + 0x78;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
            if (iVar6 == 0) {
              uStackY_30 = 0x42c558;
              CString::Format((CString *)&local_855c,(char *)&local_855c);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            else {
              CFile::Read(local_8584,local_a8,0x80);
              CString::Format(this_00,(char *)local_8568);
              CFile::Close(local_8584);
              CString::Format(local_855c,(char *)local_8574);
              pCVar3 = (CString *)operator+(local_85dc,local_8574);
              CString::operator=((CString *)&local_855c,pCVar3);
              CString::~CString(local_85dc);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
            local_8570 = local_8570 + 1;
          }
        }
      }
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x46004c);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b8b8);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b8e8);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b918);
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x80b8); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) == 1) {
          CString::Format(g_mdlBlock + local_856c * 0x10 + 0x80bc,(char *)&local_855c);
          local_10 = &DAT_0045b94c;
          pCVar3 = (CString *)operator+(local_85e0,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_85e4,pCVar3);
          pCVar3 = (CString *)operator+(local_85e8,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_85e8);
          CString::~CString(local_85e4);
          CString::~CString(local_85e0);
          puVar9 = (uchar *)0x8;
          pvVar5 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_85f0);
          bVar2 = FUN_00406e00(pvVar5,puVar9);
          local_85ec = CONCAT31(local_85ec._1_3_,bVar2);
          CString::~CString(local_85f0);
          if ((local_85ec & 0xff) != 0) {
            pCVar3 = local_9c + 0x78;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
            if (iVar6 != 0) {
              CFile::Read(local_8584,local_a8,0x80);
              CString::Format(local_9c,(char *)local_8568);
              CFile::Close(local_8584);
              CString::Format((CString *)(local_856c + 1),(char *)local_8574);
              pCVar3 = (CString *)operator+(local_85f4,local_8574);
              CString::operator=((CString *)&local_855c,pCVar3);
              CString::~CString(local_85f4);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
            local_8570 = local_8570 + 1;
          }
        }
      }
      CListBox::SetCurSel((CListBox *)(this + 0x60),0);
    }
    else if (g_procMode == 3) {
      CString::Format(g_mdlBlock + local_856c * 0x10 + 0x80bc,(char *)&local_855c);
      local_10 = &DAT_0045b97c;
      pCVar3 = (CString *)operator+(local_85f8,&g_strPrcDir);
      pcVar4 = (char *)operator+(local_85fc,pCVar3);
      pCVar3 = (CString *)operator+(local_8600,pcVar4);
      CString::operator=((CString *)&g_strPrcPath,pCVar3);
      CString::~CString(local_8600);
      CString::~CString(local_85fc);
      CString::~CString(local_85f8);
      CDialog::DoModal((CDialog *)local_8558);
      *(undefined4 *)(&DAT_0045ffac + local_856c * 4) = 1;
      CListBox::ResetContent((int)(this + 0x60));
      local_858c = 1;
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x80b8); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) != 1) {
          CString::Format(g_mdlBlock,(char *)&local_855c);
          local_10 = &DAT_0045b98c;
          pCVar3 = (CString *)operator+(local_8604,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_8608,pCVar3);
          pCVar3 = (CString *)operator+(local_860c,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_860c);
          CString::~CString(local_8608);
          CString::~CString(local_8604);
          puVar9 = (uchar *)0x8;
          pvVar5 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_8614);
          bVar2 = operator(pvVar5,puVar9);
          local_8610 = CONCAT31(local_8610._1_3_,bVar2);
          CString::~CString(local_8614);
          if ((local_8610 & 0xff) != 0) {
            pCVar3 = local_9c + 0x78;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
            if (iVar6 == 0) {
              uStackY_30 = 0x42cd23;
              CString::Format((CString *)&local_855c,(char *)&local_855c);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            else {
              CFile::Read(local_8584,local_a8,0x80);
              CString::Format(this_01,(char *)local_8568);
              CFile::Close(local_8584);
              CString::Format(local_855c,(char *)local_8574);
              pCVar3 = (CString *)operator+(local_8618,local_8574);
              CString::operator=((CString *)&local_855c,pCVar3);
              CString::~CString(local_8618);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
            local_8570 = local_8570 + 1;
            break;
          }
        }
      }
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x460050);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45b9dc);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45ba0c);
      *(undefined4 *)(&DAT_0045ff20 + local_8570 * 4) = 0xffffffff;
      local_8570 = local_8570 + 1;
      CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,0x45ba38);
      for (local_856c = 0; local_856c < *(int *)(g_mdlBlock + 0x80b8); local_856c = local_856c + 1)
      {
        if (*(int *)(&DAT_0045ffac + local_856c * 4) == 1) {
          CString::Format(g_mdlBlock + local_856c * 0x10 + 0x80bc,(char *)&local_855c);
          local_10 = &DAT_0045ba6c;
          pCVar3 = (CString *)operator+(local_861c,&g_strPrcDir);
          pcVar4 = (char *)operator+(local_8620,pCVar3);
          pCVar3 = (CString *)operator+(local_8624,pcVar4);
          CString::operator=((CString *)&g_strPrcPath,pCVar3);
          CString::~CString(local_8624);
          CString::~CString(local_8620);
          CString::~CString(local_861c);
          puVar9 = (uchar *)0x8;
          pvVar5 = (void *)CString::Right((CString *)&g_strPrcPath,(int)local_862c);
          bVar2 = operator(pvVar5,puVar9);
          local_8628 = CONCAT31(local_8628._1_3_,bVar2);
          CString::~CString(local_862c);
          if ((local_8628 & 0xff) != 0) {
            pCVar3 = local_9c + 0x78;
            uVar8 = 0;
            pcVar4 = (char *)FUN_00404940(&g_strPrcPath);
            iVar6 = CFile::Open(local_8584,pcVar4,uVar8,(CFileException *)pCVar3);
            if (iVar6 != 0) {
              CFile::Read(local_8584,local_a8,0x80);
              CString::Format(local_9c,(char *)local_8568);
              CFile::Close(local_8584);
              CString::Format((CString *)(int)local_858c,(char *)local_8574);
              pCVar3 = (CString *)operator+(local_8630,local_8574);
              CString::operator=((CString *)&local_855c,pCVar3);
              CString::~CString(local_8630);
              LVar7 = FUN_00404940(&local_855c);
              CListBox::InsertString((CListBox *)(this + 0x60),0xffffffff,LVar7);
            }
            *(int *)(&DAT_0045ff20 + local_8570 * 4) = local_856c;
            local_8570 = local_8570 + 1;
            break;
          }
        }
      }
      CListBox::SetCurSel((CListBox *)(this + 0x60),0);
    }
    else {
      AfxMessageBox(s_PRC_index_is_not_selected___0045ba98,0,0);
    }
    CCmdTarget::EndWaitCursor((CCmdTarget *)this);
    CStepDlg::~CStepDlg((CDialog *)local_8558);
    CFileException::~CFileException((undefined4 *)(local_9c + 0x78));
    CFile::~CFile(local_8584);
    CGlobals::~CGlobals(local_8564);
    CString::~CString(local_8568);
    CString::~CString(local_8574);
    CString::~CString((CString *)&local_855c);
  }
  ExceptionList = (void *)local_10;
  return;
}

