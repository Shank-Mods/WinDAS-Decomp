// PreCreateWindow @ 0041ce7a  block .text  size 78

/* NAMES.md: CMainFrame::PreCreateWindow  [likely] */

bool __thiscall CMainFrame::PreCreateWindow(CMainFrame *this,tagCREATESTRUCTA *param_1)

{
  int iVar1;
  
  iVar1 = CFrameWnd::PreCreateWindow((CFrameWnd *)this,param_1);
  if (iVar1 != 0) {
    *(undefined4 *)(param_1 + 0x1c) = 0;
    *(undefined4 *)(param_1 + 0x18) = 0;
    *(undefined4 *)(param_1 + 0x14) = 800;
    *(undefined4 *)(param_1 + 0x10) = 600;
  }
  return iVar1 != 0;
}

