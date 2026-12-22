// MoveWindow @ 00438860  block .text  size 63

/* NAMES.md: CWnd::MoveWindow  [sure] */

void __thiscall CWnd::MoveWindow(CWnd *this,tagRECT *param_1,int param_2)

{
  CWnd::MoveWindow(this,param_1->left,param_1->top,param_1->right - param_1->left,
                   param_1->bottom - param_1->top,param_2);
  return;
}

