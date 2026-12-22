// OnDegauss @ 00421034  block .text  size 51

/* NAMES.md: CMaintenanceDlg::OnDegauss  [sure] */

void CMaintenanceDlg::OnDegauss(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x6a),1,1);
  return;
}

