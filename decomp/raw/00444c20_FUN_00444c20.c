// FUN_00444c20 @ 00444c20  block .text  size 43

CDialog * __thiscall FUN_00444c20(void *this,uint param_1)

{
  CAboutDlg::~CAboutDlg(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

