// ~CEcsMonitor @ 0040b8b4  block .text  size 28

/* NAMES.md: CEcsMonitor::~CEcsMonitor  [likely] */

void __fastcall CEcsMonitor::~CEcsMonitor(undefined4 *param_1)

{
  *param_1 = &vftable;
  CEcsBus::~CEcsBus(param_1);
  return;
}

