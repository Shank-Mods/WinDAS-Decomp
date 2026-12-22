// FUN_0043fe90 @ 0043fe90  block .text  size 46

undefined4 * __thiscall FUN_0043fe90(void *this,uint param_1)

{
  CStdData::~CStdData(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

