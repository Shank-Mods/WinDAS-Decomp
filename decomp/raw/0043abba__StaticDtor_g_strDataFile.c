// _StaticDtor_g_strDataFile @ 0043abba  block .text  size 25

/* NAMES.md: _StaticDtor_g_strDataFile  [sure] */

void _StaticDtor_g_strDataFile(void)

{
  CString::~CString((CString *)&g_strDataFilePath);
  CString::~CString((CString *)&g_strDataFileName);
  return;
}

