#include <stdarg.h>
#include "orion_common.h"

/* video modes and pages (0x1248AB - 0x12641A) */

//----- (001248AB) --------------------------------------------------------
int16_t SetVideoMode_1248AB( int a1)
{
  int v1; // edx

  dword_1BB880 = (int)byte_1BB358;
  word_1BBA68 = a1;
  switch ( a1 )
  {
    case 0:
      HIDWORD(qword_184530) = 320;
      screenHeight_184538 = 200;
      break;
    case 1:
      HIDWORD(qword_184530) = 320;
      screenHeight_184538 = 200;
      break;
    case 2:
      HIDWORD(qword_184530) = 320;
      screenHeight_184538 = 240;
      break;
    case 3:
      HIDWORD(qword_184530) = 320;
      screenHeight_184538 = 480;
      break;
    case 4:
      HIDWORD(qword_184530) = 640;
      screenHeight_184538 = 480;
      break;
    default:
      break;
  }
  dword_18453C = screenHeight_184538 * HIDWORD(qword_184530);
  v1 = screenHeight_184538;
  PortDebug_Checkpoint("1248AB.before_12537D", dword_18453C);
  AllocScreenBuffers_12537D(screenHeight_184538 * HIDWORD(qword_184530), screenHeight_184538);
  PortDebug_Checkpoint("1248AB.after_12537D", 0);
  // VLNA 16 - PORT: vzdy VESA linearni cesta (video mod 5). Port renderuje
  // pres SDL do LINEARNIHO 640x480 bufferu (Port::Vga) - to presne odpovida
  // VESA linearnimu modu, ve kterem bezi i original (OVERENO dumpem:
  // HIWORD(dword_1BBA52)==5). Puvodne se VESA cesta brala jen kdyz
  // HIWORD(dword_1BBA64)==4 (SVGA priznak z konfigurace/detekce); v portu
  // zadna hardwarova VESA detekce neni, takze cestu vynutime. Jinak by mod
  // zustal word_1BBA68 (=4), pro ktery render vtable sub_125064 NEMA case
  // -> vsechny funkcni ukazatele (dword_1BB89C/1BB894/1BB88C...) zustanou
  // NULL -> pad pri prvnim vykresleni. Viz PROGRESS.md vlna 16.
  (void)word_1BBA68;
  HIWORD(dword_1BBA52) = sub_1252C2();   // sub_145FD2()==true -> vraci 5
  if ( dword_1BBA52 >> 16 == -1 )
    ExitWithMessage_126487(aYouMustRunVesa, v1);
  HIWORD(dword_1BBA64) = 0;
  // PORT (vlna 21): original zde ukladal adresu VESA okna A000:0000 (vyraz
  // "&loc_9FFFD + 3" = 0xA0000). V portu je loc_9FFFD 1B symbol v BSS - 300KB
  // prezentacni kopie by prepisovaly sousedni globaly ("offPage_1BB90C ma spatne
  // hodnoty" byl ve skutecnosti tenhle zapis mimo). Misto toho linearni
  // 640x480 framebuffer portu; bankovani (dword_1BB8A4) je no-op.
  videoPage_1BB910[0] = (int)PortVga_Framebuffer();
  PortDebug_Checkpoint("1248AB.fb_ptr_as_int", videoPage_1BB910[0]); // musi byt != 0
  PortDebug_Checkpoint("1248AB.before_12542A", 0);
  word_1BBA62 = sub_12542A();
  LOWORD(dword_1BBA4A) = (int)word_1BBA62 /* wave 179: asm 0x124A13 sar of dword unk_1B3A60 */ >= (2 * dword_18453C
                                                 - (__CFSHL__((2 * dword_18453C) >> 31, 10)
                                                  + ((2 * dword_18453C) >> 31 << 10))) >> 10;
  word_1BBA56 = sub_1254C0();
  word_1BBA5C = 64 / (uint16_t)word_1BBA56;
  drawPage_1BB904 = offPage_1BB90C;
  PortDebug_Checkpoint("1248AB.videoMode", HIWORD(dword_1BBA52)); // vlna 16: ma byt 5
  sub_125064(offPage_1BB90C);
  PortDebug_Checkpoint("1248AB.before_125300", 0);
  sub_125300();
  PortDebug_Checkpoint("1248AB.before_124D41", 0);
  SetPageOff_124D41();
  PortDebug_Checkpoint("1248AB.before_125CE1", 0);
  sub_125CE1();
  PortDebug_Checkpoint("1248AB.before_125D18", 0);
  sub_125D18();
  dword_1BBA28 = 0;
  PortDebug_Checkpoint("1248AB.before_128BE7", 0);
  return ResetWindow_128BE7();
}
// 184530: using guessed type int64_t qword_184530;
// 18453C: using guessed type int dword_18453C;
// 1BB880: using guessed type int dword_1BB880;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB910: using guessed type int videoPage_1BB910[];
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA52: using guessed type int dword_1BBA52;
// 1BBA56: using guessed type int16_t word_1BBA56;
// 1BBA5C: using guessed type int16_t word_1BBA5C;
// 1BBA62: using guessed type int16_t word_1BBA62;
// 1BBA64: using guessed type int dword_1BBA64;
// 1BBA68: using guessed type int16_t word_1BBA68;


