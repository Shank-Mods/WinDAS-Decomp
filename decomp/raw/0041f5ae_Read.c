// Read @ 0041f5ae  block .text  size 1368

/* NAMES.md: CMdlData::Read  [sure] */

undefined4 __thiscall CMdlData::Read(CMdlData *this,int *param_1)

{
  int iVar1;
  undefined4 local_34;
  int local_30;
  char local_2c [8];
  int local_24;
  undefined1 local_20 [8];
  undefined1 local_18 [20];
  
  local_34 = 1;
  Clear((int)this);
  (**(code **)(*param_1 + 0x3c))(local_20,4);
  (**(code **)(*param_1 + 0x3c))(local_2c,4);
  (**(code **)(*param_1 + 0x3c))(local_20,4);
  (**(code **)(*param_1 + 0x3c))(local_20,4);
  iVar1 = strncmp(local_2c,&DAT_0045a980,4);
  if (iVar1 == 0) {
    (**(code **)(*param_1 + 0x3c))(*(undefined4 *)(this + 4),0x10);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x10,2);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x12,2);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x14,2);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x16,2);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x102c,4);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x1030,4);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x7ed4,4);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x80b8,4);
    (**(code **)(*param_1 + 0x3c))(local_20,4);
    (**(code **)(*param_1 + 0x3c))(local_20,4);
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    for (local_24 = 0; local_24 < *(short *)(*(int *)(this + 4) + 0x10); local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x18 + local_24 * 0x50,0x50);
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    for (local_24 = 0; local_24 < *(short *)(*(int *)(this + 4) + 0x12); local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x978 + local_24 * 0x50,0x50);
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    for (local_24 = 0; local_24 < *(int *)(*(int *)(this + 4) + 0x102c); local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x1034 + local_24 * 0x200,0x200);
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    for (local_24 = 0; local_24 < *(int *)(*(int *)(this + 4) + 0x1030); local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x3834 + local_24 * 0x710,0x710);
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x7ed4,4);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x7ed8,0x1e0);
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x80b8,4);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x80bc,0x50);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x810c,0x74);
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    for (local_24 = 0; local_24 < 0xf; local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x8180 + local_24 * 0xc,0xc);
    }
    for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x8234 + local_24 * 0x14,0x14);
    }
    for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x8298 + local_24 * 0x14,0x14);
    }
    for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
      for (local_30 = 0; local_30 < 0xf; local_30 = local_30 + 1) {
        (**(code **)(*param_1 + 0x3c))
                  (*(int *)(this + 4) + 0x82fc + local_24 * 300 + local_30 * 0x14,0x14);
      }
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x88d8,2);
    for (local_24 = 0; local_24 < *(short *)(*(int *)(this + 4) + 0x88d8); local_24 = local_24 + 1)
    {
      (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x88dc + local_24 * 0x50,0x50);
    }
    (**(code **)(*param_1 + 0x3c))(local_18,0x10);
    (**(code **)(*param_1 + 0x3c))(*(int *)(this + 4) + 0x8bfc,2);
  }
  else {
    AfxMessageBox(s___mdl_data_is_wrong__Please_chec_0045a988,0,0);
    local_34 = 0;
  }
  return local_34;
}

