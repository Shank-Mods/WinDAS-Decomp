// SetInternalColor @ 0042f27d  block .text  size 1506

/* NAMES.md: CStepDlg::SetInternalColor  [guess] */

void __thiscall CStepDlg::SetInternalColor(CStepDlg *this,char param_1)

{
  if (param_1 == '\0') {
    if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 0)) &&
       (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 0)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 0)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    *(undefined2 *)(this + 0x138) = 1;
    *(undefined2 *)(this + 0x13c) = 0;
    *(undefined2 *)(this + 0x13a) = 0;
  }
  else if (param_1 == '\x03') {
    if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 0)) &&
       (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 0)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 0) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x13e),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 0)) &&
            (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 0)) &&
            (*(short *)(this + 0x13c) == 1)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x140),1,1);
    }
    else if (((*(short *)(this + 0x138) == 1) && (*(short *)(this + 0x13a) == 1)) &&
            (*(short *)(this + 0x13c) == 0)) {
      CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(this + 0x142),1,1);
    }
    *(undefined2 *)(this + 0x13c) = 1;
    *(undefined2 *)(this + 0x13a) = 1;
    *(undefined2 *)(this + 0x138) = 1;
  }
  return;
}

