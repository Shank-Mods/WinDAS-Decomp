// CEcsBus @ 0040bea0  block .text  size 270

/* NAMES.md: CEcsBus::CEcsBus  [likely] */

undefined4 * __thiscall CEcsBus::CEcsBus(CEcsBus *this,CString *param_1)

{
  void *pvVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ad38;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CEcsPort::CEcsPort((CEcsPort *)this,param_1);
  local_8 = 0;
  CString::CString((CString *)(this + 0x858));
  local_8 = CONCAT31(local_8._1_3_,1);
  *(undefined ***)this = &vftable;
  ClearCache((int)this);
  pvVar1 = calloc(4000,0x24);
  *(void **)(this + 0x448) = pvVar1;
  pvVar1 = calloc(100,0x20);
  *(void **)(this + 0x44c) = pvVar1;
  pvVar1 = calloc(0x100,0x10);
  *(void **)(this + 0x450) = pvVar1;
  pvVar1 = calloc(0x100,0x24);
  *(void **)(this + 0x454) = pvVar1;
  *(undefined4 *)(this + 0x218) = 1;
  *(undefined4 *)(this + 0x21c) = 1;
  *(undefined4 *)(this + 0x220) = 1;
  *(undefined4 *)(this + 0x224) = 1;
  *(undefined4 *)(this + 0x458) = 0;
  ExceptionList = local_10;
  return (undefined4 *)this;
}

