// Catch@004058f7 @ 004058f7  block .text  size 107

undefined * Catch_004058f7(void)

{
  char *pcVar1;
  int unaff_EBP;
  uint uVar2;
  uint uVar3;
  
  *(undefined4 *)(unaff_EBP + -0x250) = *(undefined4 *)(*(int *)(unaff_EBP + -0x238) + 8);
  if (*(int *)(unaff_EBP + -0x250) == 2) {
    CString::operator=((CString *)(unaff_EBP + -0x220),s_COMTYPE_File_Not_Found__00459554);
  }
  else {
    CString::operator=((CString *)(unaff_EBP + -0x220),s_COMTYPE_File_Read_Err__0045956c);
  }
  uVar3 = 0;
  uVar2 = 0;
  pcVar1 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x220));
  AfxMessageBox(pcVar1,uVar2,uVar3);
  CException::Delete(*(CException **)(unaff_EBP + -0x238));
  *(undefined2 *)(unaff_EBP + -0x240) = 0xffff;
  return &DAT_00405962;
}

