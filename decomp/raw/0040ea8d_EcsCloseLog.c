// EcsCloseLog @ 0040ea8d  block .text  size 31

/* NAMES.md: EcsCloseLog  [likely] */

void EcsCloseLog(void)

{
  CFile::Close((CFile *)&g_ecsLogFile);
  gEcsLoggingOn = 0;
  return;
}