//----- (00124AA2) --------------------------------------------------------
char GetDrawPage_124AA2()
{
  return drawPageId_1BBA6B;
}
// 1BBA6B: using guessed type char drawPageId_1BBA6B;


//----- (00124ACE) --------------------------------------------------------
int SetTextMode_124ACE()
{
  int v1[7]; // [esp+0h] [ebp-38h] BYREF
  _BYTE v2[28]; // [esp+1Ch] [ebp-1Ch] BYREF

  v1[0] = 3;
  return int386(16, v1, v2);
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (00124B65) --------------------------------------------------------
void sub_124B65()
{
  dword_1BBA28 = 0;
  dword_184540 = 0;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00124B98) --------------------------------------------------------
int16_t sub_124B98()
{
  int16_t result; // ax

  HIWORD(dword_1BBA2C) = dword_1BBA28;
  result = dword_184540;
  LOWORD(dword_1BBA2C) = dword_184540;
  return result;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA2C: using guessed type int dword_1BBA2C;


//----- (00124BCF) --------------------------------------------------------
int sub_124BCF()
{
  int result; // eax

  dword_1BBA28 = dword_1BBA2C >> 16;
  result = *(int *)((char *)&dword_1BBA28 + 2) >> 16;
  dword_184540 = *(int *)((char *)&dword_1BBA28 + 2) >> 16;
  return result;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA2C: using guessed type int dword_1BBA2C;


//----- (00124C08) --------------------------------------------------------
void sub_124C08()
{
  dword_1BBA28 = 3;
  dword_184540 = 0;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00124C3B) --------------------------------------------------------
int16_t sub_124C3B()
{
  return dword_1BBA28;
}
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00124C9B) --------------------------------------------------------
void sub_124C9B()
{
  dword_1BBA28 = 2;
  dword_184540 = 0;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00124CCE) --------------------------------------------------------
void sub_124CCE()
{
  dword_1BBA28 = 2;
  dword_184540 = 2;
}
// 184540: using guessed type int dword_184540;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00124D41) --------------------------------------------------------
int SetPageOff_124D41()
{
  int result; // eax

  drawPageId_1BBA6B = 1;
  result = offPage_1BB90C;
  drawPage_1BB904 = offPage_1BB90C;
  HIWORD(dword_1BBA42) = 0;
  return result;
}
// 1BB904: using guessed type int drawPage_1BB904;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA6B: using guessed type char drawPageId_1BBA6B;


//----- (00124D7A) --------------------------------------------------------
int SetPageBack_124D7A()
{
  int result; // eax

  drawPageId_1BBA6B = 2;
  result = backPage_1BB8FC;
  drawPage_1BB904 = backPage_1BB8FC;
  HIWORD(dword_1BBA42) = 0;
  return result;
}
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB904: using guessed type int drawPage_1BB904;
// 1BBA42: using guessed type int dword_1BBA42;
// 1BBA6B: using guessed type char drawPageId_1BBA6B;


//----- (00124DEC) --------------------------------------------------------
void *CopyOffToBack_124DEC()
{
  // PORT (wave 25r-6): the original pairs CopyBackToOff_124E36 (secondary -> primary)
  // with CopyOffToBack_124DEC (primary -> secondary) at every screen-clear point; at
  // blit 81 that pair is what actually makes the cleared background visible.
  { extern unsigned g_blitCount;
    PortDebug_Checkpoint("124DEC.blit", (int)g_blitCount);
    PortDebug_CheckpointPtr("124DEC.ret", _ReturnAddress()); }
  return MemCopyKb_138CE0(
           (void *)backPage_1BB8FC,
           (void *)offPage_1BB90C,
           (dword_18453C - (__CFSHL__(dword_18453C >> 31, 10) + (dword_18453C >> 31 << 10))) >> 10);
}
// 18453C: using guessed type int dword_18453C;
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB90C: using guessed type int offPage_1BB90C;


//----- (00124E36) --------------------------------------------------------
void *CopyBackToOff_124E36()
{
  { extern unsigned g_blitCount;
    PortDebug_Checkpoint("124E36.blit", (int)g_blitCount);
    PortDebug_CheckpointPtr("124E36.ret", _ReturnAddress()); }
  return MemCopyKb_138CE0(
           (void *)offPage_1BB90C,
           (void *)backPage_1BB8FC,
           (dword_18453C - (__CFSHL__(dword_18453C >> 31, 10) + (dword_18453C >> 31 << 10))) >> 10);
}
// 18453C: using guessed type int dword_18453C;
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB90C: using guessed type int offPage_1BB90C;


//----- (00124E80) --------------------------------------------------------
int sub_124E80(int a1, int a2, int a3, int a4)
{
  int result; // eax

  byte_1B922A = 1;
  result = dword_1BB888((int16_t)a1, (int16_t)a2, (int16_t)a3, (int16_t)a4, a1, a2, a3, a4);
  byte_1B922A = 0;
  return result;
}
// 1B922A: using guessed type char byte_1B922A;
// 1BB888: using guessed type int (*dword_1BB888)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);


//----- (00124ECB) --------------------------------------------------------
int TogglePages_124ECB()
{
  int v0; // eax
  int v1; // eax
  int result; // eax

  byte_1B922A = 1;
  sub_123A08();
  LOWORD(dword_1BBA46) = mouseX_1BBA38;
  HIWORD(dword_1BBA46) = HIWORD(mouseY_1BBA34);
  sub_11E718();
  if ( dword_184540 )
  {
    sub_138CEE(
      (int16_t)dword_1BBA42,
      dword_1BBA3E >> 16,
      ((int16_t)dword_1BBA42) + 26,
      (dword_1BBA3E >> 16) + 24);
    sub_145719();
    sub_12435C();
    v1 = sub_138CEE(
           (int16_t)dword_1BBA42,
           dword_1BBA3E >> 16,
           ((int16_t)dword_1BBA42) + 26,
           (dword_1BBA3E >> 16) + 24);
    if ( dword_184540 == 1 )
      dword_1BB898(v1);
    else
      dword_1BB8A0(v1);
    sub_145850();
  }
  else
  {
    if ( *(int *)((char *)&dword_1BBA46 + 2) >> 16 == 1 )
      HIWORD(dword_1BBA64) = 1 - HIWORD(dword_1BBA64);
    dword_1BB89C();
    if ( *(int *)((char *)&dword_1BBA46 + 2) >> 16 == 1 )
      dword_1BB894();
    if ( dword_1BBA28 == 3 || dword_1BBA28 == 2 )
      dword_184540 = 2;
    if ( dword_1BBA28 == 1 )
      dword_184540 = 1;
    v0 = ((int(*)())(void*)dword_1B920C)();
    dword_1B9210(v0);
  }
  ApplyPaletteChanges_131F7B();
  sub_1239E0();
  if ( dword_1BBA28 == 3 )
  {
    sub_125D4F();
    MemCopy_12779E((_BYTE *)dword_1BB908, (_BYTE *)dword_1BB8C0, 4 * screenHeight_184538);
    sub_125D18();
  }
  else
  {
    sub_125CE1();
  }
  result = SetPageOff_124D41();
  byte_1B922A = 0;
  return result;
}
// 11E718: using guessed type int sub_11E718(void);
// 184540: using guessed type int dword_184540;
// 1B920C: using guessed type int (*dword_1B920C)(void);
// 1B9210: using guessed type int (*dword_1B9210)(_DWORD);
// 1B922A: using guessed type char byte_1B922A;
// 1BB894: using guessed type int (*dword_1BB894)(void);
// 1BB898: using guessed type int (*dword_1BB898)(_DWORD);
// 1BB89C: using guessed type int (*dword_1BB89C)(void);
// 1BB8A0: using guessed type int (*dword_1BB8A0)(_DWORD);
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB908: using guessed type int dword_1BB908;
// 1BBA28: using guessed type int dword_1BBA28;
// 1BBA34: using guessed type int mouseY_1BBA34;
// 1BBA38: using guessed type int mouseX_1BBA38;
// 1BBA3E: using guessed type int dword_1BBA3E;
// 1BBA46: using guessed type int dword_1BBA46;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (00125064) --------------------------------------------------------
int sub_125064(int a1)
{
  int v1; // kr00_4
  int result; // eax

  LOWORD(a1) = HIWORD(dword_1BBA52);
  v1 = a1;
  result = HIWORD(dword_1BBA52);
  switch ( HIWORD(dword_1BBA52) )
  {
    case 0:
      dword_1BB89C = (int (*)(void))sub_145B56;
      dword_1BB8A0 = (int (*)(_DWORD))sub_145BD2;
      dword_1BB898 = (int (*)(_DWORD))sub_145C4E;
      dword_1BB888 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD))sub_145CCA;
      dword_1B920C = (int (*)(_DWORD))sub_145D66;
      dword_1B9208 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD))sub_145DE2;
      dword_1B9210 = (int (*)(_DWORD))sub_145E5E;
      dword_1BB884 = (int)sub_145EDA;
      dword_1BB890 = (int)sub_145F56;
      break;
    case 1:
      dword_1BB89C = (int (*)(void))sub_145B75;
      dword_1BB8A0 = (int (*)(_DWORD))sub_145BF1;
      dword_1BB898 = (int (*)(_DWORD))sub_145C6D;
      dword_1BB888 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD))sub_145CF1;
      dword_1B920C = (int (*)(_DWORD))sub_145D85;
      dword_1B9208 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD))sub_145E01;
      dword_1B9210 = (int (*)(_DWORD))sub_145E7D;
      dword_1BB884 = (int)sub_145EF9;
      dword_1BB890 = (int)sub_145F75;
      break;
    case 2:
      dword_1BB89C = (int (*)(void))sub_145B94;
      dword_1BB8A0 = (int (*)(_DWORD))sub_145C10;
      dword_1BB898 = (int (*)(_DWORD))sub_145C8C;
      dword_1BB888 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD))sub_145D18;
      dword_1B920C = (int (*)(_DWORD))sub_145DA4;
      dword_1B9208 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD))sub_145E20;
      dword_1B9210 = (int (*)(_DWORD))sub_145E9C;
      dword_1BB884 = (int)sub_145F18;
      dword_1BB890 = (int)sub_145F94;
      break;
    case 3:
      dword_1BB89C = (int (*)(void))sub_145BB3;
      dword_1BB8A0 = (int (*)(_DWORD))sub_145C2F;
      dword_1BB898 = (int (*)(_DWORD))sub_145CAB;
      dword_1BB888 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD))sub_145D3F;
      dword_1B920C = (int (*)(_DWORD))sub_145DC3;
      dword_1B9208 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD))sub_145E3F;
      dword_1B9210 = (int (*)(_DWORD))sub_145EBB;
      dword_1BB884 = (int)sub_145F37;
      dword_1BB890 = (int)sub_145FB3;
      break;
    case 5:
      dword_1BB89C = (int (*)(void))CopyOffPageToVideo_1255DF;
      dword_1BB8A0 = (int (*)(_DWORD))sub_125814;
      dword_1BB898 = (int (*)(_DWORD))sub_12567F;
      dword_1BB888 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD))sub_126224;
      dword_1BB8A4 = (int (*)(_DWORD))sub_138C34;
      dword_1BB8A8 = (int (*)(_DWORD))sub_138C58;
      dword_1BB894 = (int (*)(void))sub_138C87;
      dword_1B920C = (int (*)(_DWORD))sub_144A91;
      dword_1B9208 = (int (*)(_DWORD, _DWORD, _DWORD, _DWORD))sub_144EAC;
      dword_1B9210 = (int (*)(_DWORD))sub_12439D;
      dword_1BB884 = (int)sub_1263FF;
      dword_1BB890 = (int)sub_12641A;
      dword_1BB88C = (int (*)(void))sub_138CB0;
      break;
    default:
      result = v1;
      break;
  }
  return result;
}
// 1B9208: using guessed type int (*dword_1B9208)(_DWORD, _DWORD, _DWORD, _DWORD);
// 1B920C: using guessed type int (*dword_1B920C)(_DWORD);
// 1B9210: using guessed type int (*dword_1B9210)(_DWORD);
// 1BB884: using guessed type int dword_1BB884;
// 1BB888: using guessed type int (*dword_1BB888)(_DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD);
// 1BB88C: using guessed type int (*dword_1BB88C)(void);
// 1BB890: using guessed type int dword_1BB890;
// 1BB894: using guessed type int (*dword_1BB894)(void);
// 1BB898: using guessed type int (*dword_1BB898)(_DWORD);
// 1BB89C: using guessed type int (*dword_1BB89C)(void);
// 1BB8A0: using guessed type int (*dword_1BB8A0)(_DWORD);
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BB8A8: using guessed type int (*dword_1BB8A8)(_DWORD);
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001252C2) --------------------------------------------------------
int sub_1252C2()
{
  if ( sub_145FD2() )
    return 5;
  else
    return -1;
}


