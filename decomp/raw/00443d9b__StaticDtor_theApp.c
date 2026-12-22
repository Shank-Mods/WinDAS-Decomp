// _StaticDtor_theApp @ 00443d9b  block .text  size 15

/* NAMES.md: _StaticDtor_theApp  [sure] */

void _StaticDtor_theApp(void)

{
  CWINDASApp::~CWINDASApp((CWinApp *)&theApp);
  return;
}

