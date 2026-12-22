// SetStd @ 0043d97b  block .text  size 37

/* NAMES.md: CGlobals::SetStd  [likely] */

void CGlobals::SetStd(int param_1)

{
  g_pStd = param_1;
  g_stdBlock = CStdData::GetData(param_1);
  return;
}

