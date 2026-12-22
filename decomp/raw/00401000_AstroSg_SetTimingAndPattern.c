// AstroSg_SetTimingAndPattern @ 00401000  block .text  size 286

/* NAMES.md: AstroSg_SetTimingAndPattern  [likely] */

undefined4 __cdecl AstroSg_SetTimingAndPattern(int param_1)

{
  int iVar1;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_18;
  undefined4 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a089;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_18);
  local_8 = 0;
  local_14 = (undefined4 *)CSgCtrl::GetSgPatternState();
  if ((g_jobState == 0) && (iVar1 = AstroSg_SetTiming(param_1), iVar1 != 0)) {
    AfxMessageBox(s_ASTRO_SG_TIMING_SETUP_ERROR_00459070,0,0);
    local_20 = 1;
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_18);
  }
  else {
    switch(*local_14) {
    case 0:
      AstroSg_PtnCrosshatch();
      break;
    case 1:
      AstroSg_PtnMeme();
      break;
    case 2:
      AstroSg_PtnGrayscale();
      break;
    case 3:
      AstroSg_PtnWhite();
      break;
    case 4:
      AstroSg_PtnUser1();
      break;
    case 5:
      AstroSg_PtnChecker();
      break;
    case 6:
      AstroSg_Ptn4x3Hatch();
      break;
    case 7:
      AstroSg_Ptn5x4Hatch();
      break;
    case 8:
      AstroSg_PtnSmallHatch();
      break;
    case 9:
      AstroSg_PtnGray30Ire();
      break;
    case 10:
      AstroSg_PtnBlack();
      break;
    case 0xb:
      AstroSg_Ptn6PctWhite();
      break;
    case 0xc:
      AstroSg_PtnColorBar();
      break;
    case 0xd:
      AstroSg_PtnWindow13();
    }
    local_24 = 0;
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_18);
    local_20 = local_24;
  }
  ExceptionList = local_10;
  return local_20;
}

