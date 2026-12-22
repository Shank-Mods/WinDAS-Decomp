// CFileException @ 00419810  block .text  size 126

/* NAMES.md: CFileException::CFileException  [likely] */

CException * __thiscall
CFileException::CFileException
          (CFileException *this,undefined4 param_1,undefined4 param_2,char *param_3)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c035;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CException::CException((CException *)this);
  local_8 = 0;
  CString::CString((CString *)(this + 0x10));
  local_8 = CONCAT31(local_8._1_3_,1);
  *(undefined ***)this = &PTR_LAB_00451064;
  *(undefined4 *)(this + 8) = param_1;
  *(undefined4 *)(this + 0xc) = param_2;
  CString::operator=((CString *)(this + 0x10),param_3);
  ExceptionList = local_10;
  return (CException *)this;
}

