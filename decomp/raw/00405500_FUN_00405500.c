// FUN_00405500 @ 00405500  block .text  size 46

undefined4 * __thiscall FUN_00405500(void *this,uint param_1)

{
  CSerialPort::Close(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

