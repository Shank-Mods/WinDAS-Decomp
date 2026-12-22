// FUN_00449c74 @ 00449c74  block .text  size 44

void __cdecl FUN_00449c74(_onexit_t param_1)

{
  if (DAT_004607f8 == -1) {
    _onexit(param_1);
    return;
  }
  __dllonexit(param_1,&DAT_004607f8,&DAT_004607f4);
  return;
}

