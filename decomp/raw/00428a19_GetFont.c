// GetFont @ 00428a19  block .text  size 72

/* NAMES.md: CMSFlexGrid::GetFont  [likely] */

void * __thiscall CMSFlexGrid::GetFont(CMSFlexGrid *this,void *param_1)

{
  IDispatch *local_8;
  
  CWnd::InvokeHelper((CWnd *)this,(long)this,0xfe00,2,(void *)0x9,(uchar *)&local_8);
  COleFont::COleFont(param_1,local_8);
  return param_1;
}