//----- (00125300) --------------------------------------------------------
void sub_125300()
{
  switch ( HIWORD(dword_1BBA52) )
  {
    case 0:
      sub_145ADA();
      break;
    case 1:
      sub_145AF9();
      break;
    case 2:
      sub_145B18();
      break;
    case 3:
      sub_145B37();
      break;
    case 5:
      sub_146348();
      break;
    default:
      return;
  }
}
// 1BBA52: using guessed type int dword_1BBA52;


//----- (0012537D) --------------------------------------------------------
int AllocScreenBuffers_12537D(int a1, int a2)
{
  unsigned int v2; // edx
  int result; // eax

  offPage_1BB90C = PoolAlloc_110B89(a1 + 46);
  backPage_1BB8FC = PoolAlloc_110B89(a1 + 46);
  MemSet_127678((char *)offPage_1BB90C, dword_18453C, 0);
  v2 = MemSet_127678((char *)backPage_1BB8FC, dword_18453C, 0);
  dword_1BB908 = PoolAlloc_110B89(4 * a2);
  dword_1BB8C0 = PoolAlloc_110B89(4 * a2);
  MemSet_127678((char *)dword_1BB908, 4 * a2, 0);
  result = dword_1BB8C0;
  MemSet_127678((char *)dword_1BB8C0, 4 * a2, 0);
  return result;
}
// 18453C: using guessed type int dword_18453C;
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB908: using guessed type int dword_1BB908;
// 1BB90C: using guessed type int offPage_1BB90C;


