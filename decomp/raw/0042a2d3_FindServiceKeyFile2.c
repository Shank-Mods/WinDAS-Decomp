// FindServiceKeyFile2 @ 0042a2d3  block .text  size 402

/* NAMES.md: FindServiceKeyFile2  [guess] */

undefined4 FindServiceKeyFile2(void)

{
  UINT UVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int unaff_EBP;
  
  do {
    do {
      *(short *)(unaff_EBP + -0x14) = *(short *)(unaff_EBP + -0x14) + 1;
      if (*(short *)(unaff_EBP + -0x13c) <= *(short *)(unaff_EBP + -0x14)) {
        *(undefined2 *)(unaff_EBP + -0x284) = 0xffff;
        *(undefined1 *)(unaff_EBP + -4) = 0;
        CNibbleCodec::~CNibbleCodec((undefined4 *)(unaff_EBP + -0x138));
        *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
        CFileFind::~CFileFind((CFileFind *)(unaff_EBP + -0x158));
        uVar3 = CONCAT22(extraout_var_00,*(undefined2 *)(unaff_EBP + -0x284));
        goto LAB_0042a496;
      }
      *(undefined1 *)(unaff_EBP + -0x260) =
           *(undefined1 *)(unaff_EBP + -0x134 + (int)*(short *)(unaff_EBP + -0x14));
      *(undefined1 *)(unaff_EBP + -0x25f) = 0;
      strcat((char *)(unaff_EBP + -0x260),&DAT_0045b4f8);
      UVar1 = GetDriveTypeA((LPCSTR)(unaff_EBP + -0x260));
      *(UINT *)(unaff_EBP + -0x28c) = UVar1;
    } while (*(int *)(unaff_EBP + -0x28c) != 3);
    strcpy((char *)(unaff_EBP + -0x34),(char *)(unaff_EBP + -0x260));
    strcat((char *)(unaff_EBP + -0x34),s_windows_system_0045b4fc);
    iVar2 = CFileFind::FindFile((CFileFind *)(unaff_EBP + -0x158),(char *)(unaff_EBP + -0x34),0);
  } while (iVar2 != 1);
  strcat((char *)(unaff_EBP + -0x34),s__srvkey_key_0045b50c);
  *(undefined1 *)(unaff_EBP + -4) = 2;
  uVar3 = CFile::CFile((CFile *)(unaff_EBP + -0x270),(char *)(unaff_EBP + -0x34),0);
  *(undefined4 *)(unaff_EBP + -0x290) = uVar3;
  *(undefined1 *)(unaff_EBP + -4) = 3;
  CFile::Read((CFile *)(unaff_EBP + -0x270),*(void **)(unaff_EBP + 8),5);
  CFile::Close((CFile *)(unaff_EBP + -0x270));
  NibbleSwapDecode(*(char **)(unaff_EBP + 8),4);
  *(undefined2 *)(unaff_EBP + -0x27c) = 1;
  *(undefined1 *)(unaff_EBP + -4) = 2;
  CFile::~CFile((CFile *)(unaff_EBP + -0x270));
  *(undefined1 *)(unaff_EBP + -4) = 0;
  CNibbleCodec::~CNibbleCodec((undefined4 *)(unaff_EBP + -0x138));
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  CFileFind::~CFileFind((CFileFind *)(unaff_EBP + -0x158));
  uVar3 = CONCAT22(extraout_var,*(undefined2 *)(unaff_EBP + -0x27c));
LAB_0042a496:
  ExceptionList = *(void **)(unaff_EBP + -0xc);
  return uVar3;
}

