// FUN_00406d00 @ 00406d00  block .text  size 43

CDialog * __thiscall FUN_00406d00(void *this,uint param_1)

{
  CConfigDlg::~CConfigDlg(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

