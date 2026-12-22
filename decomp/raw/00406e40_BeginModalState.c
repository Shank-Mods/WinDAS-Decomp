// BeginModalState @ 00406e40  block .text  size 26

/* NAMES.md: CWnd::BeginModalState  [likely] */

void __fastcall CWnd::BeginModalState(int param_1)

{
  EnableWindow(*(HWND *)(param_1 + 0x20),0);
  return;
}