//----- (0012542A) --------------------------------------------------------
int sub_12542A()
{
  int v1; // [esp+4h] [ebp-4h]

  switch ( HIWORD(dword_1BBA52) )
  {
    case 0:
      v1 = 512;
      break;
    case 1:
      v1 = 512;
      break;
    case 2:
      v1 = 512;
      break;
    case 3:
      v1 = 512;
      break;
    case 5:
      v1 = sub_1460C1();
      break;
    default:
      v1 = 512;
      break;
  }
  return v1;
}
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001254C0) --------------------------------------------------------
int sub_1254C0()
{
  int v1; // [esp+4h] [ebp-4h]

  switch ( HIWORD(dword_1BBA52) )
  {
    case 0:
      v1 = 1;
      break;
    case 1:
      v1 = 1;
      break;
    case 2:
      v1 = 1;
      break;
    case 3:
      v1 = 1;
      break;
    case 5:
      v1 = sub_1461F0();
      break;
    default:
      v1 = 1;
      break;
  }
  return v1;
}
// 1BBA52: using guessed type int dword_1BBA52;


//----- (001255DF) --------------------------------------------------------
// PORT (vlna 21): prezentace celeho obrazu (mode 5). Original kopiroval
// backbuffer offPage_1BB90C do VESA okna A0000 po 64KiB bankach: 4x64 + 44 KiB
// = 307200 B = presne 640x480 (MemCopyKb_138CE0 kopiruje "a3 << 10" bajtu!).
// "v2 += (int)sub_10000" byl IDA artefakt - konstanta 0x10000 (krok banky)
// prelozena jako adresa funkce. Na linearnim framebufferu portu je to jedno
// souvisle kopirovani; bankovaci volani dword_1BB8A4 (no-op) vynechana.
void *CopyOffPageToVideo_1255DF()
{
  // DIAG (vlna 21): jednorazove zalogovat cil/zdroj prezentace - hlaseny stav
  // "result=0, src=0xCD..." znamena volani pred initem nebo prepsany globall
  return MemCopyKb_138CE0((void *)videoPage_1BB910[0], (void *)offPage_1BB90C, 300);
}
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB910: using guessed type int videoPage_1BB910[];


