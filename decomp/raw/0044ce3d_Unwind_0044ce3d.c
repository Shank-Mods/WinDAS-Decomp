// Unwind@0044ce3d @ 0044ce3d  block .text  size 23

void Unwind_0044ce3d(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    CString::~CString(*(CString **)(unaff_EBP + 8));
  }
  return;
}

