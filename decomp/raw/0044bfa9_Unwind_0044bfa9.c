// Unwind@0044bfa9 @ 0044bfa9  block .text  size 19

void Unwind_0044bfa9(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    CString::~CString(*(CString **)(unaff_EBP + 8));
  }
  return;
}

