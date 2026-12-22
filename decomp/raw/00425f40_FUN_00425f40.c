// FUN_00425f40 @ 00425f40  block .text  size 46

undefined4 * __thiscall FUN_00425f40(void *this,uint param_1)

{
  CModelDisplayTable::~CModelDisplayTable(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

