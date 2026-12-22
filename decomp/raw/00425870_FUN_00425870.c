// FUN_00425870 @ 00425870  block .text  size 46

undefined4 * __thiscall FUN_00425870(void *this,uint param_1)

{
  CModelDb::~CModelDb(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

