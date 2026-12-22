// EndModalState @ 00406e60  block .text  size 26

/* NAMES.md: CWnd::EndModalState  [likely] */

void __fastcall CWnd::EndModalState(int param_1)

{
  EnableWindow(*(HWND *)(param_1 + 0x20),1);
  return;
}

