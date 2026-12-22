// ReadFailures @ 00418c0d  block .text  size 420

/* NAMES.md: CFailureDlg::ReadFailures  [likely] */

void CFailureDlg::ReadFailures(void)

{
  int iVar1;
  CString *this;
  int extraout_var;
  short *local_28;
  int local_20;
  int local_1c;
  CString local_18 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bf6a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  local_20 = 0;
  CListBox::ResetContent(extraout_var + 0xa0);
  local_28 = (short *)(g_chsBlock + 0x2b8);
  do {
    if (*local_28 == 0) {
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      ExceptionList = local_10;
      return;
    }
    CEcsMonitor::ReadReg(g_pEcs,(int)*local_28,&local_14,1);
    CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*local_28);
    CString::Format(this,(char *)local_18);
    iVar1 = FUN_00404940((undefined4 *)local_18);
    CListBox::InsertString((CListBox *)(iVar1 + 0xa0),0xffffffff,iVar1);
    for (local_1c = 0; local_1c < 8; local_1c = local_1c + 1) {
      if ((char)local_28[local_1c * 8 + 1] != '\0') {
        if ((local_14 & 1 << ((byte)local_1c & 0x1f)) == 0) {
          CString::Format((CString *)(local_28 + local_1c * 8 + 1),(char *)local_18);
        }
        else {
          CString::Format(local_18,(char *)local_18);
        }
        iVar1 = FUN_00404940((undefined4 *)local_18);
        CListBox::InsertString((CListBox *)(iVar1 + 0xa0),0xffffffff,iVar1);
      }
    }
    local_28 = local_28 + 0x41;
    local_20 = local_20 + 1;
  } while (local_20 < 5);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

