// operator @ 00406da0  block .text  size 24

/* NAMES.md: operator  [sure] */

bool operator(void *param_1,uchar *param_2)

{
  int iVar1;
  
  iVar1 = CString::Compare(param_1,param_2);
  return (bool)('\x01' - (iVar1 != 0));
}

