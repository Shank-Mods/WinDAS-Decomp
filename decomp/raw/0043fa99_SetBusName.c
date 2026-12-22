// SetBusName @ 0043fa99  block .text  size 38

/* NAMES.md: CStdData::SetBusName  [likely] */

void __thiscall CStdData::SetBusName(CStdData *this,char *param_1)

{
  strcpy((char *)(*(int *)(this + 4) + 0x3fec),param_1);
  return;
}

