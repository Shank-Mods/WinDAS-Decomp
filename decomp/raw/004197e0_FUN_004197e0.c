// FUN_004197e0 @ 004197e0  block .text  size 46

undefined4 * __thiscall FUN_004197e0(void *this,uint param_1)

{
  CHelpTextFile::~CHelpTextFile(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