//----- (0012567F) --------------------------------------------------------
// PORT (vlna 21): prezentace spinavych useku (mode 5). Tabulka dword_1BB8BC
// je posloupnost dvojic [preskocit, zkopirovat] v DWORDech, ukoncena -1.
// Original vedl zvlast offset v okne (wrap po 0x4000 DWORDech = 64 KiB banka,
// s prepnutim banky pres dword_1BB8A4) a zvlast offset ve zdroji; na
// linearnim framebufferu jsou oba offsety totozne a wrap odpada.
_DWORD *sub_12567F()
{
  _DWORD *result; // eax
  int v4; // [esp+14h] [ebp-2Ch] - index v tabulce
  int v7; // [esp+1Ch] [ebp-24h] - linearni offset v DWORDech
  int v10; // [esp+20h] [ebp-20h] - delka useku v DWORDech
  char *v14; // [esp+38h] [ebp-8h]
  int v15; // [esp+3Ch] [ebp-4h]

  v14 = (char *)videoPage_1BB910[0];
  v15 = offPage_1BB90C;
  {
    static int diagOnce;
    if ( !diagOnce ) { diagOnce = 1; PortDebug_Checkpoint("12567F.first_dst", (int)(intptr_t)v14); }
  }
  v7 = 0;
  v4 = 0;
  while ( 1 )
  {
    result = (_DWORD *)(dword_1BB8BC + 4 * v4);
    if ( *result == -1 )
      break;
    v7 += *result;
    v10 = *(_DWORD *)(dword_1BB8BC + 4 * (v4 + 1));
    MemCopyDwords_1276BD(&v14[4 * v7], (void *)(v15 + 4 * v7), v10);
    v7 += v10;
    v4 += 2;
  }
  return result;
}
// 1BB8BC: using guessed type int dword_1BB8BC;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB910: using guessed type int videoPage_1BB910[];


//----- (00125814) --------------------------------------------------------
// PORT (vlna 21): radkovy dirty-present (mode 5, 640x480 = 480 radku po
// 160 DWORDech). Tabulka dword_1BB908 ma 1 DWORD na radek: dolni word =
// prvni spinavy sloupec (DWORD index, -1 = cisty radek), horni word =
// posledni. Original delil obraz na 5 VESA bank a radky prechazejici
// hranici banky kopiroval napevno po kusech (offsety 0x10000/0x20000/
// 0x30000/0x40000; IDA je zkomolila na "sub_10000"/"loc_20000"). Na
// linearnim framebufferu staci jednotna smycka pres vsechny radky.
unsigned g_blitCount = 0; // PORT (wave 25r-4): blit sequence number, see Fill_128C32 diagnostics
void *sub_125814()
{
  // PORT (wave 25r-4): rate diagnostic, see PROGRESS.md wave 25r-4.
  g_blitCount++;
  int16_t v0; // ax
  void *result; // eax
  int i; // [esp+10h] [ebp-10h]
  int v6; // [esp+4h] [ebp-1Ch] - zacatek radku v DWORDech
  char *v17; // [esp+14h] [ebp-Ch]
  int v18; // [esp+18h] [ebp-8h]

  v17 = (char *)videoPage_1BB910[0];
  v18 = offPage_1BB90C;
  // PORT (wave 25r-6): at the MICRO PROSE -> cinematic transition (blit 49)
  // the original's framebuffer background becomes 0 while the port's stays
  // 255, even though the sub_138CEE dirty-rect marking is byte-for-byte
  // identical on both sides. Log both the SOURCE (back buffer) and the
  // DESTINATION (framebuffer) background plus the row-5 dirty span, so it is
  // clear whether the copy or its source is at fault.
  if ( g_blitCount >= 79 && g_blitCount <= 84 )
  {
    PortDebug_Checkpoint("125814.blit", (int)g_blitCount);
    PortDebug_Checkpoint("125814.src_backbuf_rect", *(uint8_t *)(uintptr_t)(v18 + 170 * 640 + 100));
    PortDebug_Checkpoint("125814.dst_framebuf_rect", (uint8_t)v17[170 * 640 + 100]);
    PortDebug_Checkpoint("125814.dirty_row5_start", *(int16_t *)(uintptr_t)(dword_1BB908 + 4 * 5));
    PortDebug_Checkpoint("125814.dirty_row5_end", *((int16_t *)(uintptr_t)(dword_1BB908 + 4 * 5) + 1));
  }
  result = 0;
  v6 = 0;
  for ( i = 0; i < 480; ++i )
  {
    v0 = *(_WORD *)(4 * i + dword_1BB908);
    if ( v0 != -1 )
      result = sub_1694D9(   /* 1.50 1258CB, 1258FC, 125930, 1259C6, 1259FD, 125A32, 125ACA, 125B01, 125B36, 125BCE, 125C05, 125C3A, 125CD2: sub_1694D9 (the port always clips) */
        &v17[4 * v0 + 4 * v6],
        (void *)(v18 + 4 * (v0 + v6)),
        (*(int *)(4 * i + dword_1BB908) >> 16) - v0 + 1);
    v6 += 160;
  }
  // PORT (wave 25r-4): sample the framebuffer HERE - this is the exact point
  // dosbox-x's `DUMPFRAME cond=eip:0x349814` samples the original, so the two
  // dumps compare like for like (see PortVga_CaptureBlit).
  /* wave 182: only the dirty rows reach the screen (0x125814), no full copy */
  PortVga_PresentScreen();
  PortVga_CaptureBlit((const void *)(uintptr_t)v18);
  return result;
}
// 1BB908: using guessed type int dword_1BB908;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB910: using guessed type int videoPage_1BB910[];


