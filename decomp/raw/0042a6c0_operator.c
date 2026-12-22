// operator @ 0042a6c0  block .text  size 24

/* NAMES.md: operator  [sure] */

bool operator(uchar *param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = CString::Compare(param_2,param_1);
  return (bool)('\x01' - (iVar1 != 0));
}

