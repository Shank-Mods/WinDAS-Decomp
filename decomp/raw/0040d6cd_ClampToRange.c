// ClampToRange @ 0040d6cd  block .text  size 197

/* NAMES.md: CEcsBus::ClampToRange  [sure] */

undefined4 __thiscall CEcsBus::ClampToRange(CEcsBus *this,int param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(*(int *)(this + 0x44c) + 0x18 +
              *(char *)(*(int *)(this + 0x448) + 0x19 + param_1 * 0x24) * 0x20) < *param_2) {
    *param_2 = *(int *)(*(int *)(this + 0x44c) + 0x18 +
                       *(char *)(*(int *)(this + 0x448) + 0x19 + param_1 * 0x24) * 0x20);
    uVar1 = 2;
  }
  else if (*param_2 <
           *(int *)(*(int *)(this + 0x44c) + 0x1c +
                   *(char *)(*(int *)(this + 0x448) + 0x19 + param_1 * 0x24) * 0x20)) {
    *param_2 = *(int *)(*(int *)(this + 0x44c) + 0x1c +
                       *(char *)(*(int *)(this + 0x448) + 0x19 + param_1 * 0x24) * 0x20);
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