//----- (00125CE1) --------------------------------------------------------
int sub_125CE1()
{
  int result; // eax

  result = dword_1BB908;
  MemSet_127678((char *)dword_1BB908, 4 * screenHeight_184538, -1);
  return result;
}
// 1BB908: using guessed type int dword_1BB908;


//----- (00125D18) --------------------------------------------------------
int sub_125D18()
{
  int result; // eax

  result = dword_1BB8C0;
  MemSet_127678((char *)dword_1BB8C0, 4 * screenHeight_184538, -1);
  return result;
}
// 1BB8C0: using guessed type int dword_1BB8C0;


//----- (00125D4F) --------------------------------------------------------
// Dirty-rectangle flush (dword_1BBA28 == 3 path): for every row copies the
// dirty span [min..max column] from the secondary back buffer backPage_1BB8FC into
// the primary back buffer offPage_1BB90C (which the mode-5 present CopyOffPageToVideo_1255DF then
// blits to the screen). The per-row spans come from the table dword_1BB8C0
// (low word = first dirty column, high word = last, -1 = clean).
// PORT: the source (var_8) and destination base (var_4) are set from
// backPage_1BB8FC / offPage_1BB90C at the top of the original (Orion2.exe.asm,
// symbols shifted -0x8000: dword_1B38FC/dword_1B390C). Hex-Rays surfaced the
// source as v7 but dropped the [ebp-4] destination-base local, so sub_1694B7
// read it back as garbage *(ebp-4). Both are now explicit.
int sub_125D4F()
{
  int result; // eax
  int v1; // ebx
  void *v2; // eax
  int v3; // [esp+4h] [ebp-20h]
  int i; // [esp+10h] [ebp-14h]
  int v5; // [esp+14h] [ebp-10h]
  int v6; // [esp+18h] [ebp-Ch]
  int v7; // [esp+1Ch] [ebp-8h]
  int destBase = offPage_1BB90C; // [ebp-4] in the original

  v7 = backPage_1BB8FC;
  v5 = (HIDWORD(qword_184530) - (__CFSHL__(SHIDWORD(qword_184530) >> 31, 2) + 4 * (SHIDWORD(qword_184530) >> 31))) >> 2;
  v3 = 0;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= screenHeight_184538 )
      break;
    v6 = *(int16_t *)(dword_1BB8C0 + 4 * i);
    if ( v6 != -1 )
    {
      v1 = (*(int *)(4 * i + dword_1BB8C0) >> 16) - v6 + 1;
      // PORT (vlna 26 pokr. 46): CIL se pocita PRESNE STEJNE jako zdroj -
      // overeno v asm (Debug/diss/Orion2.exe.asm, sub_125D4F):
      //   mov edx,[var_20] / add edx,[var_C] / shl edx,2 / add edx,[var_8]  ; zdroj
      //   mov eax,[var_20] / add eax,[var_C] / shl eax,2 / add eax,[var_4]  ; cil
      //   call MemCopyDwords_1276BD
      // Zadne orezavani tam NENI a sub_1694B7 se odsud v originale VUBEC
      // nevola. Port ho tu mel navic a ten pri prekroceni rozsahu srazil
      // offset na 0, takze se spinavy pruh zkopiroval na ZACATEK obrazu -
      // presne projev "obcas se spatne vykresluje pozadi". Navic tim
      // vznikala neshoda mezi cilem a zdrojem.
      v2 = (void *)(destBase + 4 * (v6 + v3));
      if ( g_orion150 )   /* 1.50 125DFD..125E02: call sub_1694B7 (cave) - the destination is clipped to 640x480 */
      {
        int off = 4 * (v6 + v3);

        if ( off < 0 || off >= 0x4B000 || v1 < 0 || off + 4 * v1 >= 0x4B000 )
        {
          off = 0;
          v1 = 1;
        }
        v2 = (void *)(intptr_t)(destBase + off);
      }
      MemCopyDwords_1276BD(v2, (void *)(v7 + 4 * (v6 + v3)), v1);
    }
    v3 += v5;
  }
  return result;
}
// 184530: using guessed type int64_t qword_184530;
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB8FC: using guessed type int backPage_1BB8FC;
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB904: using guessed type int drawPage_1BB904;


