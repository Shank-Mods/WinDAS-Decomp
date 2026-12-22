// FUN_00443d00 @ 00443d00  block .text  size 43

CDialog * __thiscall FUN_00443d00(void *this,uint param_1)

{
  CViewerDlg::~CViewerDlg(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

