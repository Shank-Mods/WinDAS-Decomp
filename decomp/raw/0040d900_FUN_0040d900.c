// FUN_0040d900 @ 0040d900  block .text  size 46

undefined4 * __thiscall FUN_0040d900(void *this,uint param_1)

{
  CEcsBus::~CEcsBus(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

