// Catch@0041948c @ 0041948c  block .text  size 98

undefined * Catch_0041948c(void)

{
  char *pcVar1;
  int unaff_EBP;
  uint uVar2;
  uint uVar3;
  
  *(undefined4 *)(unaff_EBP + -0x240) = *(undefined4 *)(*(int *)(unaff_EBP + -0x234) + 8);
  if (*(int *)(unaff_EBP + -0x240) == 2) {
    CString::operator=((CString *)(unaff_EBP + -0x21c),s_HELP_File_Not_Found__00459fd0);
  }
  else {
    CString::operator=((CString *)(unaff_EBP + -0x21c),s_HELP_File_Read_Err__00459fe8);
  }
  uVar3 = 0;
  uVar2 = 0;
  pcVar1 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x21c));
  AfxMessageBox(pcVar1,uVar2,uVar3);
  CException::Delete(*(CException **)(unaff_EBP + -0x234));
  return &DAT_004194ee;
}

