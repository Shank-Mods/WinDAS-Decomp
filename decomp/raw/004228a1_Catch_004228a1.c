// Catch@004228a1 @ 004228a1  block .text  size 83

undefined * Catch_004228a1(void)

{
  char *pcVar1;
  int unaff_EBP;
  uint uVar2;
  uint uVar3;
  
  *(undefined4 *)(unaff_EBP + -0x44) = *(undefined4 *)(*(int *)(unaff_EBP + -0x30) + 8);
  if (*(int *)(unaff_EBP + -0x44) == 2) {
    CString::operator=((CString *)(unaff_EBP + -0x1c),s_MiconVer_File_Not_Found__0045ae10);
  }
  else {
    CString::operator=((CString *)(unaff_EBP + -0x1c),s_MiconVer_File_Write_Err__0045ae2c);
  }
  uVar3 = 0;
  uVar2 = 0;
  pcVar1 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x1c));
  AfxMessageBox(pcVar1,uVar2,uVar3);
  CException::Delete(*(CException **)(unaff_EBP + -0x30));
  *(undefined2 *)(unaff_EBP + -0x38) = 0xffff;
  return &DAT_004228f4;
}

