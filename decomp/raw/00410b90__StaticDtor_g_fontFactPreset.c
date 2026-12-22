// _StaticDtor_g_fontFactPreset @ 00410b90  block .text  size 15

/* NAMES.md: _StaticDtor_g_fontFactPreset  [likely] */

void _StaticDtor_g_fontFactPreset(void)

{
  CFont::~CFont((CGdiObject *)&g_fontFactPreset);
  return;
}

