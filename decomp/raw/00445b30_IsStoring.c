// IsStoring @ 00445b30  block .text  size 25

/* NAMES.md: CArchive::IsStoring  [sure] */

bool __fastcall CArchive::IsStoring(int param_1)

{
  return (bool)('\x01' - ((*(uint *)(param_1 + 0x14) & 1) != 0));
}

