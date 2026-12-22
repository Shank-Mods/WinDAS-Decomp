// Unwind@0044cee5 @ 0044cee5  block .text  size 23

void Unwind_0044cee5(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    CString::~CString(*(CString **)(unaff_EBP + 8));
  }
  return;
}

