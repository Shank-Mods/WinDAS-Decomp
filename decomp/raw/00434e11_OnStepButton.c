// OnStepButton @ 00434e11  block .text  size 250

/* NAMES.md: CStepDlg::OnStepButton  [sure] */

void __thiscall CStepDlg::OnStepButton(CStepDlg *this,short param_1)

{
  if (*(short *)(&DAT_0046034e + param_1 * 2) == 0) {
    AfxMessageBox(s_Can_t_use_F_X_key__0045cc6c,0,0);
  }
  else {
    if (*(short *)(&DAT_0046034e + param_1 * 2) == 2) {
      if (*(short *)(this + 0x84ac) == 1) {
        *(undefined2 *)(this + 0x84ac) = 0;
      }
      (**(code **)(*(int *)this + 0xcc))();
    }
    else {
      if (*(short *)(&DAT_00460342 + param_1 * 2) == 0) {
        if (g_bDebug != 0) {
          CListBox::InsertString((CListBox *)(this + 0x83ec),0xffffffff,0x45cc80);
        }
        DAT_0046035c = DAT_0046035c + 1;
      }
      else {
        DAT_0046035c = *(short *)(&DAT_00460342 + param_1 * 2);
      }
      if (*(short *)(this + 0x84ac) == 1) {
        WriteProductInfo((int)this);
      }
    }
    if (*(short *)(this + 0x84ac) == 1) {
      *(undefined2 *)(this + 0x84ac) = 0;
    }
    RunSteps();
  }
  return;
}

