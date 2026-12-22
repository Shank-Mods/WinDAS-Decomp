// AfxGetApp @ 00406e20  block .text  size 13

/* NAMES.md: AfxGetApp  [sure] */

undefined4 AfxGetApp(void)

{
  AFX_MODULE_STATE *pAVar1;
  
  pAVar1 = AfxGetModuleState();
  return *(undefined4 *)(pAVar1 + 4);
}

