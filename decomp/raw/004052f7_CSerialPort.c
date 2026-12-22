// CSerialPort @ 004052f7  block .text  size 145

/* NAMES.md: CSerialPort::CSerialPort  [likely] */

undefined4 __thiscall CSerialPort::CSerialPort(CSerialPort *this,CString *param_1)

{
  LPCSTR lpFileName;
  HANDLE pvVar1;
  DWORD dwDesiredAccess;
  DWORD dwShareMode;
  LPSECURITY_ATTRIBUTES lpSecurityAttributes;
  DWORD dwCreationDisposition;
  DWORD dwFlagsAndAttributes;
  HANDLE hTemplateFile;
  undefined4 uVar2;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a279;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)this = &vftable;
  CString::CString(local_14);
  local_8 = 0;
  CString::Format(param_1,(char *)local_14);
  hTemplateFile = (HANDLE)0x0;
  dwFlagsAndAttributes = 0;
  dwCreationDisposition = 3;
  lpSecurityAttributes = (LPSECURITY_ATTRIBUTES)0x0;
  dwShareMode = 0;
  dwDesiredAccess = 0xc0000000;
  lpFileName = (LPCSTR)FUN_00404940((undefined4 *)local_14);
  pvVar1 = CreateFileA(lpFileName,dwDesiredAccess,dwShareMode,lpSecurityAttributes,
                       dwCreationDisposition,dwFlagsAndAttributes,hTemplateFile);
  *(HANDLE *)((int)hTemplateFile + 4) = pvVar1;
  local_8 = 0xffffffff;
  uVar2 = 0x405375;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return uVar2;
}

