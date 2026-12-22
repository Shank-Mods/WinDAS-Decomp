// _StaticDtor_g_strPrcDir @ 0043d8ad  block .text  size 15

/* NAMES.md: _StaticDtor_g_strPrcDir  [sure] */

void _StaticDtor_g_strPrcDir(void)

{
  CString::~CString((CString *)&g_strPrcDir);
  return;
}

