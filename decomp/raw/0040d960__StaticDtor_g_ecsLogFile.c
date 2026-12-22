// _StaticDtor_g_ecsLogFile @ 0040d960  block .text  size 15

/* NAMES.md: _StaticDtor_g_ecsLogFile  [sure] */

void _StaticDtor_g_ecsLogFile(void)

{
  CFile::~CFile((CFile *)&g_ecsLogFile);
  return;
}

