// OnInitDialog @ 00408d1f  block .text  size 2668

/* NAMES.md: CContSgPatternDlg::OnInitDialog  [sure] */

undefined4 __fastcall CContSgPatternDlg::OnInitDialog(CDialog *param_1)

{
  char *pcVar1;
  CString local_1c [4];
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a905;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  CString::CString(local_1c);
  local_8 = CONCAT31(local_8._1_3_,1);
  if (*g_chsThunkRegs < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x7a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*g_chsThunkRegs);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x7a0),pcVar1);
  }
  if (g_chsThunkRegs[1] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x4e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[1]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x4e0),pcVar1);
  }
  if (g_chsThunkRegs[2] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x220),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[2]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x220),pcVar1);
  }
  if (g_chsThunkRegs[3] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[3]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x60),pcVar1);
  }
  if (g_chsThunkRegs[4] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x1a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[4]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),pcVar1);
  }
  if (g_chsThunkRegs[5] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[5]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x160),pcVar1);
  }
  if (g_chsThunkRegs[6] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[6]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),pcVar1);
  }
  if (g_chsThunkRegs[7] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[7]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xe0),pcVar1);
  }
  if (g_chsThunkRegs[8] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[8]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xa0),pcVar1);
  }
  if (g_chsThunkRegs[9] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x760),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[9]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x760),pcVar1);
  }
  if (g_chsThunkRegs[10] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x720),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[10]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x720),pcVar1);
  }
  if (g_chsThunkRegs[0xb] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x6e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0xb]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x6e0),pcVar1);
  }
  if (g_chsThunkRegs[0xc] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x6a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0xc]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x6a0),pcVar1);
  }
  if (g_chsThunkRegs[0xd] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x660),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0xd]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x660),pcVar1);
  }
  if (g_chsThunkRegs[0xe] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x620),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0xe]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x620),pcVar1);
  }
  if (g_chsThunkRegs[0xf] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0xf]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x5e0),pcVar1);
  }
  if (g_chsThunkRegs[0x10] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x10]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x5a0),pcVar1);
  }
  if (g_chsThunkRegs[0x11] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x560),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x11]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x560),pcVar1);
  }
  if (g_chsThunkRegs[0x12] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x520),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x12]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x520),pcVar1);
  }
  if (g_chsThunkRegs[0x13] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x4a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x13]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x4a0),pcVar1);
  }
  if (g_chsThunkRegs[0x14] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x460),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x14]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x460),pcVar1);
  }
  if (g_chsThunkRegs[0x15] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x420),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x15]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x420),pcVar1);
  }
  if (g_chsThunkRegs[0x16] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x3e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x16]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x3e0),pcVar1);
  }
  if (g_chsThunkRegs[0x17] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x3a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x17]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x3a0),pcVar1);
  }
  if (g_chsThunkRegs[0x18] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x360),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x18]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x360),pcVar1);
  }
  if (g_chsThunkRegs[0x19] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 800),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x19]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 800),pcVar1);
  }
  if (g_chsThunkRegs[0x1a] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x2e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x1a]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x2e0),pcVar1);
  }
  if (g_chsThunkRegs[0x1b] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x2a0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x1b]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x2a0),pcVar1);
  }
  if (g_chsThunkRegs[0x1c] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x260),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x1c]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x260),pcVar1);
  }
  if (g_chsThunkRegs[0x1d] < 1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x1e0),0);
  }
  else {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)g_chsThunkRegs[0x1d]);
    CString::operator=(local_1c,pcVar1);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1e0),pcVar1);
  }
  local_8 = local_8 & 0xffffff00;
  CString::~CString(local_1c);
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return 1;
}

