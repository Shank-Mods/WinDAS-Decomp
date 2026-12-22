// FUN_0043aab0 @ 0043aab0  block .text  size 46

undefined4 * __thiscall FUN_0043aab0(void *this,uint param_1)

{
  CReleaseFile::~CReleaseFile(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

