// GetMouseIcon @ 004297e3  block .text  size 69

/* NAMES.md: CMSFlexGrid::GetMouseIcon  [likely] */

void * __thiscall CMSFlexGrid::GetMouseIcon(CMSFlexGrid *this,void *param_1)

{
  IDispatch *local_8;
  
  CWnd::InvokeHelper((CWnd *)this,(long)this,0x36,2,(void *)0x9,(uchar *)&local_8);
  COleFont::COleFont(param_1,local_8);
  return param_1;
}

