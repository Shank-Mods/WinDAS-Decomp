// AstroSg_SelectProgram @ 00403b7f  block .text  size 322

/* NAMES.md: AstroSg_SelectProgram  [guess] */

void AstroSg_SelectProgram(void)

{
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_20;
  char local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 1;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 1;
  local_2c = 1;
  local_28 = 1;
  local_20 = 0;
  local_8 = VG_Open();
  local_c = (char)local_8;
  if (local_c == '\0') {
    local_8 = VG_SetPtnSelect(0,&local_64);
    local_c = (char)local_8;
    if (local_c == '\0') {
      local_8 = VG_SetPtnSelect(1,&local_64);
      local_c = (char)local_8;
      if (local_c == '\0') {
        local_8 = VG_ExeBufRAM();
        local_c = (char)local_8;
        if (local_c == '\0') {
          VG_Close();
        }
        else {
          AfxMessageBox(s_ASTRO_SG_ERROR_004593e4,0,0);
        }
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_004593d4,0,0);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_004593c4,0,0);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_004593b4,0,0);
  }
  return;
}

