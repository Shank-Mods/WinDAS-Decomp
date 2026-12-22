// GetLength @ 00410b20  block .text  size 22

/* NAMES.md: CString::GetLength  [sure] */

undefined4 __fastcall CString::GetLength(int *param_1)

{
  int iVar1;
  
  iVar1 = GetData(param_1);
  return *(undefined4 *)(iVar1 + 4);
}

