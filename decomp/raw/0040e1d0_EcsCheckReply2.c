// EcsCheckReply2 @ 0040e1d0  block .text  size 501

/* NAMES.md: EcsCheckReply2  [sure] */

int EcsCheckReply2(int param_1,char *param_2,int param_3)

{
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  CString local_18 [4];
  ushort local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ae22;
  local_10 = ExceptionList;
  local_14 = 0;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  local_28 = 1;
  local_1c = 0;
  local_2c = 0;
  if (*param_2 == '`') {
    local_28 = (byte)param_2[2] + 0x20001000;
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  else {
    for (local_20 = 0; *(int *)(param_1 + local_20 * 4) != 0x8000; local_20 = local_20 + 1) {
      if (0xf < local_20) {
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        ExceptionList = local_10;
        return 0x20000002;
      }
      if (*(int *)(param_1 + local_20 * 4) < 0x100) {
        if (*(char *)(param_1 + local_20 * 4) != param_2[local_1c]) {
          AfxMessageBox(s_Format_FIX_data_is_missing__00459a88,0,0);
          local_28 = 0x20000002;
          break;
        }
        local_14 = local_14 + (byte)param_2[local_1c];
        local_1c = local_1c + 1;
      }
      if ((*(uint *)(param_1 + local_20 * 4) & 0x2000) == 0x2000) {
        for (local_24 = 0; local_24 < (int)(*(uint *)(param_1 + local_20 * 4) & 0xffffdfff);
            local_24 = local_24 + 1) {
          *(char *)(param_3 + local_2c) = param_2[local_1c];
          local_14 = local_14 + (byte)param_2[local_1c];
          local_1c = local_1c + 1;
          local_2c = local_2c + 1;
        }
      }
    }
    if ((ushort)(byte)param_2[local_1c] != (local_14 & 0xff)) {
      local_28 = 0x20000002;
    }
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  ExceptionList = local_10;
  return local_28;
}

