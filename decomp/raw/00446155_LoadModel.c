// LoadModel @ 00446155  block .text  size 115

/* NAMES.md: CWINDASView::LoadModel  [likely] */

void __thiscall CWINDASView::LoadModel(int param_1,CString param_2)

{
  CDocument *pCVar1;
  CString aCStack_21 [17];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044e527;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::CString(aCStack_21 + -3,&param_2);
  local_8._0_1_ = 1;
  pCVar1 = (CDocument *)GetDocument(param_1);
  local_8 = (uint)local_8._1_3_ << 8;
  CWINDASDoc::LoadModel(pCVar1,SUB41(param_1,0));
  local_8 = 0xffffffff;
  CString::~CString(&param_2);
  ExceptionList = local_10;
  return;
}

