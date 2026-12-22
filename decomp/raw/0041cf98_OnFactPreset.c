// OnFactPreset @ 0041cf98  block .text  size 421

/* NAMES.md: CMainFrame::OnFactPreset  [sure] */

void CMainFrame::OnFactPreset(void)

{
  void *pvVar1;
  char *_Str2;
  int iVar2;
  CWnd *this;
  short sVar3;
  CFactPresetDlg local_16d8 [96];
  undefined2 local_1678;
  CFactPresetSimpleDlg local_a74 [2644];
  undefined4 uStackY_20;
  undefined1 uVar4;
  undefined1 auStack_d [9];
  
  pvVar1 = ExceptionList;
  uVar4 = SUB41(ExceptionList,0);
  ExceptionList = auStack_d + -3;
  FUN_00449db0(uVar4);
  CSgCtrl::CSgCtrl((undefined4 *)(local_a74 + 0xa5c));
  if (0 < *(short *)(this + 200)) {
    for (sVar3 = 0; sVar3 < *(short *)(this + 200); sVar3 = sVar3 + 1) {
      if (*(short *)(*(int *)(this + 0xc0) + sVar3 * 0x96) == 0x15) {
        _Str2 = (char *)FUN_00404940(&g_strModelName);
        iVar2 = strcmp((char *)(*(int *)(this + 0xc0) + 2 + (short)_Str2 * 0x96),_Str2);
        sVar3 = (short)_Str2;
        if (iVar2 == 0) {
          uStackY_20 = 0x41d08c;
          CWnd::MessageBoxA(this,(char *)(*(int *)(this + 0xc0) + 0x16),(char *)0x0,0);
          CSgCtrl::~CSgCtrl((undefined4 *)(local_a74 + 0xa5c));
          ExceptionList = pvVar1;
          return;
        }
      }
    }
  }
  sVar3 = CSgCtrl::GetSgType();
  if (sVar3 == 9) {
    CFactPresetSimpleDlg::CFactPresetSimpleDlg(local_a74,this);
    CDialog::DoModal((CDialog *)local_a74);
    CFactPresetSimpleDlg::~CFactPresetSimpleDlg((CDialog *)local_a74);
  }
  else {
    CFactPresetDlg::CFactPresetDlg(local_16d8,this);
    local_1678 = 0;
    CDialog::DoModal((CDialog *)local_16d8);
    CFactPresetDlg::~CFactPresetDlg((CDialog *)local_16d8);
  }
  CSgCtrl::~CSgCtrl((undefined4 *)(local_a74 + 0xa5c));
  ExceptionList = pvVar1;
  return;
}

