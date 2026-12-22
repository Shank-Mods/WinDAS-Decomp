// Catch@0042220b @ 0042220b  block .text  size 185

undefined * Catch_0042220b(void)

{
  undefined4 uVar1;
  char *pcVar2;
  int unaff_EBP;
  uint uVar3;
  uint uVar4;
  
  *(undefined4 *)(unaff_EBP + -0x334) = *(undefined4 *)(unaff_EBP + -0x350);
  CString::operator=((CString *)(unaff_EBP + -0x14),s_FILE_OPEN_ERR__0045ad74);
  uVar1 = operator+((CString *)(unaff_EBP + -0x364),(CString *)(unaff_EBP + -0x14));
  *(undefined4 *)(unaff_EBP + -0x3a8) = uVar1;
  *(undefined4 *)(unaff_EBP + -0x3ac) = *(undefined4 *)(unaff_EBP + -0x3a8);
  *(undefined1 *)(unaff_EBP + -4) = 10;
  uVar1 = operator+((CString *)(unaff_EBP + -0x368),*(char **)(unaff_EBP + -0x3ac));
  *(undefined4 *)(unaff_EBP + -0x3b0) = uVar1;
  *(undefined4 *)(unaff_EBP + -0x3b4) = *(undefined4 *)(unaff_EBP + -0x3b0);
  *(undefined1 *)(unaff_EBP + -4) = 0xb;
  CString::operator=((CString *)(unaff_EBP + -0x14),*(CString **)(unaff_EBP + -0x3b4));
  *(undefined1 *)(unaff_EBP + -4) = 10;
  CString::~CString((CString *)(unaff_EBP + -0x368));
  *(undefined1 *)(unaff_EBP + -4) = 9;
  CString::~CString((CString *)(unaff_EBP + -0x364));
  uVar4 = 0;
  uVar3 = 0;
  pcVar2 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x14));
  AfxMessageBox(pcVar2,uVar3,uVar4);
  return FUN_004222c4;
}

