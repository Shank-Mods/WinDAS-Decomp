// CEcsMonitor @ 0040b870  block .text  size 37

/* NAMES.md: CEcsMonitor::CEcsMonitor  [likely] */

undefined4 * __thiscall CEcsMonitor::CEcsMonitor(CEcsMonitor *this,CString *param_1)

{
  CEcsBus::CEcsBus((CEcsBus *)this,param_1);
  *(undefined ***)this = &vftable;
  return (undefined4 *)this;
}

