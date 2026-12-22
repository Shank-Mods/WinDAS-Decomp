// _StaticDtor_g_strModelName @ 0043d7f0  block .text  size 15

/* NAMES.md: _StaticDtor_g_strModelName  [sure] */

void _StaticDtor_g_strModelName(void)

{
  CString::~CString((CString *)&g_strModelName);
  return;
}

