// WaitSgSettle @ 00405026  block .text  size 104

/* NAMES.md: CChsData::WaitSgSettle  [likely] */

void __fastcall CChsData::WaitSgSettle(int param_1)

{
  short local_8;
  
  if ((-1 < *(short *)(*(int *)(param_1 + 4) + 0x678)) &&
     (*(short *)(*(int *)(param_1 + 4) + 0x678) < 0x100)) {
    for (local_8 = 0; local_8 < *(short *)(*(int *)(param_1 + 4) + 0x678); local_8 = local_8 + 1) {
      Sleep(100);
    }
  }
  return;
}

