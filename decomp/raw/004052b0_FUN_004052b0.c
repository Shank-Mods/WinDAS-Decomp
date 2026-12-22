// FUN_004052b0 @ 004052b0  block .text  size 46

undefined4 * __thiscall FUN_004052b0(void *this,uint param_1)

{
  CNibbleCodec::~CNibbleCodec(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

