// _StaticDtor_g_strMdlFile @ 0043d82f  block .text  size 15

/* NAMES.md: _StaticDtor_g_strMdlFile  [sure] */

void _StaticDtor_g_strMdlFile(void)

{
  CString::~CString((CString *)&g_strMdlFile);
  return;
}

