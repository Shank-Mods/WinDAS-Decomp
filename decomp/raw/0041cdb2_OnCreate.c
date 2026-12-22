// OnCreate @ 0041cdb2  block .text  size 200

/* NAMES.md: CMainFrame::OnCreate  [sure] */

undefined4 __thiscall CMainFrame::OnCreate(CMainFrame *this,tagCREATESTRUCTA *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  CMenu *this_00;
  undefined4 uVar3;
  CRect local_18 [16];
  CMenu *local_8;
  
  iVar1 = CFrameWnd::OnCreate((CFrameWnd *)this,param_1);
  if (iVar1 != -1) {
    uVar3 = 0xe800;
    puVar2 = CRect::CRect(local_18,0,0,0,0);
    iVar1 = CToolBar::CreateEx((CToolBar *)(this + 0x14c),this,0x800,0x50402834,*puVar2,puVar2[1],
                               puVar2[2],puVar2[3],uVar3);
    if ((iVar1 != 0) && (iVar1 = CToolBar::LoadToolBar((CToolBar *)(this + 0x14c),0x80), iVar1 != 0)
       ) {
      iVar1 = 2;
      this_00 = (CMenu *)CWnd::GetMenu((int)this);
      local_8 = (CMenu *)CMenu::GetSubMenu(this_00,iVar1);
      CMenu::RemoveMenu(local_8,5,0x400);
      CMenu::RemoveMenu(local_8,4,0x400);
      return 0;
    }
  }
  return 0xffffffff;
}

