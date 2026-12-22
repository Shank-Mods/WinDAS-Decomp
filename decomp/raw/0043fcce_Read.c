// Read @ 0043fcce  block .text  size 112

/* NAMES.md: CStdData::Read  [likely] */

undefined4 __thiscall CStdData::Read(CStdData *this,int *param_1)

{
  undefined4 uVar1;
  undefined1 local_c [8];
  
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  uVar1 = (**(code **)(*param_1 + 0x3c))(*(undefined4 *)(this + 4),0x404c);
  return uVar1;
}

