// FUN_00405090 @ 00405090  block .text  size 46

undefined4 * __thiscall FUN_00405090(void *this,uint param_1)

{
  CChsData::~CChsData(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