//----- (00125E13) --------------------------------------------------------
int sub_125E13(int a1, int a2)
{
  int16_t v2; // ax
  int result; // eax
  int16_t v4; // ax
  int16_t v5; // ax
  int v6; // [esp+0h] [ebp-18h]

  v6 = a1 >> 2;
  if ( dword_1BBA28 == 2 )
  {
    v2 = *(_WORD *)(4 * a2 + dword_1BB908);
    if ( v2 == -1 )
    {
      *(_WORD *)(dword_1BB908 + 4 * a2) = v6;
      result = v6;
      *(_WORD *)(4 * a2 + dword_1BB908 + 2) = v6;
    }
    else if ( v2 <= v6 )
    {
      result = *(int *)(4 * a2 + dword_1BB908) >> 16;
      if ( result < v6 )
      {
        result = v6;
        *(_WORD *)(dword_1BB908 + 4 * a2 + 2) = v6;
      }
    }
    else
    {
      result = v6;
      *(_WORD *)(dword_1BB908 + 4 * a2) = v6;
    }
  }
  else
  {
    v4 = *(_WORD *)(4 * a2 + dword_1BB908);
    if ( v4 == -1 )
    {
      *(_WORD *)(dword_1BB908 + 4 * a2) = v6;
      *(_WORD *)(4 * a2 + dword_1BB908 + 2) = v6;
    }
    else if ( v4 <= v6 )
    {
      if ( *(int *)(4 * a2 + dword_1BB908) >> 16 < v6 )
        *(_WORD *)(dword_1BB908 + 4 * a2 + 2) = v6;
    }
    else
    {
      *(_WORD *)(dword_1BB908 + 4 * a2) = v6;
    }
    v5 = *(_WORD *)(4 * a2 + dword_1BB8C0);
    if ( v5 == -1 )
    {
      *(_WORD *)(dword_1BB8C0 + 4 * a2) = v6;
      result = v6;
      *(_WORD *)(4 * a2 + dword_1BB8C0 + 2) = v6;
    }
    else if ( v5 <= v6 )
    {
      result = *(int *)(4 * a2 + dword_1BB8C0) >> 16;
      if ( result < v6 )
      {
        result = v6;
        *(_WORD *)(dword_1BB8C0 + 4 * a2 + 2) = v6;
      }
    }
    else
    {
      result = v6;
      *(_WORD *)(dword_1BB8C0 + 4 * a2) = v6;
    }
  }
  return result;
}
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB908: using guessed type int dword_1BB908;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00125FFB) --------------------------------------------------------
int sub_125FFB(int a1, int a2, int a3)
{
  int16_t v3; // ax
  int result; // eax
  int16_t v5; // ax
  int16_t v6; // ax
  int v7; // [esp+0h] [ebp-18h]
  int v8; // [esp+0h] [ebp-18h]
  int v9; // [esp+4h] [ebp-14h]
  int v10; // [esp+8h] [ebp-10h]
  int v11; // [esp+8h] [ebp-10h]

  v7 = a1;
  v9 = a2;
  v10 = a3;
  if ( a1 < 0 )
    v7 = 0;
  if ( a2 < 0 )
    v9 = 0;
  if ( a3 >= HIDWORD(qword_184530) )
    v10 = HIDWORD(qword_184530) - 1;
  if ( v9 >= screenHeight_184538 )
    v9 = screenHeight_184538 - 1;
  v8 = v7 >> 2;
  v11 = v10 >> 2;
  if ( dword_1BBA28 == 2 )
  {
    v3 = *(_WORD *)(4 * v9 + dword_1BB908);
    if ( v3 == -1 )
    {
      *(_WORD *)(dword_1BB908 + 4 * v9) = v8;
      result = v11;
      *(_WORD *)(4 * v9 + dword_1BB908 + 2) = v11;
    }
    else
    {
      if ( v3 > v8 )
        *(_WORD *)(dword_1BB908 + 4 * v9) = v8;
      result = *(int *)(4 * v9 + dword_1BB908) >> 16;
      if ( result < v11 )
      {
        result = v11;
        *(_WORD *)(dword_1BB908 + 4 * v9 + 2) = v11;
      }
    }
  }
  else
  {
    v5 = *(_WORD *)(4 * v9 + dword_1BB908);
    if ( v5 == -1 )
    {
      *(_WORD *)(dword_1BB908 + 4 * v9) = v8;
      *(_WORD *)(4 * v9 + dword_1BB908 + 2) = v11;
    }
    else
    {
      if ( v5 > v8 )
        *(_WORD *)(dword_1BB908 + 4 * v9) = v8;
      if ( *(int *)(4 * v9 + dword_1BB908) >> 16 < v11 )
        *(_WORD *)(dword_1BB908 + 4 * v9 + 2) = v11;
    }
    v6 = *(_WORD *)(4 * v9 + dword_1BB8C0);
    if ( v6 == -1 )
    {
      *(_WORD *)(dword_1BB8C0 + 4 * v9) = v8;
      result = v11;
      *(_WORD *)(4 * v9 + dword_1BB8C0 + 2) = v11;
    }
    else
    {
      if ( v6 > v8 )
        *(_WORD *)(dword_1BB8C0 + 4 * v9) = v8;
      result = *(int *)(4 * v9 + dword_1BB8C0) >> 16;
      if ( result < v11 )
      {
        result = v11;
        *(_WORD *)(dword_1BB8C0 + 4 * v9 + 2) = v11;
      }
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 184536: using guessed type int dword_184536;
// 1BB8C0: using guessed type int dword_1BB8C0;
// 1BB908: using guessed type int dword_1BB908;
// 1BBA28: using guessed type int dword_1BBA28;


//----- (00126224) --------------------------------------------------------
int sub_126224( int a1, int a2, int a3, int a4)
{
  int result; // eax
  int j; // [esp+2Ch] [ebp-38h]
  int v6; // [esp+30h] [ebp-34h]
  int v7; // [esp+34h] [ebp-30h]
  int v8; // [esp+3Ch] [ebp-28h]
  int v9; // [esp+40h] [ebp-24h]
  int v10; // [esp+44h] [ebp-20h]
  int v11; // [esp+48h] [ebp-1Ch]
  int v12; // [esp+4Ch] [ebp-18h]
  int i; // [esp+50h] [ebp-14h]
  int16_t v14; // [esp+54h] [ebp-10h]
  int16_t v15; // [esp+58h] [ebp-Ch]
  int16_t v16; // [esp+5Ch] [ebp-8h]
  int v17; // [esp+5Ch] [ebp-8h]
  int16_t v18; // [esp+60h] [ebp-4h]
  int v19; // [esp+60h] [ebp-4h]

  v18 = a1;
  v15 = a2;
  v16 = a3;
  v14 = a4;
  v11 = videoPage_1BB910;
  v9 = offPage_1BB90C;
  v10 = 5 * (dword_1BBA64 >> 16);
  if ( a1 < 0 )
    v18 = 0;
  if ( a2 < 0 )
    v15 = 0;
  if ( a3 >= HIDWORD(qword_184530) )
    v16 = (int16_t)HIDWORD(qword_184530) - 1;
  if ( a4 >= screenHeight_184538 )
    v14 = (int16_t)screenHeight_184538 - 1;
  v19 = v18 >> 2;
  v17 = v16 >> 2;
  v7 = ((HIDWORD(qword_184530)
       - (__CFSHL__(HIDWORD(qword_184530) >> 31, 2)
        + 4 * (HIDWORD(qword_184530) >> 31))) >> 2)
     - ((int16_t)v17
      - (int16_t)v19
      + 1);
  v8 = (int16_t)v19
     + ((HIDWORD(qword_184530) * v15
       - (__CFSHL__((HIDWORD(qword_184530) * v15) >> 31, 2)
        + 4 * ((HIDWORD(qword_184530) * v15) >> 31))) >> 2);
  v12 = v8 % 0x4000;
  v6 = (v8 - (__CFSHL__(v8 >> 31, 14) + (v8 >> 31 << 14))) >> 14;
  dword_1BB8A4(v6 + v10);
  for ( i = v15; ; ++i )
  {
    result = v14;
    if ( v14 < i )
      break;
    for ( j = (int16_t)v19; (int16_t)v17 >= j; ++j )
    {
      *(_DWORD *)(v11 + 4 * v12++) = *(_DWORD *)(v9 + 4 * v8++);
      if ( v12 >= 0x4000 )
      {
        dword_1BB8A4(++v6 + v10);
        v12 -= 0x4000;
      }
    }
    v12 += v7;
    v8 += v7;
    if ( v12 >= 0x4000 )
    {
      dword_1BB8A4(++v6 + v10);
      v12 -= 0x4000;
    }
  }
  return result;
}
// 184532: using guessed type int dword_184532;
// 184536: using guessed type int dword_184536;
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BB90C: using guessed type int offPage_1BB90C;
// 1BB910: using guessed type int videoPage_1BB910;
// 1BBA64: using guessed type int dword_1BBA64;


//----- (001263FF) --------------------------------------------------------
int sub_1263FF()
{
  return dword_1BB88C();
}
// 1BB88C: using guessed type int (*dword_1BB88C)(void);


//----- (0012641A) --------------------------------------------------------
int sub_12641A()
{
  return dword_1BB8A4(*(int *)((char *)&dword_1BBA2C + 2) >> 16);
}
// 1BB8A4: using guessed type int (*dword_1BB8A4)(_DWORD);
// 1BBA2C: using guessed type int dword_1BBA2C;


