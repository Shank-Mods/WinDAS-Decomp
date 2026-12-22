// UpdateWindow @ 00444c50  block .text  size 24

/* NAMES.md: CWnd::UpdateWindow  [sure] */

void __fastcall CWnd::UpdateWindow(int param_1)

{
  ::UpdateWindow(*(HWND *)(param_1 + 0x20));
  return;
}

