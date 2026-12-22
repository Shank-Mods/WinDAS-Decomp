// Catch@00421c9f @ 00421c9f  block .text  size 194

undefined * Catch_00421c9f(void)

{
  undefined4 uVar1;
  char *pcVar2;
  int unaff_EBP;
  uint uVar3;
  uint uVar4;
  
  *(undefined4 *)(unaff_EBP + -0x230) = *(undefined4 *)(unaff_EBP + -0x24c);
  CString::operator=((CString *)(unaff_EBP + -0x14),s_FILE_OPEN_ERR__0045ad4c);
  uVar1 = operator+((CString *)(unaff_EBP + -0x25c),(CString *)(unaff_EBP + -0x14));
  *(undefined4 *)(unaff_EBP + -0x28c) = uVar1;
  *(undefined4 *)(unaff_EBP + -0x290) = *(undefined4 *)(unaff_EBP + -0x28c);
  *(undefined1 *)(unaff_EBP + -4) = 8;
  uVar1 = operator+((CString *)(unaff_EBP + -0x260),*(char **)(unaff_EBP + -0x290));
  *(undefined4 *)(unaff_EBP + -0x294) = uVar1;
  *(undefined4 *)(unaff_EBP + -0x298) = *(undefined4 *)(unaff_EBP + -0x294);
  *(undefined1 *)(unaff_EBP + -4) = 9;
  CString::operator=((CString *)(unaff_EBP + -0x14),*(CString **)(unaff_EBP + -0x298));
  *(undefined1 *)(unaff_EBP + -4) = 8;
  CString::~CString((CString *)(unaff_EBP + -0x260));
  *(undefined1 *)(unaff_EBP + -4) = 7;
  CString::~CString((CString *)(unaff_EBP + -0x25c));
  uVar4 = 0;
  uVar3 = 0;
  pcVar2 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x14));
  AfxMessageBox(pcVar2,uVar3,uVar4);
  *(undefined2 *)(unaff_EBP + -0x264) = 0;
  return &DAT_00421d61;
}

