// Write @ 0043fb7d  block .text  size 150

/* NAMES.md: CStdData::Write  [likely] */

undefined4 __thiscall CStdData::Write(CStdData *this,int *param_1)

{
  char local_14 [8];
  char local_c [8];
  
  strcpy(local_c,&DAT_0045ebc4);
  strcpy(local_14,&DAT_0045ebcc);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_14,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(*(undefined4 *)(this + 4),0x404c);
  return 1;
}

