// FUN_004222c4 @ 004222c4  block .text  size 67

void FUN_004222c4(void)

{
  int unaff_EBP;
  
  *(undefined4 *)(unaff_EBP + -4) = 1;
  AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK();
  *(undefined1 *)(unaff_EBP + -4) = 0;
  CString::~CString((CString *)(unaff_EBP + -0x14));
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  CString::~CString((CString *)(unaff_EBP + -0x32c));
  ExceptionList = *(void **)(unaff_EBP + -0xc);
  return;
}

