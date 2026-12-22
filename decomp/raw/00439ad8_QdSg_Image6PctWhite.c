// QdSg_Image6PctWhite @ 00439ad8  block .text  size 119

/* NAMES.md: QdSg_Image6PctWhite  [guess] */

void QdSg_Image6PctWhite(void)

{
  undefined1 local_38 [52];
  
  port_command(s_FMTL_vga_m3_0045d884,local_38);
  port_command(&DAT_0045d890,local_38);
  Sleep(400);
  port_command(s_IMGN_6_white_0045d898,local_38);
  port_command(&DAT_0045d8a8,local_38);
  port_command(s_RECT_White_156_118_242_181_GrayP_0045d8b0,local_38);
  port_command(&DAT_0045d8d8,local_38);
  port_command(s_IMGA_6_white_0045d8e0,local_38);
  return;
}

