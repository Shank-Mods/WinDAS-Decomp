// ~CStdData @ 0043fa1b  block .text  size 36

/* NAMES.md: CStdData::~CStdData  [sure] */

void __fastcall CStdData::~CStdData(undefined4 *param_1)

{
  *param_1 = &vftable;
  free((void *)param_1[1]);
  return;
}

