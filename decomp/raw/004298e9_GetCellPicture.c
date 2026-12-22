// GetCellPicture @ 004298e9  block .text  size 69

/* NAMES.md: CMSFlexGrid::GetCellPicture  [likely] */

void * __thiscall CMSFlexGrid::GetCellPicture(CMSFlexGrid *this,void *param_1)

{
  IDispatch *local_8;
  
  CWnd::InvokeHelper((CWnd *)this,(long)this,0x2a,2,(void *)0x9,(uchar *)&local_8);
  COleFont::COleFont(param_1,local_8);
  return param_1;
}

