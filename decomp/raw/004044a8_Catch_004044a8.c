// Catch@004044a8 @ 004044a8  block .text  size 107

undefined * Catch_004044a8(void)

{
  char *pcVar1;
  int unaff_EBP;
  uint uVar2;
  uint uVar3;
  
  *(undefined4 *)(unaff_EBP + -0x24c) = *(undefined4 *)(*(int *)(unaff_EBP + -0x234) + 8);
  if (*(int *)(unaff_EBP + -0x24c) == 2) {
    CString::operator=((CString *)(unaff_EBP + -0x218),s_CHASSIS_File_Not_Found__00459464);
  }
  else {
    CString::operator=((CString *)(unaff_EBP + -0x218),s_CHASSIS_File_Err__0045947c);
  }
  uVar3 = 0;
  uVar2 = 0;
  pcVar1 = (char *)FUN_00404940((undefined4 *)(unaff_EBP + -0x218));
  AfxMessageBox(pcVar1,uVar2,uVar3);
  CException::Delete(*(CException **)(unaff_EBP + -0x234));
  *(undefined2 *)(unaff_EBP + -0x23c) = 0xffff;
  return &DAT_00404513;
}

