// FUN_004086d0 @ 004086d0  block .text  size 43

CListBox * __thiscall FUN_004086d0(void *this,uint param_1)

{
  CListBox::~CListBox(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

