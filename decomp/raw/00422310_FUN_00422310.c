// FUN_00422310 @ 00422310  block .text  size 46

undefined4 * __thiscall FUN_00422310(void *this,uint param_1)

{
  CMsgFile::~CMsgFile(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

