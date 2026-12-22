// _StaticDtor_g_strPrcPath @ 0043d86e  block .text  size 15

/* NAMES.md: _StaticDtor_g_strPrcPath  [sure] */

void _StaticDtor_g_strPrcPath(void)

{
  CString::~CString((CString *)&g_strPrcPath);
  return;
}

