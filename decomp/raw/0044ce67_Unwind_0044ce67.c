// Unwind@0044ce67 @ 0044ce67  block .text  size 23

void Unwind_0044ce67(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    CString::~CString(*(CString **)(unaff_EBP + 8));
  }
  return;
}

