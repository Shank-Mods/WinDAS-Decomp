// Compare @ 00406dc0  block .text  size 31

/* NAMES.md: CString::Compare  [sure] */

void __thiscall CString::Compare(CString *this,uchar *param_1)

{
  _tcscmp(*(uchar **)this,param_1);
  return;
}

