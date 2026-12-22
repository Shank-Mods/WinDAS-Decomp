// GetSafeHandle @ 00408590  block .text  size 40

/* NAMES.md: CGdiObject::GetSafeHandle  [sure] */

undefined4 __fastcall CGdiObject::GetSafeHandle(int param_1)

{
  undefined4 local_c;
  
  if (param_1 == 0) {
    local_c = 0;
  }
  else {
    local_c = *(undefined4 *)(param_1 + 4);
  }
  return local_c;
}

