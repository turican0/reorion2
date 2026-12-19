#include "orion_common.h"

// PORT (vlna 26 pokr. 38): vsechny vyskyty
//     *(int *)((char *)&dword_1B3E0A + 2) >> 16
// nahrazeny primo `numFields_1B3E0E`. V originale lezi `dword_1B3E0A`
// (0x1B3E0A..0x1B3E0D) a `numFields_1B3E0E` (0x1B3E0E) tesne za sebou, takze ten
// vyraz cetl pres jejich hranici a horni pulka BYLA prave `numFields_1B3E0E` =
// poradi okna. V portu to ale zavisi na tom, jak si globaly posklad�
// prekladac - a index oken se tim rozjel: zmereno 9 oken, z toho 8 melo na
// +44 nulovy ukazatel na zdroj, takze se jejich blit zahodil a pozadi menu
// zmizelo.

/* Adresni rozsah: 0x10CE64 - 0x11A2C8  (200 funkci) */

//----- (001101F0) --------------------------------------------------------
int sub_1101F0(int a1, int a2, int a3, int a4)
{
  int result; // eax
  _WORD v5[384]; // [esp+0h] [ebp-41Ch] BYREF
  _BYTE v6[4]; // [esp+300h] [ebp-11Ch] BYREF
  int16_t v7; // [esp+304h] [ebp-118h]
  int16_t v8; // [esp+306h] [ebp-116h]
  int16_t v9; // [esp+308h] [ebp-114h]
  int16_t v10; // [esp+30Ah] [ebp-112h]
  int16_t v11; // [esp+30Ch] [ebp-110h]
  int16_t v12; // [esp+30Eh] [ebp-10Eh]
  _BYTE v13[50]; // [esp+310h] [ebp-10Ch] BYREF
  int16_t v14; // [esp+342h] [ebp-DAh]
  int16_t v15; // [esp+344h] [ebp-D8h]
  int16_t v16; // [esp+346h] [ebp-D6h]
  int16_t v17; // [esp+348h] [ebp-D4h]
  _BYTE v18[54]; // [esp+34Ah] [ebp-D2h] BYREF
  char v19[32]; // [esp+380h] [ebp-9Ch] BYREF
  _BYTE v20[28]; // [esp+3A0h] [ebp-7Ch] BYREF
  /* wave 182: v21..v23 are one 28-byte record in the frame (ebp-60h) */
  _BYTE blk1101F0_v21[28];
#define v21 (*(int *)(blk1101F0_v21 + 0))
#define v22 (*(int *)(blk1101F0_v21 + 4))
#define v23 (*(int *)(blk1101F0_v21 + 12))
  _BYTE v24[16]; // [esp+3D8h] [ebp-44h] BYREF
  int v25; // [esp+3E8h] [ebp-34h]
  int j; // [esp+3ECh] [ebp-30h]
  unsigned int i; // [esp+3F4h] [ebp-28h]
  int v28; // [esp+3FCh] [ebp-20h]
  int v29; // [esp+404h] [ebp-18h]
  uint8_t v30; // [esp+40Ch] [ebp-10h]
  _BYTE v31[8]; // [esp+410h] [ebp-Ch] BYREF
  _BYTE v32[4]; // [esp+418h] [ebp-4h] BYREF

  result = IsMemPoolReady_110B5C();
  if ( (int16_t)result != 1 )
  {
    byte_1B922A = 1;
    ((int(*)())(void*)dword_1B9208)();
    sub_123A30();
    v29 = 0;
    strcpy(v19, "SCR00.PCX");
    while ( FindMoxSetPath_1114D7(v19, v5) )
    {
      if ( ++v29 >= 10 )
      {
        itoa(v29, v5, 10, a4);
      }
      else
      {
        v5[0] = word_17A40A;
        itoa(v29, v24, 10, a4);
        strcat(v5, v24);
      }
      strcpy(v19, "SCR");
      strcat(v19, v5);
      strcat(v19, aPcx);
    }
    v25 = fopen(v19, aWb_4);
    memset(v20, 0, sizeof(v20));
    memset(&v21, 0, 28);
    v21 = 20229;
    LOBYTE(v22) = 1;
    int386(16, &v21, v20);
    v30 = v20[12];
    v28 = 5 * (dword_1BBA64 >> 16);
    dword_1BB8A8(v28);
    v6[0] = 10;
    v6[1] = 5;
    v6[2] = 1;
    v6[3] = 8;
    v7 = 0;
    v8 = 0;
    v9 = 639;
    v10 = 479;
    v11 = 640;
    v12 = 480;
    memset(v13, 0, 48);
    v13[48] = 0;
    v13[49] = 1;
    v14 = 640;
    v15 = 0;
    v16 = 0;
    v17 = 0;
    memset(v18, 0, sizeof(v18));
    fwrite(v6, 128, 1, v25);
    for ( i = 0; i < (unsigned int)sub_10000; i += v31[0] & 0x3F )
    {
      v31[0] = 1;
      v32[0] = *(_BYTE *)(i + videoPage_1BB910[0]);
      while ( v32[0] == *(_BYTE *)(v31[0] + i + videoPage_1BB910[0])
           && i + v31[0] < (unsigned int)sub_10000
           && v31[0] < 0x3Fu
           && (i + v31[0]) % 0x280 )
        ++v31[0];
      if ( v31[0] > 1u || (v32[0] & 0xC0) == 0xC0 )
      {
        v31[0] |= 0xC0u;
        fwrite(v31, 1, 1, v25);
        fwrite(v32, 1, 1, v25);
      }
      else
      {
        fwrite(v32, 1, 1, v25);
        v31[0] |= 0xC0u;
      }
    }
    dword_1BB8A8(++v28);
    for ( i = 0; i < (unsigned int)sub_10000; i += v31[0] & 0x3F )
    {
      v31[0] = 1;
      v32[0] = *(_BYTE *)(i + videoPage_1BB910[0]);
      while ( v32[0] == *(_BYTE *)(v31[0] + i + videoPage_1BB910[0])
           && i + v31[0] < (unsigned int)sub_10000
           && v31[0] < 0x3Fu
           && (i + 256 + v31[0]) % 0x280 )
        ++v31[0];
      if ( v31[0] > 1u || (v32[0] & 0xC0) == 0xC0 )
      {
        v31[0] |= 0xC0u;
        fwrite(v31, 1, 1, v25);
        fwrite(v32, 1, 1, v25);
      }
      else
      {
        fwrite(v32, 1, 1, v25);
        v31[0] |= 0xC0u;
      }
    }
    dword_1BB8A8(++v28);
    for ( i = 0; i < (unsigned int)sub_10000; i += v31[0] & 0x3F )
    {
      v31[0] = 1;
      v32[0] = *(_BYTE *)(i + videoPage_1BB910[0]);
      while ( v32[0] == *(_BYTE *)(v31[0] + i + videoPage_1BB910[0])
           && i + v31[0] < (unsigned int)sub_10000
           && v31[0] < 0x3Fu
           && (i + 512 + v31[0]) % 0x280 )
        ++v31[0];
      if ( v31[0] > 1u || (v32[0] & 0xC0) == 0xC0 )
      {
        v31[0] |= 0xC0u;
        fwrite(v31, 1, 1, v25);
        fwrite(v32, 1, 1, v25);
      }
      else
      {
        fwrite(v32, 1, 1, v25);
        v31[0] |= 0xC0u;
      }
    }
    dword_1BB8A8(++v28);
    for ( i = 0; i < (unsigned int)sub_10000; i += v31[0] & 0x3F )
    {
      v31[0] = 1;
      v32[0] = *(_BYTE *)(i + videoPage_1BB910[0]);
      while ( v32[0] == *(_BYTE *)(v31[0] + i + videoPage_1BB910[0])
           && i + v31[0] < (unsigned int)sub_10000
           && v31[0] < 0x3Fu
           && (i + 768 + v31[0]) % 0x280 )
        ++v31[0];
      if ( v31[0] > 1u || (v32[0] & 0xC0) == 0xC0 )
      {
        v31[0] |= 0xC0u;
        fwrite(v31, 1, 1, v25);
        fwrite(v32, 1, 1, v25);
      }
      else
      {
        fwrite(v32, 1, 1, v25);
        v31[0] |= 0xC0u;
      }
    }
    dword_1BB8A8(++v28);
    for ( i = 0; i < 0xB000; i += v31[0] & 0x3F )
    {
      v31[0] = 1;
      v32[0] = *(_BYTE *)(i + videoPage_1BB910[0]);
      while ( v32[0] == *(_BYTE *)(v31[0] + i + videoPage_1BB910[0])
           && i + v31[0] < 0xB000
           && v31[0] < 0x3Fu
           && (i + 1024 + v31[0]) % 0x280 )
        ++v31[0];
      if ( v31[0] > 1u || (v32[0] & 0xC0) == 0xC0 )
      {
        v31[0] |= 0xC0u;
        fwrite(v31, 1, 1, v25);
        fwrite(v32, 1, 1, v25);
      }
      else
      {
        fwrite(v32, 1, 1, v25);
        v31[0] |= 0xC0u;
      }
    }
    for ( j = 0; j < 256; ++j )
    {
      *((_BYTE *)v5 + 3 * j) = 4 * byte_1BB359[4 * j];
      *((_BYTE *)v5 + 3 * j + 1) = 4 * byte_1BB35A[4 * j];
      *((_BYTE *)&v5[1] + 3 * j) = 4 * byte_1BB35B[4 * j];
    }
    v31[0] = 12;
    fwrite(v31, 1, 1, v25);
    fwrite(v5, 768, 1, v25);
    fclose(v25);
    sub_123A64();
    Beep_110AFC();
    memset(v20, 0, sizeof(v20));
    memset(&v21, 0, 28);
    v21 = 20229;
    v22 = 0;
    v23 = v30;
    result = int386(16, &v21, v20);
    byte_1B922A = 0;
  }
  return result;
#undef v21
#undef v22
#undef v23
}
// 10000: using guessed type void sub_10000();
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 129CAB: using guessed type int fwrite(_DWORD, _DWORD, _DWORD, _DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 17A40A: using guessed type int16_t word_17A40A;
// 1B9208: using guessed type int (*dword_1B9208)(void);
// 1B922A: using guessed type char byte_1B922A;
// 1BB8A8: using guessed type int (*dword_1BB8A8)(_DWORD);
// 1BB910: using guessed type int videoPage_1BB910[];
// 1BBA64: using guessed type int dword_1BBA64;


//----- (00110AFC) --------------------------------------------------------
int Beep_110AFC()
{
  int v0; // eax

  sound(110);
  v0 = j___delay(250);
  return nosound(v0);
}
// 13F270: using guessed type int sound(_DWORD);
// 13F2BA: using guessed type int nosound(_DWORD);
// 13F2CC: using guessed type int j___delay(_DWORD);


//----- (00110B34) --------------------------------------------------------
void MarkMemPoolReady_110B34()
{
  flagMemPoolReady_184374 = 1;
}
// 184374: using guessed type int16_t flagMemPoolReady_184374;


//----- (00110B5C) --------------------------------------------------------
int16_t IsMemPoolReady_110B5C()
{
  return flagMemPoolReady_184374;
}
// 184374: using guessed type int16_t flagMemPoolReady_184374;


//----- (00110B89) --------------------------------------------------------
// Zonovy alokator: pred kazdy blok si predsadi 12bajtovou hlavicku
// (rezervovana velikost, puvodni pozadovana velikost a1, priznak) a vrati
// ukazatel AZ ZA ni. a1 = pozadovana velikost v bajtech, a2 = kontext,
// ktery se nepouziva primo tady, jen se predava dal do zalozni cesty a
// do chyboveho hlaseni (viz PoolAllocFallback_110C62 / PoolAllocAbort_110EC3).
// POZOR - drobna oprava: puvodni radek "alignedSize = a1;" odkazoval na
// neexistujici promennou "a1" (pozustatek po prejmenovani parametru na
// "size"); opraveno na "alignedSize = size;" (stejne jako v analogicke
// PoolAllocFallback_110C62 nize) - funkcne jde o totez, co bylo zjevne
// zamysleno, jinak by se to vubec neprelozilo.
PoolMemType* PoolAlloc_110B89(int size)
{
  int alignedSize = size;
  if ( (size & 3) != 0 )
      alignedSize = 4 * (size >> 2) + 4;              // zarovnani na nasobek 4 nahoru
  PoolMemType* header = PoolRawAlloc_110DFE(alignedSize + sizeof(PoolMemHeader));
  if ( !header)
      header = PoolAllocFallback_110C62(alignedSize + sizeof(PoolMemHeader));
  if ( !header)
    PoolAllocAbort_110EC3(size);       // noreturn - dale se nepokracuje
  header->header.reservedSize = 0;
  header->header.requestedSize = size;
  header->header.flags = 0;
  return header + 1;               // +1 = +sizeof(PoolMemType) = +12 bajtu = presne na data
}


//----- (00110C29) --------------------------------------------------------
// a1 ukazuje AZ ZA hlavicku (viz vyse) - skutecna hlavicka je tedy na
// (a1 - 1) tohoto typu.
int GetBlockRequestedSize_110C29(PoolMemType *a1)
{
  return (a1 - 1)->header.requestedSize;
}


//----- (00110C62) --------------------------------------------------------
// Zalozni cesta PoolAlloc_110B89: stejna hlavicka jako u nej, ale bloku
// se ziskava pres sub_110E36 (DPMI/port-memory "near heap" nahrada)
// misto primeho nmalloc.
PoolMemType* PoolAllocFallback_110C62(int size)
{
  int alignedSize = size;
  if ( (size & 3) != 0 )
      alignedSize = 4 * (size >> 2) + 4;
  PoolMemType* header = (PoolMemType *)sub_110E36(alignedSize + sizeof(PoolMemHeader));
  if ( !header)
    PoolAllocAbort_110EC3(size);       // noreturn - dale se nepokracuje
  header->header.reservedSize = 0;
  header->header.requestedSize = size;
  header->header.flags = 0;
  return header + 1;
}


//----- (00110CEE) --------------------------------------------------------
PoolMemType *AllocateFirstBlock_110CEE(PoolMemType *a1, int a2)
{
  (a1 - 1)->header.reservedSize = 0;
  return AllocateNextBlock_110D3C(a1, a2);
}


//----- (00110D3C) --------------------------------------------------------
// Sub-alokator: carve nova "pod-hlavicka+data" uvnitr bloku, na ktery
// ukazuje a1 (a1 - 1 = vnejsi hlavicka tohoto bloku, ktera si v
// reservedSize pamatuje, kolik bajtu od zacatku "a1" uz je vyuzito).
PoolMemType *AllocateNextBlock_110D3C(PoolMemType *a1, int a2)
{
  PoolMemType *v3; // [esp+8h] [ebp-14h]
  PoolMemType *v4; // [esp+10h] [ebp-Ch]
  int v5; // [esp+14h] [ebp-8h]

  v5 = a2;
  if ( (a2 & 3) != 0 )
    v5 = 4 * (a2 >> 2) + 4;
  v4 = a1 - 1;
  if ( v5 + v4->header.reservedSize + 12 > v4->header.requestedSize )
    AbortBlockTooSmall_110F3A(a2, a2 + v4->header.reservedSize - v4->header.requestedSize, v4->header.requestedSize);
  v3 = (PoolMemType *)((uint8_t *)a1 + v4->header.reservedSize);
  v4->header.reservedSize += v5 + 12;
  v3->header.reservedSize = 0;
  v3->header.requestedSize = a2;
  v3->header.flags = 0;
  return v3 + 1;
}


//----- (00110DFE) --------------------------------------------------------
// "Rychla cesta" PoolAlloc_110B89: primy obal nad nmalloc/PortMemory_Alloc,
// bez zalozni logiky. DULEZITA OPRAVA: puvodne vracelo `int` (dekompilator
// pouzil odhadnuty typ "int nmalloc(_DWORD)"), cimz se na x64 orezaval
// horni polovina skutecneho ukazatele vraceneho z nmalloc (void*) - vsechna
// volajici mista jej pak stejne pretypovavala zpet na _DWORD*, takze slo o
// tichou ztratu horni 32bitove casti adresy. Ted se vraci rovnou ukazatel.
PoolMemType *PoolRawAlloc_110DFE(int a1)
{
  return (PoolMemType *)nmalloc(a1);
}


//----- (00110E36) --------------------------------------------------------
// Puvodne alokace DOS real-mode pameti pres DPMI 0x0100 (ALLOCATE DOS
// MEMORY BLOCK, INT 31h): prevede bajty na paragrafy (16 B), vrati
// 16*segment = linearni adresu bloku POD 1 MiB. Hra ji pouziva primo
// (sub_113E08: 8KiB buffer, jehoz adresu deli 16 zpet na "segment") i
// jako zalozni cestu PoolAlloc_110B89/PoolAllocFallback_110C62.
// VLNA 11 - PORT: zadny real mode neexistuje; puvodni telo s int386
// stubem cetlo NEINICIALIZOVANY vystupni buffer (v3[6]) a vracelo bud
// falesne selhani (-> "Insufficient Memory!" a drive nekonecna sonda
// GetLinearSpaceFree_110FE7) nebo nahodny "ukazatel" (-> pad v sub_113E08). Ted se
// alokuje bezny blok z rozpoctu port_memory. malloc na x64 vraci
// 16-zarovnane bloky, takze prevod adresa>>4 a zpet 16*(addr>>4), ktery
// volajici delaji, funguje. POZOR: 16bit "segment" (word_1B0700 v
// sub_113E08) se pri adresach nad 1 MiB orizne - smi se pouzivat jen
// pro real-mode sluzby, ktere v portu neexistuji.
// Puvodni dekompilovane telo (pro srovnani):
//   v4 = (a1 & 0xF) ? (a1 >> 4) + 1 : a1 >> 4;  // bajty -> paragrafy
//   if ( v4 > 0xFFFF ) return 0;                 // DOS blok max ~1 MiB
//   v2[0] = 256; v2[1] = v4;                     // DPMI fn 0x0100
//   int386(49, v2, v3);                          // INT 31h
//   return v3[6] ? 0 : 16 * v3[0];               // CF ? chyba : 16*segment
int sub_110E36(int a1)
{
  if ( a1 < 0 || ((a1 + 15) >> 4) > 0xFFFF )     // stejny limit jako original
    return 0;
  return (int)(intptr_t)PortMemory_Alloc((unsigned int)a1);
}


//----- (00110EC3) --------------------------------------------------------
// Fatalni chyba "dosla pamet" - vypise diagnostiku a ukonci proces.
// V .asm oznaceno primo jako "noreturn" (viz sub_110EC3+... XREFs);
// puvodne dekompilovano jako exit(1, a2) se dvema parametry - overeno
// v .asm (viz sub_110EC3+... "mov eax, 1 / call exit_"), ze se reálně
// preda jen EAX=1: a2 byl falesny druhy parametr z chybneho odhadu
// dekompilatoru (zbytek "zivy" v EDX pri volani), skutecny exit() bere
// jen jeden int. Opraveno na exit(1).
void PoolAllocAbort_110EC3(int size)
{
  PortDebug_Checkpoint("110EC3.attempted_bytes", size); // kolik chtel alokovat
  ShutdownSystems_113DBD();
  printf("Insufficient Memory!\n\n");
  printf("Attempted to allocate %d bytes\n", size);
  printf("Linear space remaining %d bytes\n", GetLinearSpaceFree_110FE7());
  printf("Dos space remaining %d bytes\n", GetDosSpaceFree_111090());
  exit(1);
}
// 13F2D1: using guessed type _DWORD printf(char *, ...);


//----- (00110F3A) --------------------------------------------------------
void AbortBlockTooSmall_110F3A(int a1, int a2, int a3)
{
  ShutdownSystems_113DBD();
  printf("Unable to Allocate %d bytes (short by %d bytes) in a block size of %d!\n\n", a1, a2, a3);
  exit(1);
}
// 13F2D1: using guessed type _DWORD printf(char *, ...);


//----- (00110F89) --------------------------------------------------------
unsigned int GetFreeMemoryKb_110F89()
{
  int v0; // eax
  int v1; // eax
  _DWORD v3[15]; // [esp+0h] [ebp-7Ch] BYREF
  _BYTE v4[28]; // [esp+3Ch] [ebp-40h] BYREF
  _DWORD v5[8]; // [esp+58h] [ebp-24h] BYREF

  memset(v3, 0, sizeof(v3));
  v5[0] = 1280;
  v5[5] = v3;
  v0 = int386(49, v5, v4);
  v1 = memavl(v0);
  return (unsigned int)(v3[0] + v1) >> 10;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);
// 13F322: using guessed type int memavl(_DWORD);


//----- (00110FE7) --------------------------------------------------------
// "Linear space remaining" (vola se jen z chyboveho hlaseni PoolAllocAbort_110EC3):
// klasicka Watcom sonda volne pameti - alokovala rostouci bloky (po 8 KiB,
// pak po 1 KiB), dokud nmalloc neselhal, a vratila memavl() + posledni
// velikost. VLNA 11 - PORT: presne tady se port zasekaval, ze DVOU duvodu:
//  1) bez emulovaneho rozpoctu pameti (viz port_memory.h) moderni malloc
//     prakticky NEselze -> smycka rostla donekonecna;
//  2) i s rozpoctem je sonda nepouzitelne pomala v Debug buildu - CRT
//     vyplnuje kazdy alokovany blok vzorem 0xCD, takze sonda 8KiB krokem
//     az k 32 MiB znamena ~64 GB zapisu do pameti (na DOSu nmalloc nic
//     nevyplnoval, proto byl original okamzity).
// Port zna volnou pamet primo (memavl = zbytek rozpoctu), takze sondovat
// neni co - vysledek je tentyz udaj, ktery sonda pracne merila. Funkce
// se pouziva jen pro vypis cisla v chybovem hlaseni pred exit(1).
// Puvodni dekompilovane telo (pro srovnani):
//   v2 = 0x2000; v3 = nmalloc(0x2000); nfree(v3);
//   while (v3) { v2 += 0x2000; v3 = nmalloc(v2); nfree(v3); }      // hrube nahoru
//   do { v2 += 1024; v4 = nmalloc(v2); v0 = nfree(v4); } while(v4); // podezrele - roste
//     // NAD uz selhavsi velikost (original mel mozna v2 -= ..., bisekci);
//     // nejde overit pasivnim behem originalu - vetev bezi jen pri
//     // skutecnem nedostatku pameti
//   return memavl(v0) + v2;
int GetLinearSpaceFree_110FE7()
{
  PortDebug_Checkpoint("GetLinearSpaceFree_110FE7.enter", 0); // = jsme v chybove vetvi!
  return memavl();
}
// 13CAF6: using guessed type int nfree(_DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 13F322: using guessed type int memavl(_DWORD);


//----- (00111090) --------------------------------------------------------
int GetDosSpaceFree_111090()
{
  _DWORD v1[7]; // [esp+0h] [ebp-44h] BYREF
  _BYTE v2[12]; // [esp+1Ch] [ebp-28h] BYREF
  int v3; // [esp+28h] [ebp-1Ch]
  int v4; // [esp+34h] [ebp-10h]
  int v5; // [esp+38h] [ebp-Ch]
  int i; // [esp+3Ch] [ebp-8h]

  for ( i = 1; ; i += 64 )
  {
    if ( i >= 64000 )
      return -1000;
    v1[0] = 256;
    v1[1] = i;
    int386(49, v1, v2);
    v5 = v3;
    if ( v4 )
      break;
    v1[0] = 257;
    v1[3] = v5;
    int386(49, v1, v2);
  }
  return (i - 1 - (__CFSHL__((i - 1) >> 31, 6) + ((i - 1) >> 31 << 6))) >> 6;
}
// 13F253: using guessed type int int386(_DWORD, _DWORD, _DWORD);


//----- (00111131) --------------------------------------------------------
_DWORD *PoolAllocNoHeader_111131(int a1, int a2)
{
  _DWORD *v4; // [esp+4h] [ebp-8h]

  v4 = (_DWORD *)PoolRawAlloc_110DFE(a1);
  if ( !v4 )
    v4 = (_DWORD *)PoolAllocFallback_110C62(a1);
  if ( !v4 )
    PoolAllocAbort_110EC3(a1);       // noreturn - dale se nepokracuje
  return v4;
}


//----- (00111188) --------------------------------------------------------
_DWORD *TryAllocateFirstBlock_111188(int a1, int a2)
{
  *(_DWORD *)(a1 - 12) = 0;
  return TryAllocateNextBlock_1111D6(a1, a2);
}


//----- (001111D6) --------------------------------------------------------
_DWORD *TryAllocateNextBlock_1111D6(int a1, int a2)
{
  _DWORD *v3; // [esp+8h] [ebp-14h]
  _DWORD *v4; // [esp+10h] [ebp-Ch]
  int v5; // [esp+14h] [ebp-8h]

  v5 = a2;
  if ( (a2 & 3) != 0 )
    v5 = 4 * (a2 >> 2) + 4;
  v4 = (_DWORD *)(a1 - 12);
  if ( v5 + *(_DWORD *)(a1 - 12) > *(_DWORD *)(a1 - 12 + 4) )
    return 0;
  v3 = (_DWORD *)(*v4 + a1);
  *v4 += v5;
  *v3 = 0;
  v3[1] = a2;
  v3[2] = 0;
  return v3;
}


//----- (0011127C) --------------------------------------------------------
_DWORD *SaveBlockUsage_11127C(int a1)
{
  _DWORD *result; // eax

  result = (_DWORD *)(a1 - 12);
  result[2] = *result;
  return result;
}


//----- (001112B4) --------------------------------------------------------
_DWORD *RestoreBlockUsage_1112B4(int a1)
{
  _DWORD *result; // eax

  result = (_DWORD *)(a1 - 12);
  *result = result[2];
  return result;
}


//----- (001112EC) --------------------------------------------------------
int MarkBlock_1112EC(int a1, int a2)
{
  int result; // eax

  if ( dword_184378 >= 40 )
    ExitWithMessage_126487(aMarkBlockStack, a2);
  dword_1AD6C4[2 * dword_184378] = a1;
  result = *(_DWORD *)(a1 - 12);
  dword_1AD6C8[2 * dword_184378++] = *(_DWORD *)(a1 - 12);
  return result;
}
// 184378: using guessed type int dword_184378;
// 1AD6C4: using guessed type int dword_1AD6C4[];
// 1AD6C8: using guessed type int dword_1AD6C8[79];


//----- (001113CC) --------------------------------------------------------
_DWORD *ReleaseBlock_1113CC(int a1, int a2)
{
  _DWORD *result; // eax

  if ( dword_184378 <= 0 )
    ExitWithMessage_126487(aMarkBlockStack_0, a2);
  --dword_184378;
  result = (_DWORD *)(dword_1AD6C4[2 * dword_184378] - 12);
  *result = dword_1AD6C8[2 * dword_184378];
  return result;
}
// 184378: using guessed type int dword_184378;
// 1AD6C4: using guessed type int dword_1AD6C4[];
// 1AD6C8: using guessed type int dword_1AD6C8[79];


//----- (00111499) --------------------------------------------------------
int GetRemainingBlockSpace_111499(int a1)
{
  return *(_DWORD *)(a1 - 12 + 4) - *(_DWORD *)(a1 - 12);
}


//----- (001114D7) --------------------------------------------------------
int FindMoxSetPath_1114D7(_BYTE *a1, _BYTE *a2)
{
  int v3; // [esp+8h] [ebp-8h]

  if ( *a1 )
    v3 = unknown_libname_1(a1, 0, &fileSizeInfo_1AD828);
  else
    v3 = unknown_libname_2(&fileSizeInfo_1AD828);
  if ( v3 )
  {
    *a2 = 0;
    return 0;
  }
  else
  {
    strcpy(a2, fileSizeInfo_1AD828.name);
    return 1;
  }
}
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);
// 139A69: using guessed type int unknown_libname_2(_DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (00111610) --------------------------------------------------------
int GetFileSize_111610(int a1)
{
  if ( unknown_libname_1(a1, 0, &fileSizeInfo_1AD828) )
    return 0;
  else
    return fileSizeInfo_1AD828.size;
}
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);
// 1AD842: using guessed type int dword_1AD842;


//----- (00111660) --------------------------------------------------------
int *GetFileDateTime_111660(int a1)
{
  if ( unknown_libname_1(a1, 0, &fileSizeInfo_1AD828) )
    return 0;
  dword_1AD818 = ((fileSizeInfo_1AD828.date & 0xFE00) >> 9) + 1980;
  dword_1AD814 = ((fileSizeInfo_1AD828.date & 0x1E0) >> 5) - 1;
  dword_1AD810 = fileSizeInfo_1AD828.date & 0x1F;
  dword_1AD80C = (fileSizeInfo_1AD828.time & 0xF800) >> 11;
  dword_1AD808 = (fileSizeInfo_1AD828.time & 0x7E0) >> 5;
  dword_1AD804 = 2 * (fileSizeInfo_1AD828.time & 0x1F);
  dword_1AD81C = 0;
  dword_1AD820 = 0;
  dword_1AD824 = 0;
  return &dword_1AD804;
}
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);
// 1AD804: using guessed type int dword_1AD804;
// 1AD808: using guessed type int dword_1AD808;
// 1AD80C: using guessed type int dword_1AD80C;
// 1AD810: using guessed type int dword_1AD810;
// 1AD814: using guessed type int dword_1AD814;
// 1AD818: using guessed type int dword_1AD818;
// 1AD81C: using guessed type int dword_1AD81C;
// 1AD820: using guessed type int dword_1AD820;
// 1AD824: using guessed type int dword_1AD824;
// 1AD83E: using guessed type int16_t fileSizeInfo_1AD828.time;
// 1AD840: using guessed type int16_t fileSizeInfo_1AD828.date;


//----- (00111763) --------------------------------------------------------
// Vrati volne misto na aktualnim disku v bajtech (0 = chyba nebo nic) -
// hra s tim testuje, jestli se jeste vejde ulozena pozice (orion_part_20.c,
// srovnani s dword_1BF35C). Puvodni dekompilat mel misto struktury 4 volne
// 16bitove lokaly (v1..v4) lezici nahodou spravne za sebou na zasobniku -
// vytknuto do DosDiskFree (layout viz port_dos.h), soucin poli odpovida
// puvodnimu "v4 * v3 * v2" (bytes_per_sector * sectors_per_cluster *
// avail_clusters). Diky 16bitovym stropum v dos_getdiskfree se soucin
// vzdy vejde do int bez preteceni.
int GetFreeDiskSpace_111763()
{
  struct DosDiskFree v1; // [esp+0h] [ebp-10h] BYREF

  if ( dos_getdiskfree(0, &v1) )
    return 0;
  return v1.bytes_per_sector * v1.sectors_per_cluster * v1.avail_clusters;
}


//----- (001117BF) --------------------------------------------------------
int DeleteFile_1117BF(int a1)
{
  return j_unlink(a1);
}
// 13F3F9: using guessed type int j_unlink(_DWORD);


//----- (0011181C) --------------------------------------------------------
bool FileExists_11181C(int a1)
{
  _BYTE v2[44]; // [esp+4h] [ebp-34h] BYREF
  int v3; // [esp+30h] [ebp-8h]

  v3 = a1;
  return unknown_libname_1(a1, 0, v2) == 0;
}
// 139A4C: using guessed type int unknown_libname_1(_DWORD, _DWORD, _DWORD);


//----- (0011190B) --------------------------------------------------------
int SetSoundLbxName_11190B(int a1)
{
  return strcpy(aSoundLbx, a1);
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (00111932) --------------------------------------------------------
int SetMusicLbxName_111932(int a1)
{
  return strcpy(aMusicLbx, a1);
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);


//----- (00111959) --------------------------------------------------------
int SelectResourceModule_111959(int a1)
{
  if ( a1 )
  {
    dword_184398 = GetRemainingBlockSpace_111499(a1);
    if ( dword_184398 )
      dword_184394 = a1;
    else
      dword_184394 = 0;
  }
  else
  {
    dword_184398 = 0;
    dword_184394 = 0;
  }
  return sub_1121BA();
}
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;


//----- (001119BE) --------------------------------------------------------
int sub_1119BE(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]

  ++dword_18445B;
  v2 = 1;
LABEL_2:
  if ( v2 < 33 )
  {
    for ( i = 0; ; ++i )
    {
      if ( i >= dword_1AE0B4[10 * v2] )
      {
        result = v2++;
        goto LABEL_2;
      }
      if ( a1 == dword_1B0670[(uint8_t)byte_1AE0B8[40 * v2 + i]] )
        break;
    }
    if ( dword_1AE0B4[10 * v2] <= 1 )
    {
      result = 40 * v2;
      dword_1AE0B4[10 * v2] = -1;
    }
    else
    {
      --dword_1AE0B4[10 * v2];
      result = i + 40 * v2;
      byte_1AE0B8[result] = byte_1AE0B8[40 * v2 + dword_1AE0B4[10 * v2]];
    }
  }
  return result;
}
// 18445B: using guessed type int dword_18445B;
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00111A82) --------------------------------------------------------
int sub_111A82()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 1; i < 33; ++i )
  {
    if ( &dword_1AE0AC[10 * i] == (int *)5 )
      dword_1AE0B4[10 * i] = -1;
    result = i;
  }
  return result;
}
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];


//----- (00111ACD) --------------------------------------------------------
void sub_111ACD()
{
  ++dword_1843A0;
}
// 1843A0: using guessed type int dword_1843A0;


//----- (00111AE2) --------------------------------------------------------
int sub_111AE2()
{
  int v0; // eax
  int v1; // eax
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]

  // PORT (vlna 26 pokr. 46): ZTRACENA NAVRATOVA HODNOTA. `AilSampleStatus_1413FF`
  // (AIL_sample_status) vraci stav vzorku v EAX a asm ho pouziva primo:
  //   push dword_1A8670[eax] / call AilSampleStatus_1413FF / add esp,4 / cmp eax, 2
  // IDA z toho udelala volani zahozene do prazdna a porovnavala
  // NEINICIALIZOVANE `v0`/`v1`. Hledani volneho slotu proto vracelo 0,
  // `PlayStreamMusic_113765` na tom hned na zacatku skoncilo a HUDBA MENU se nikdy
  // nerozjela (zmereno: hudba.113765_slot = 0).
  // PORT (vlna 26 pokr. 49): oprava nize je podle asm SPRAVNA, ale tehdy nove
  // zpristupnila hudebni cestu, ktera dal padala (navratovy kod 3 = CRT
  // abort), takze byla docasne za prepinacem `REORION2_MUSIC`.
  // PORT (vlna 26 pokr. 56): PREPINAC UPLNE ODSTRANEN (na zadost uzivatele).
  // Obe chyby, kvuli kterym existoval, jsou opravene a overene:
  //   pokr. 50 - `dword_1AE0A4` musi byt DVOUPRVKOVE pole pul-bufferu
  //              (indexovalo se [1] mimo pole -> poruseni haldy -> ten abort)
  //   pokr. 51 - registrova konvence vsech 72 rutin tabulky `funcs_16213C`
  //              (mixer cetl z ukazatele 0x80000008)
  // Zmereno po opravach: hudba menu hraje v realnem case (520+ davek po
  // 2048 B za 25 s), regresni test videa 600/600 matched.
  // POZOR: tahle funkce hleda volny slot samplu i pro ZVUKOVE EFEKTY, takze
  // prepinac vypinal i je - proto tu ted zadny neni a hraje se vzdy, stejne
  // jako v originale.
  for ( i = 1; i < 16; ++i )
  {
    v0 = AilSampleStatus_1413FF(dword_1B0670[i]);
    if ( v0 == 2 )
      return i;
  }
  for ( j = 1; ; ++j )
  {
    if ( j >= 16 )
      return 0;
    v1 = AilSampleStatus_1413FF(dword_1B0670[j]);
    if ( v1 == 8 )
      break;
  }
  return j;
}
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00111B77) --------------------------------------------------------
int sub_111B77()
{
  int i; // [esp+0h] [ebp-8h]

  for ( i = 1; ; ++i )
  {
    if ( i >= 33 )
    {
      hr_debugbreak();
      return -1;
    }
    if ( dword_1AE0CC[10 * i] == -1 && dword_1AE0D0[10 * i] == -1 )
      break;
  }
  return i;
}
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];


//----- (00111BD6) --------------------------------------------------------
int sub_111BD6()
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]
  int *v2; // [esp+4h] [ebp-8h]
  int *v3; // [esp+8h] [ebp-4h]

  for ( i = 1; i != -1; i = result )
  {
    result = 40 * i;
    if ( dword_1AE0CC[10 * i] == -1 )
      break;
    v2 = &dword_1AE0AC[10 * i];
    v3 = &dword_1AE0AC[10 * v2[8]];
    if ( !v2[2] && !v3[2] )
    {
      v2[8] = v3[8];
      v2[1] += v3[1];
      v2[2] = 0;
      *((_BYTE *)v2 + 12) = 0;
      v2[7] = 0;
      memset(v3, 0, 40);
      v3[8] = -1;
      v3[9] = -1;
    }
    result = v2[8];
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0CC: using guessed type int dword_1AE0CC[];


//----- (00111CA3) --------------------------------------------------------
int sub_111CA3()
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]
  int *v2; // [esp+4h] [ebp-8h]
  int *v3; // [esp+8h] [ebp-4h]

  for ( i = 1; i != -1; i = result )
  {
    result = 40 * i;
    if ( dword_1AE0CC[10 * i] == -1 )
      break;
    v2 = &dword_1AE0AC[10 * i];
    v3 = &dword_1AE0AC[10 * v2[8]];
    if ( v2[2] < 1 && v3[2] < 1 )
    {
      v2[8] = v3[8];
      v2[1] += v3[1];
      v2[2] = 0;
      *((_BYTE *)v2 + 12) = 0;
      v2[7] = 0;
      memset(v3, 0, 40);
      v3[8] = -1;
      v3[9] = -1;
    }
    result = v2[8];
  }
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0CC: using guessed type int dword_1AE0CC[];


//----- (00111D70) --------------------------------------------------------
int sub_111D70( int a1, int a2, int a3)
{
  bool v4; // [esp+0h] [ebp-2Ch]
  int v6; // [esp+18h] [ebp-14h]
  int i; // [esp+1Ch] [ebp-10h]
  int *v8; // [esp+20h] [ebp-Ch]
  int v9; // [esp+24h] [ebp-8h]

  v8 = dword_1AE0AC;
  v9 = 0;
  if ( a3 > dword_184398 )
    return 0;
  sub_111BD6();
  for ( i = 0; i < 3; ++i )
  {
    while ( 1 )
    {
      if ( i )
        v4 = v8[2] < 1;
      else
        v4 = v8[2] == 0;
      if ( v4 && a3 <= v8[1] )
      {
        v6 = sub_111B77();
        if ( v6 < 0 )
          return 0;
        dword_1AE0D0[10 * v6] = v9;
        dword_1AE0CC[10 * v6] = v8[8];
        dword_1AE0AC[10 * v6] = a3 + *v8;
        dword_1AE0B0[10 * v6] = v8[1] - a3;
        dword_1AE0B4[10 * v6] = 0;
        byte_1AE0B8[40 * v6] = 0;
        dword_1AE0C8[10 * v6] = 0;
        v8[8] = v6;
        *((_BYTE *)v8 + 12) = a1;
        v8[7] = a2;
        v8[1] = a3;
        v8[2] = 1;
        return dword_184394 + *v8;
      }
      if ( v8[8] < 0 )
        break;
      v9 = v8[8];
      v8 = &dword_1AE0AC[10 * v9];
    }
    v8 = dword_1AE0AC;
    v9 = 0;
    if ( i == 1 )
      sub_111CA3();
  }
  return 0;
}
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B0: using guessed type int dword_1AE0B0[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];


//----- (00111F3E) --------------------------------------------------------
void sub_111F3E()
{
  int v0 = 0; // eax
  int v1 = 0; // eax
  int v2; // eax
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  if ( !dword_18439C )
  {
    dword_18439C = 1;
    memset(word_1AE5D4, 0, sizeof(word_1AE5D4));
    memset(&unk_1AF620, 0, 4172);
    memset(dword_1B06B4, 0, sizeof(dword_1B06B4));
    PortDebug_Checkpoint("111F3E.after_memsets", 0);
    AilStartup_13F640();
    PortDebug_Checkpoint("111F3E.after_13F640", 0);
    // PORT (vlna 26): tri ztracene navratove hodnoty, vsechny overene proti
    // Debug/diss/Orion2.exe.asm (sub_111F3E). Bez nich `v1` zustalo 0, takze
    // `if (v1)` nikdy neplatilo a hra tise preskocila nacteni SOUND.LBX i
    // alokaci sample handlu - proto v portu nebyl zvuk.
    //   asm: `call AilRegisterTimer_1400A9 / mov [ebp+var_4], eax / cmp ..., 0FFFFFFFFh`
    v0 = AilRegisterTimer_1400A9((int)sub_111ACD);
    PortDebug_Checkpoint("111F3E.after_1400A9", v0);
    v5 = v0;
    if ( v0 == -1 )
    {
      printf("\r\nCould not register timer with AIL.\r\n");
      AilShutdown_13F7BC();
      exit(255);
    }
    AilSetTimerFrequency_1402FD(v0, 0x3Cu);
    PortDebug_Checkpoint("111F3E.after_1402FD", 0);
    AilStartTimer_1404C7(v5);
    PortDebug_Checkpoint("111F3E.after_1404C7", 0);
    AilSetPreference_13F84F(4, 17);
    AilSetPreference_13F84F(7, 1);
    AilSetPreference_13F84F(1, 22050);
    AilSetPreference_13F84F(8, 0);
    AilSetPreference_13F84F(0, 80);
    PortDebug_Checkpoint("111F3E.after_13F84F", 0);
    //   asm: `call AilInstallDigIni_140979 / mov dword_17C388, eax / cmp dword_17C388, 0`
    //   - EAX jde PRIMO do dword_184388 a testuje se ta globalni promenna,
    //     zadny mezi-lokal `v1` v originalu neexistuje.
    dword_184388 = AilInstallDigIni_140979();
    PortDebug_Checkpoint("111F3E.after_140979", dword_184388);
    v1 = dword_184388;
    if ( dword_184388 )
    {
      OpenStreamFile_13AD33(word_1AE5D4, (int)aSoundLbx);
      memset(dword_1B0670, 0, 4);
      for ( i = 1; i <= 16; ++i )
      {
        //   asm: `call AilAllocateSampleHandle_140BB1 / ... / mov dword_1A8670[edx], eax`
        v2 = AilAllocateSampleHandle_140BB1(dword_184388);
        dword_1B0670[i] = v2;
        AilInitSample_140DFC((int *)(uintptr_t)dword_1B0670[i]);
      }
      /* DOCASNA SONDA (vlna 107): snimek handlu po inicializaci - pak se po
         kazdem audio tepu overuje, jestli je nekdo neprepsal. */
      {
        extern int g_ailSnapshot[17];
        extern int g_ailSnapshotValid;
        int k;
        for ( k = 0; k < 17; ++k )
          g_ailSnapshot[k] = dword_1B0670[k];
        g_ailSnapshotValid = 1;
      }
      /* DOCASNA SONDA (vlna 107): odkud je handle 0x01010101? */
      PortDebug_CrashLog("AIL init: drv=0x%X  +92=0x%X  +96=%d  h1=0x%X h2=0x%X h16=0x%X",
                         (unsigned)dword_184388,
                         (unsigned)*(_DWORD *)((uintptr_t)dword_184388 + 92),
                         *(int *)((uintptr_t)dword_184388 + 96),
                         (unsigned)dword_1B0670[1], (unsigned)dword_1B0670[2],
                         (unsigned)dword_1B0670[16]);
      soundFxEnabled_184380 = 1;
    }
    if ( dword_184394 )
    {
      dword_184398 = GetRemainingBlockSpace_111499(dword_184394);
      memset(dword_184394, 0, dword_184398);
    }
    PortDebug_Checkpoint("111F3E.before_slots_memset", 0);
    memset(dword_1AE0AC, 0, 1320);
    for ( j = 0; j < 33; ++j )
    {
      dword_1AE0CC[10 * j] = -1;
      dword_1AE0D0[10 * j] = -1;
    }
    dword_1AE0CC[0] = 1;
    dword_1AE0C8[0] = -1;
    dword_1AE0B4[0] = 1000000; // vlna 12: IDA false-positive "&loc_F4240" = konstanta 1e6 (AIL us)
    dword_1AE0D8 = dword_184398;
    dword_1AE0F8 = 0;
  }
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13F2D1: using guessed type _DWORD printf(char *, ...);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 18439C: using guessed type int dword_18439C;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];
// 1AE0D8: using guessed type int dword_1AE0D8;
// 1AE0F8: using guessed type int dword_1AE0F8;
// 1AE5D4: using guessed type int16_t word_1AE5D4[2086];
// 1B0670: using guessed type int dword_1B0670[17];
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (0011215B) --------------------------------------------------------
int sub_11215B()
{
  int result=0; // eax

  if ( dword_18439C )
  {
    dword_18439C = 0;
    StopAllSoundFx_112816();
    sub_112FD4();
    CloseStreamFile_13AE74((int)&unk_1AE5D4);
    CloseStreamFile_13AE74((int)&unk_1AF620);
    result = AilShutdown_13F7BC();
    soundFxEnabled_184380 = 0;
    midiMusicEnabled_184384 = 0;
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184384: using guessed type int midiMusicEnabled_184384;
// 18439C: using guessed type int dword_18439C;


//----- (001121BA) --------------------------------------------------------
int sub_1121BA()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  StopAllSoundFx_112816();
  if ( dword_184394 )
    memset(dword_184394, 0, dword_184398);
  memset(dword_1AE0AC, 0, 1320);
  for ( i = 0; i < 33; ++i )
  {
    dword_1AE0CC[10 * i] = -1;
    dword_1AE0D0[10 * i] = -1;
  }
  dword_1AE0CC[0] = 1;
  dword_1AE0C8[0] = -1;
  dword_1AE0B4[0] = 1000000; // vlna 12: IDA false-positive "&loc_F4240" = konstanta 1e6 (AIL us)
  result = dword_184398;
  dword_1AE0D8 = dword_184398;
  dword_1AE0F8 = 0;
  return result;
}
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1AE0CC: using guessed type int dword_1AE0CC[];
// 1AE0D0: using guessed type int dword_1AE0D0[];
// 1AE0D8: using guessed type int dword_1AE0D8;
// 1AE0F8: using guessed type int dword_1AE0F8;


//----- (00112269) --------------------------------------------------------
void EnableSoundFx_112269()
{
  if ( dword_18439C )
  {
    if ( dword_184388 )
      soundFxEnabled_184380 = 1;
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 18439C: using guessed type int dword_18439C;


//----- (0011229C) --------------------------------------------------------
int DisableSoundFx_11229C()
{
  int result; // eax

  result = StopAllSoundFx_112816();
  soundFxEnabled_184380 = 0;
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;


//----- (001122C0) --------------------------------------------------------
int sub_1122C0(int a1)
{
  int v1; // eax
  int v4; // [esp+4h] [ebp-8h]

  // PORT (vlna 26): diagnostika prehravani zvuku - kde se retez zastavi.
  {
    static unsigned n = 0;
    if ( ++n <= 12 )
    {
      PortDebug_Checkpoint("1122C0.play.n", (int)n);
      PortDebug_Checkpoint("1122C0.soundOn_184380", soundFxEnabled_184380);
      PortDebug_Checkpoint("1122C0.effectId", a1);
    }
  }
  if ( !soundFxEnabled_184380 )
    return 0;
  v4 = sub_111AE2();
  {
    static unsigned n2 = 0;
    if ( ++n2 <= 12 )
      PortDebug_Checkpoint("1122C0.freeSlot", v4);
  }
  if ( !v4 )
    return 0;
  AilInitSample_140DFC((int *)dword_1B0670[v4]);
  AilSetSampleVolume_14129D(dword_1B0670[v4], (uint8_t)byte_1843A4);
  AilSetSamplePan_141313(dword_1B0670[v4], (uint8_t)byte_1843A5);
  // PORT (vlna 26): ztracena navratova hodnota - asm dela `call AilSetSampleFile_140E69 /
  // test eax, eax / jnz`, tedy zvuk se spusti jen kdyz set_sample_file uspel.
  // Drive se cetla neinicializovana `v1`, takze se sample nikdy nerozehral.
  v1 = AilSetSampleFile_140E69((_DWORD *)(uintptr_t)dword_1B0670[v4], a1, -1);
  if ( !v1 )
    return 0;
  AilStartSample_141073((_DWORD *)dword_1B0670[v4]);
  return v4;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A4: using guessed type char byte_1843A4;
// 1843A5: using guessed type char byte_1843A5;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112399) --------------------------------------------------------
int sub_112399_131(int a1)
{
  int v1; // eax
  int v2; // eax
  int i; // [esp+4h] [ebp-14h]
  int v6; // [esp+Ch] [ebp-Ch]
  int v7; // [esp+10h] [ebp-8h]

  PortDebug_Checkpoint("zvuk.112399_vstup", a1);
  if ( !soundFxEnabled_184380 )
  {
    PortDebug_Checkpoint("zvuk.112399_zvuk_vypnut", 0);
    return 0;
  }
  v7 = sub_111AE2();
  if ( !v7 || !a1 || !dword_184394 || !dword_184398 )
  {
    PortDebug_Checkpoint("zvuk.112399_slot", v7);
    PortDebug_Checkpoint("zvuk.112399_184394", dword_184394);
    PortDebug_Checkpoint("zvuk.112399_184398", dword_184398);
    return 0;
  }
  for ( i = 0; i < 33; ++i )
  {
    if ( dword_1AE0C8[10 * i] == a1 && dword_1AE0B4[10 * i] )
    {
      if ( dword_1AE0B4[10 * i] == -1 )
      {
        dword_1AE0B4[10 * i] = 1;
        byte_1AE0B8[40 * i] = v7;
LABEL_21:
        AilInitSample_140DFC((int *)dword_1B0670[v7]);
        AilSetSampleVolume_14129D(dword_1B0670[v7], (uint8_t)byte_1843A4);
        AilSetSamplePan_141313(dword_1B0670[v7], (uint8_t)byte_1843A5);
        AilRegisterEosCallback_141F1F(dword_1B0670[v7], (int)sub_1119BE);
        AilSetSampleFile_140E69((_DWORD *)dword_1B0670[v7], dword_184394 + dword_1AE0AC[10 * i], -1);
        AilStartSample_141073((_DWORD *)dword_1B0670[v7]);
        ++dword_184457;
        PortDebug_Checkpoint("zvuk.112399_spusteno_z_cache", a1);
        return v7;
      }
      if ( dword_1AE0B4[10 * i] > 0 )
      {
        byte_1AE0B8[40 * i + dword_1AE0B4[10 * i]++] = v7;
        goto LABEL_21;
      }
    }
  }
  v1 = sub_13AFD2((int)&unk_1AE5D4, a1);
  if ( !v1 )
  {
    PortDebug_Checkpoint("zvuk.112399_13AFD2_nenasel", a1);
    return 0;
  }
  v6 = sub_111D70(v7, a1, v1);
  if ( !v6 )
  {
    PortDebug_Checkpoint("zvuk.112399_111D70_selhal", a1);
    return 0;
  }
  sub_13AEBB((int)&unk_1AE5D4, a1, v6);
  AilInitSample_140DFC((int *)dword_1B0670[v7]);
  AilSetSampleVolume_14129D(dword_1B0670[v7], (uint8_t)byte_1843A4);
  AilSetSamplePan_141313(dword_1B0670[v7], (uint8_t)byte_1843A5);
  // PORT (vlna 26 pokr. 54): ZTRACENA NAVRATOVA HODNOTA - proto nehral zvuk
  // pri otevirani menu. Tahle vetev se jde poprve, kdyz jeste neni vzorek v
  // cache (`sub_13AFD2` ho nenajde) - a prave sem spadaji zvuky animace
  // otevirajiciho se menu (`PlaySoundEffect_147D7(53)` na snimku 5 a `(54)` na 46).
  // asm (sub_112399, 0x1125FB):
  //     call AilSetSampleFile_140E69 / add esp, 0Ch / test eax, eax / jnz loc_112610
  // Dekompilat volani zahodil a testoval NEINICIALIZOVANE `v2`, takze se
  // nahodne (a vetsinou) vracelo 0 JESTE PRED `AilStartSample_141073`, coz je az to
  // skutecne spusteni prehravani. Cesta pres cache (LABEL_21 vyse) tuhle
  // kontrolu vubec nema, proto uz jednou nacteny zvuk hral.
  v2 = AilSetSampleFile_140E69((_DWORD *)dword_1B0670[v7], v6, -1);
  if ( !v2 )
  {
    PortDebug_Checkpoint("zvuk.112399_neuspech_140E69", a1);
    return 0;
  }
  AilRegisterEosCallback_141F1F(dword_1B0670[v7], (int)sub_1119BE);
  AilStartSample_141073((_DWORD *)dword_1B0670[v7]);
  ++dword_184457;
  // Kontrolni bod (REORION2_TRACE=1): cislo prave spustenehoe zvukoveho
  // efektu. Zvuky animace otevirajiciho se menu jsou 53 a 54.
  PortDebug_Checkpoint("zvuk.112399_spusteno", a1);
  return v7;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 184394: using guessed type int dword_184394;
// 184398: using guessed type int dword_184398;
// 1843A4: using guessed type char byte_1843A4;
// 1843A5: using guessed type char byte_1843A5;
// 184457: using guessed type int dword_184457;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112656) --------------------------------------------------------
int sub_112656()
{
  return 100 * dword_1843A7 / 127;
}
// 1843A7: using guessed type int dword_1843A7;


//----- (00112686) --------------------------------------------------------
char sub_112686(int a1)
{
  char result; // al
  int v2; // [esp+0h] [ebp-10h]
  int v3; // [esp+4h] [ebp-Ch]
  int i; // [esp+Ch] [ebp-4h]

  if ( 127 * a1 / 100 >= 0 )
  {
    if ( 127 * a1 / 100 <= 127 )
      v3 = 127 * a1 / 100;
    else
      v3 = 127;
    v2 = v3;
  }
  else
  {
    v2 = 0;
  }
  dword_1843A7 = v2;
  result = v2;
  byte_1843A4 = v2;
  for ( i = 1; i <= 16; ++i )
  {
    if ( sub_1128EA(i) && sub_11299D(i) > (uint8_t)byte_1843A4 && i != dword_184447 )
      sub_1129FA(i, (uint8_t)byte_1843A4);
    result = i;
  }
  return result;
}
// 1843A4: using guessed type char byte_1843A4;
// 1843A7: using guessed type int dword_1843A7;
// 184447: using guessed type int dword_184447;


//----- (0011275E) --------------------------------------------------------
void sub_11275E(int a1)
{
  if ( soundFxEnabled_184380 && a1 > 0 && a1 < 33 )
    AilStartSample_141073((_DWORD *)dword_1B0670[a1]);
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001127A3) --------------------------------------------------------
int StopSoundFx_1127A3(int result)
{
  int v1; // [esp+0h] [ebp-4h]

  v1 = result;
  if ( soundFxEnabled_184380 )
  {
    if ( result == -1 )
    {
      return StopAllSoundFx_112816();
    }
    else if ( result && result <= 16 && result != dword_184447 )
    {
      AilStopSample_1410E0(dword_1B0670[result]);
      return sub_1119BE(dword_1B0670[v1]);
    }
  }
  return result;
}
// 112816: using guessed type int StopAllSoundFx_112816(void);
// 184380: using guessed type int soundFxEnabled_184380;
// 184447: using guessed type int dword_184447;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112816) --------------------------------------------------------
int StopAllSoundFx_112816()
{
  int result=0; // eax
  int i; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i <= 16; ++i )
    {
      StopSoundFx_1127A3(i);
      result = i;
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;


//----- (00112857) --------------------------------------------------------
void sub_112857(int a1)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_1128A9();
    }
    else if ( a1 )
    {
      if ( a1 <= 16 )
        AilResumeSample_14114D(dword_1B0670[a1]);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001128A9) --------------------------------------------------------
int sub_1128A9()
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i <= 16; ++i )
    {
      sub_112857(i);
      result = i;
    }
  }
  return result;
}
// 112857: using guessed type int sub_112857(_DWORD);
// 184380: using guessed type int soundFxEnabled_184380;


//----- (001128EA) --------------------------------------------------------
int sub_1128EA(int a1)
{
  int i; // [esp+4h] [ebp-Ch]
  int j; // [esp+8h] [ebp-8h]

  if ( !soundFxEnabled_184380 )
    return 0;
  if ( !a1 )
    return 0;
  for ( i = 0; i < 16; ++i )
  {
    if ( dword_1AE0B4[10 * i] > 0 )
    {
      for ( j = 0; j < dword_1AE0B4[10 * i]; ++j )
      {
        if ( (uint8_t)byte_1AE0B8[40 * i + j] == a1 )
          return 1;
      }
    }
  }
  return 0;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1AE0B4: using guessed type int dword_1AE0B4[];


//----- (0011299D) --------------------------------------------------------
int sub_11299D(int a1)
{
  int v1; // eax

  if ( !soundFxEnabled_184380 )
    return 0;
  if ( !a1 || a1 > 16 )
    return 0;
  /* PORT (vlna 106): navratova hodnota `AilSampleVolume_1415D5` (hlasitost samplu) se
     zahazovala a vracela se neinicializovana `v1`; `sub_1131F0` s ni pocital
     fade hlasitosti.
     DOCASNA SONDA: nesmyslny handle nahlas a nepredavej dal - pad byl prave
     v `sub_1577D0` na `*(handle + 64)`. */
  if ( (unsigned int)dword_1B0670[a1] < 0x1000u )
  {
    static int rep = 0;
    if ( rep < 3 )
    {
      ++rep;
      PortDebug_CrashLog("sub_11299D: kanal %d ma handle 0x%X (dword_184380=%d)",
                         a1, (unsigned)dword_1B0670[a1], soundFxEnabled_184380);
    }
    return 0;
  }
  return AilSampleVolume_1415D5(dword_1B0670[a1]);
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001129FA) --------------------------------------------------------
void sub_1129FA(int a1, int a2)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_112A5C(a2);
    }
    else if ( a1 && a1 <= 16 && a2 <= 127 )
    {
      AilSetSampleVolume_14129D(dword_1B0670[a1], a2);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112A5C) --------------------------------------------------------
char sub_112A5C(int a1)
{
  char v2; // [esp+4h] [ebp-Ch]
  int v3; // [esp+8h] [ebp-8h]
  int i; // [esp+Ch] [ebp-4h]

  v3 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 >= 0 )
    {
      if ( a1 > 127 )
        v3 = 127;
    }
    else
    {
      v3 = 0;
    }
    if ( v3 <= dword_1843A7 )
      v2 = v3;
    else
      v2 = dword_1843A7;
    LOBYTE(a1) = v2;
    byte_1843A4 = v2;
    for ( i = 1; i <= 16; ++i )
    {
      if ( i != dword_184447 )
        sub_1129FA(i, v3);
      LOBYTE(a1) = i;
    }
  }
  return a1;
}
// 112A9A: conditional instruction was optimized away because %var_8.4<80u
// 1129FA: using guessed type int sub_1129FA(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A4: using guessed type char byte_1843A4;
// 1843A7: using guessed type int dword_1843A7;
// 184447: using guessed type int dword_184447;


//----- (00112B06) --------------------------------------------------------
int sub_112B06(int a1)
{
  int v1; // eax

  if ( !soundFxEnabled_184380 || !a1 || a1 > 16 )
    return 64;
  v1 = AilSamplePan_1416BA(dword_1B0670[a1]);   /* 112B44 */
  return v1;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112B5C) --------------------------------------------------------
void sub_112B5C(int a1, int a2)
{
  if ( soundFxEnabled_184380 )
  {
    if ( a1 == -1 )
    {
      sub_112BBE(a2);
    }
    else if ( a1 && a1 <= 16 && a2 <= 127 )
    {
      AilSetSamplePan_141313(dword_1B0670[a1], a2);
    }
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112BBE) --------------------------------------------------------
char sub_112BBE(int a1)
{
  int v2; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v2 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 >= 0 )
    {
      if ( a1 > 127 )
        v2 = 127;
    }
    else
    {
      v2 = 0;
    }
    LOBYTE(a1) = v2;
    byte_1843A5 = v2;
    for ( i = 1; i <= 16; ++i )
    {
      sub_112B5C(i, v2);
      LOBYTE(a1) = i;
    }
  }
  return a1;
}
// 112B5C: using guessed type int sub_112B5C(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843A5: using guessed type char byte_1843A5;


//----- (00112C29) --------------------------------------------------------
void sub_112C29(int a1, int a2)
{
  int v3; // [esp+4h] [ebp-4h]

  v3 = a2;
  if ( a1 >= 1 && a1 <= 16 && a2 && soundFxEnabled_184380 )
  {
    if ( a2 == -1 )
      v3 = 0;
    if ( sub_1128EA(a1) )
      AilSetSampleLoopCount_141389(dword_1B0670[a1], v3);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112C96) --------------------------------------------------------
int sub_112C96(int result, int a2)
{
  int v2; // [esp+0h] [ebp-8h]

  v2 = result;
  if ( result >= 1 && result <= 16 )
  {
    if ( soundFxEnabled_184380 )
    {
      result = a2;
      dword_1B06B4[v2] = a2;
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00112CD9) --------------------------------------------------------
void sub_112CD9(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+8h] [ebp-4h]

  if ( a1 >= 1 && a1 <= 16 && soundFxEnabled_184380 )
  {
    v2 = AilSamplePlaybackRate_1414E4(dword_1B0670[a1]);   /* 112D19 mov [var_4], eax */
    v4 = a2 + v2;
    if ( a2 + v2 < 0 )
      v4 = 0;
    AilSetSamplePlaybackRate_141227(dword_1B0670[a1], v4);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00112D4F) --------------------------------------------------------
void EnableMidiMusic_112D4F()
{
  if ( dword_18439C )
  {
    if ( dword_18438C )
      midiMusicEnabled_184384 = 1;
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 18438C: using guessed type int dword_18438C;
// 18439C: using guessed type int dword_18439C;


//----- (00112D82) --------------------------------------------------------
void DisableMidiMusic_112D82()
{
  sub_112FD4();
  midiMusicEnabled_184384 = 0;
}
// 184384: using guessed type int midiMusicEnabled_184384;


//----- (00112DA6) --------------------------------------------------------
void sub_112DA6(int a1)
{
  int v1; // eax

  if ( midiMusicEnabled_184384 )
  {
    v1 = AilInitSequence_1426D1((int **)dword_1B066C, a1, 0);   /* 112DDB */
    if ( v1 > 0 )
    {
      AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
      AilStartSequence_1427CA((_DWORD *)dword_1B066C);
    }
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1843A6: using guessed type char byte_1843A6;
// 1B066C: using guessed type int dword_1B066C;


//----- (00112E0F) --------------------------------------------------------
void sub_112E0F(int a1)
{
  int v1; // eax
  int i; // [esp+4h] [ebp-Ch]
  int v4; // [esp+Ch] [ebp-4h]

  if ( a1 && midiMusicEnabled_184384 )
  {
    for ( i = 0; i < 33; ++i )
    {
      if ( a1 + 512 == dword_1AE0C8[10 * i] && dword_1AE0B4[10 * i] )
      {
        if ( dword_1AE0B4[10 * i] == -1 )
        {
          dword_1AE0B4[10 * i] = 1;
LABEL_16:
          AilStopSequence_142837((_DWORD *)dword_1B066C);
          AilRegisterSequenceCallback_14390B(dword_1B066C, (int)sub_111A82);
          AilInitSequence_1426D1((int **)dword_1B066C, dword_1AE0AC[10 * i] + dword_184394, 0);
          AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
          AilStartSequence_1427CA((_DWORD *)dword_1B066C);
          return;
        }
        if ( dword_1AE0B4[10 * i] > 0 )
        {
          ++dword_1AE0B4[10 * i];
          goto LABEL_16;
        }
      }
    }
    v1 = sub_13AFD2((int)&unk_1AF620, a1);
    if ( v1 )
    {
      v4 = sub_111D70(17, a1 + 512, v1);
      if ( v4 )
      {
        sub_13AEBB((int)&unk_1AF620, a1, v4);
        AilStopSequence_142837((_DWORD *)dword_1B066C);
        AilInitSequence_1426D1((int **)dword_1B066C, v4, 0);
        AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, (uint8_t)byte_1843A6, 200);
        AilRegisterSequenceCallback_14390B(dword_1B066C, (int)sub_111A82);
        AilStartSequence_1427CA((_DWORD *)dword_1B066C);
      }
    }
  }
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 184394: using guessed type int dword_184394;
// 1843A6: using guessed type char byte_1843A6;
// 1AE0AC: using guessed type int dword_1AE0AC[];
// 1AE0B4: using guessed type int dword_1AE0B4[];
// 1AE0C8: using guessed type int dword_1AE0C8[];
// 1B066C: using guessed type int dword_1B066C;


//----- (00112FD4) --------------------------------------------------------
void sub_112FD4()
{
  if ( midiMusicEnabled_184384 )
    AilEndSequence_142911((_DWORD *)dword_1B066C);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (00113000) --------------------------------------------------------
void sub_113000()
{
  if ( midiMusicEnabled_184384 )
    AilResumeSequence_1428A4((_DWORD *)dword_1B066C);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011302C) --------------------------------------------------------
unsigned int sub_11302C(unsigned int result)
{
  if ( result < 0x80 )
  {
    if ( midiMusicEnabled_184384 )
    {
      byte_1843A6 = result;
      return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, result, 200);
    }
  }
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1843A6: using guessed type char byte_1843A6;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011307E) --------------------------------------------------------
int sub_11307E()
{
  int v0; // eax

  if ( !midiMusicEnabled_184384 )
    return 0;
  v0 = AilSequenceVolume_142CC2(dword_1B066C);   /* 1130AC */
  return v0;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001130BB) --------------------------------------------------------
void sub_1130BB(int a1)
{
  if ( midiMusicEnabled_184384 )
    AilSetSequenceLoopCount_142A82(dword_1B066C, a1);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001130F0) --------------------------------------------------------
int sub_1130F0(int result)
{
  if ( midiMusicEnabled_184384 )
    return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, 0, 1000 * result);
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (0011312B) --------------------------------------------------------
int sub_11312B(int result)
{
  if ( midiMusicEnabled_184384 )
    return AilSetSequenceVolume_142A00((_DWORD *)dword_1B066C, 127, 1000 * result);
  return result;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (00113166) --------------------------------------------------------
bool sub_113166()
{
  int v0; // eax

  if ( !midiMusicEnabled_184384 )
    return 0;
  v0 = AilSequenceStatus_142AF8(dword_1B066C);   /* 113197 */
  return v0 == 4;
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001131BB) --------------------------------------------------------
void sub_1131BB(int a1)
{
  if ( midiMusicEnabled_184384 )
    AilRegisterSequenceCallback_14390B(dword_1B066C, a1);
}
// 184384: using guessed type int midiMusicEnabled_184384;
// 1B066C: using guessed type int dword_1B066C;


//----- (001131F0) --------------------------------------------------------
int g_ailSnapshot[17];
int g_ailSnapshotValid;

int sub_1131F0(int a1, int a2)
{
  /* DOCASNA SONDA (vlna 107): kontrola invariantu po fazich (recept z vlny 87).
     Handle 0x01010101 v `dword_1B0670` nevznika pri inicializaci (zmereno),
     takze ho nekdo prepisuje az za behu - tohle rekne KDY a na kterem indexu. */
  /* DOCASNA SONDA (vlna 108): `dword_1BB880` (ukazatel na paletu) se za behu
     meni na 0x01010101 a `SetPaletteDarkness_132C80` pak pise na tuhle adresu. Nastavuje ho
     jen `SetVideoMode_1248AB` na `&byte_1BB358`, takze kazda jina hodnota = prepis. */
  {
    static int palReported = 0;
    if ( !palReported && dword_1BB880 && dword_1BB880 != (int)(intptr_t)byte_1BB358 )
    {
      palReported = 1;
      PortDebug_CrashLog("dword_1BB880 prepsan: 0x%X (ma byt 0x%X)",
                         (unsigned)dword_1BB880, (unsigned)(uintptr_t)byte_1BB358);
      PortDebug_Backtrace("paleta.prepis", 6);
    }
  }
  if ( g_ailSnapshotValid )
  {
    int k;
    for ( k = 0; k < 17; ++k )
    {
      if ( dword_1B0670[k] != g_ailSnapshot[k] )
      {
        g_ailSnapshotValid = 0;   /* nahlas jen prvni zmenu */
        PortDebug_CrashLog("AIL handle prepsan: index %d  0x%X -> 0x%X",
                           k, (unsigned)g_ailSnapshot[k], (unsigned)dword_1B0670[k]);
        PortDebug_Backtrace("AIL.prepis", 6);
        break;
      }
    }
  }
  int v2; // eax
  unsigned int v3; // eax
  int v4; // [esp+0h] [ebp-20h]
  int v5; // [esp+8h] [ebp-18h]
  int i; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]
  int v8; // [esp+10h] [ebp-10h]
  int v9; // [esp+14h] [ebp-Ch]
  int v10; // [esp+18h] [ebp-8h]
  bool v11; // [esp+1Ch] [ebp-4h]
  int r = a1;   /* eax: untouched when the sound is off (113205) */

  if ( soundFxEnabled_184380 )
  {
    for ( i = 1; i < 16; ++i )
    {
      if ( dword_1B06B4[i] && sub_1128EA(i) )
      {
        v5 = sub_11299D(i) - dword_1B06B4[i] <= 0 ? 0 : sub_11299D(i) - dword_1B06B4[i];
        a2 = v5;
        sub_1129FA(i, v5);
        if ( !v5 )
        {
          StopSoundFx_1127A3(i);
          dword_1B06B4[i] = 0;
        }
      }
    }
    { static int n = 0;
      if ( (n++ % 200) == 0 )
        PortDebug_Checkpoint("hudba.obsluha_437_42B",
                             ((dword_184437 != 0) << 16) | (streamMusicSample_18442B != 0)); }
    r = 15;   /* 11321D: eax = last loop index */
    if ( dword_184437 && streamMusicSample_18442B )
    {
      if ( dword_1843AB )
      {
        a2 = GetStreamMusicSampleVolume_113B56() + dword_18444F;
        v7 = a2;
        if ( a2 >= streamMusicVolume_18444B )
        {
          v7 = streamMusicVolume_18444B;
          dword_1843AB = 0;
        }
        SetStreamMusicSampleVolume_113AF2(v7);
      }
      // PORT (vlna 26 pokr. 47): dalsi dve ZTRACENE NAVRATOVE HODNOTY ze
      // stejne rodiny jako v sub_111AE2/PlayStreamMusic_113765. `AilSampleStatus_1413FF`
      // (stav samplu) i `AilSampleBufferReady_141A76` (index hotoveho bufferu) vraci vysledek
      // v EAX a asm ho uklada:  call AilSampleBufferReady_141A76 / add esp,4 /
      // mov [ebp+var_8], eax / cmp [ebp+var_8], 0FFFFFFFFh
      // Dekompilat volani zahodil a porovnaval neinicializovane `v2`/`v3`,
      // takze obsluha streamu skakala do nahodne vetve - zmereno, ze skoncila
      // na fatalnim "AIL error" hned po rozjeti hudby menu.
      v2 = AilSampleStatus_1413FF(streamMusicSample_18442B);
      v11 = v2 == 2;
      v3 = AilSampleBufferReady_141A76((_DWORD *)streamMusicSample_18442B);
      v10 = v3;
      r = v3;   /* 11333A: eax = -1 when no buffer is done */
      if ( v3 == -1 )
      {
        if ( v11 )
        {
          v8 = GetStreamMusicSampleVolume_113B56();
          AilStopSample_1410E0(streamMusicSample_18442B);
          dword_184437 = 0;
          r = fclose(dword_18442F);   /* 113405 */
          dword_18442F = 0;
          streamMusicSample_18442B = 0;
          dword_184447 = 0;
          dword_18444F = -1;
          if ( streamMusicLoops_18443B )
          {
            if ( dword_184443 >= 1 )
              r = PlayStreamMusic_113765(dword_184443, v8);   /* 113458 */
            else
              r = sub_113475(byte_1AE054, a2);   /* 113449 */
            if ( streamMusicLoops_18443B > 0 )
              --streamMusicLoops_18443B;
          }
        }
      }
      else
      {
        if ( v3 > 1 )
          ExitWithMessage_126487(aAilError, a2);
        if ( dword_18443F <= dword_184433 )
          v4 = dword_18443F;
        else
          v4 = dword_184433;
        v9 = fread(dword_1AE0A4[v3], 1, v4, dword_18442F);
        dword_18443F -= v9;
        // PORT (docasne mereni): pad v mixeru na ukazateli 0x80000008 -
        // overujeme, co se do samplu vlastne zaradi.
        { static int n = 0;
          if ( n++ < 6 ) {
            PortDebug_Checkpoint("hudba.zarad_index", v10);
            PortDebug_Checkpoint("hudba.zarad_buffer", dword_1AE0A4[v10 & 1]);
            PortDebug_Checkpoint("hudba.zarad_delka", v9); } }
        r = AilLoadSampleBuffer_141B5B((int *)streamMusicSample_18442B, v10, dword_1AE0A4[v10], v9);   /* 1133C9 */
      }
    }
  }
  return r;
}
// 113765: using guessed type int PlayStreamMusic_113765(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443B: using guessed type int streamMusicLoops_18443B;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184447: using guessed type int dword_184447;
// 18444B: using guessed type int streamMusicVolume_18444B;
// 18444F: using guessed type int dword_18444F;
// 1AE0A4: using guessed type int dword_1AE0A4[];
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113475) --------------------------------------------------------
int sub_113475(char *a1, int a2)
{
  int v2; // eax
  char v4[80]; // [esp+0h] [ebp-60h] BYREF
  char *v5; // [esp+50h] [ebp-10h]
  int v6; // [esp+58h] [ebp-8h]

  v5 = a1;
  if ( !soundFxEnabled_184380 || !streamMusicEnabled_184453 )
    return 0;
  v6 = sub_111AE2();
  if ( !v6 )
    return 0;
  if ( !dword_184427 )
  {
    // PORT (vlna 26 pokr. 51): STEJNA ztracena navratova hodnota jako v
    // sesterske PlayStreamMusic_113765 (vlna 26 pokr. 46). asm (sub_113475, loc_1134BE):
    //     call AilMinimumSampleBufferSize_14197D / add esp, 0Ch / shl eax, 5 / mov dword_17C433, eax
    // Dekompilat volani zahodil a nasobil neinicializovane `v2`, takze
    // velikost obou nmalloc bufferu vysla ze smeti.
    v2 = AilMinimumSampleBufferSize_14197D((_DWORD *)dword_184388, 22050, 2);
    dword_184433 = 32 * v2;
    dword_1AE0A4[0] = nmalloc(32 * v2);
    dword_1AE0A8 = nmalloc(dword_184433);
    if ( !dword_1AE0A4[0] || !dword_1AE0A4[1] )
      ExitWithMessage_126487(aOutOfMemory, a2);
    dword_184427 = 1;
  }
  if ( streamMusicSample_18442B )
    AilStopSample_1410E0(streamMusicSample_18442B);
  if ( dword_18442F && dword_184443 < 1 )
    fclose(dword_18442F);
  dword_18443F = 0;
  dword_184443 = -1;
  // PORT (vlna 26 pokr. 50): `dword_1AE0A4` je POLE UKAZATELU - nulovat se
  // musi buffer, na ktery ukazuje prvek [0], ne pamet, kde lezi samotne pole.
  // Sesterska `PlayStreamMusic_113765` to ma spravne; tady dekompilat zamenil pole za
  // ukazatel a memset prepisoval globaly.
  memset(dword_1AE0A4[0], 0, dword_184433);
  memset(dword_1AE0A4[1], 0, dword_184433);
  if ( FileExists_11181C((int)v5) )
  {
    dword_18442F = fopen(v5, aRb_2);
  }
  else
  {
    strcpy(v4, byte_184544);
    strcat(v4, v5);
    if ( !FileExists_11181C((int)v4) )
      return 0;
    dword_18442F = fopen(v4, aRb_2);
  }
  if ( !dword_18442F )
  {
    sprintf(v4, "\nError opening %s\n", v5);
    ExitWithMessage_126487(v4, (int)aRb_2);
  }
  fread(dword_1AE0A4[0], 1, 44, dword_18442F);
  dword_18443F = *(_DWORD *)(dword_1AE0A4[0] + 40);
  if ( !dword_18442F )
    return 0;
  strcpy(&unk_1AE054, v5);
  dword_184437 = 1;
  streamMusicSample_18442B = dword_1B0670[v6];
  AilInitSample_140DFC((int *)streamMusicSample_18442B);
  AilSetSampleType_140FF1(streamMusicSample_18442B, 2, 0);
  AilSetSamplePlaybackRate_141227(streamMusicSample_18442B, 22050);
  ((void (*)())(void*)sub_1131F0)();
  return v6;
}
// 1131F0: using guessed type int sub_1131F0(void);
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184427: using guessed type int dword_184427;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184453: using guessed type int streamMusicEnabled_184453;
// 1AE0A4: using guessed type int dword_1AE0A4;
// 1AE0A8: using guessed type int dword_1AE0A8;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (001136CA) --------------------------------------------------------
int sub_1136CA(int result)
{
  streamMusicLoops_18443B = result;
  return result;
}
// 18443B: using guessed type int streamMusicLoops_18443B;


//----- (001136EC) --------------------------------------------------------
int SetStreamLbxName_1136EC(_BYTE *a1)
{
  unsigned int i; // [esp+4h] [ebp-4h]

  if ( *a1 )
    strcpy(aStreamLbx_0, a1);
  for ( i = 0; strlen(a1) > i; ++i )
  {
    if ( a1[i] == 46 )
    {
      a1[i] = 0;
      return strcat(a1, aLbx);
    }
  }
  return strcat(a1, aLbx);
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 14432F: using guessed type int strlen(_DWORD);


//----- (00113765) --------------------------------------------------------
int PlayStreamMusic_113765(int a1, int a2)
{
  int v2; // eax
  int v3; // eax
  int v5; // [esp+0h] [ebp-68h]
  _BYTE v6[80]; // [esp+4h] [ebp-64h] BYREF
  int v7; // [esp+54h] [ebp-14h]
  int v8; // [esp+58h] [ebp-10h]
  int v9; // [esp+60h] [ebp-8h]

  v8 = a1;
  v7 = a2;
  PortDebug_Checkpoint("hudba.113765_skladba", a1);
  PortDebug_Checkpoint("hudba.113765_povoleno_184453", streamMusicEnabled_184453);
  PortDebug_Checkpoint("hudba.113765_zvuk_184380", soundFxEnabled_184380);
  if ( a1 < 1 || !streamMusicEnabled_184453 || !soundFxEnabled_184380 )
    return 0;
  PortDebug_Checkpoint("hudba.113765_prosel", 1);
  v9 = sub_111AE2();
  PortDebug_Checkpoint("hudba.113765_slot", v9);
  if ( !v9 )
    return 0;
  if ( !dword_184427 )
  {
    v5 = 16;
    dword_1AE0A4[0] = 0;
    dword_1AE0A8 = 0;
    while ( v5 && (!dword_1AE0A4[0] || !dword_1AE0A8) )
    {
      // PORT (vlna 26 pokr. 46): dalsi ZTRACENA NAVRATOVA HODNOTA.
      // `AilMinimumSampleBufferSize_14197D` (velikost bufferu pro dany format) vraci vysledek v EAX
      // a asm ho hned nasobi poctem bufferu:
      //   call AilMinimumSampleBufferSize_14197D / add esp,0Ch / mov edx,[var_68] / imul edx, eax
      // IDA volani zahodila a nasobila NEINICIALIZOVANE `v2`, takze
      // `dword_184433` (a tim i velikosti obou nmalloc bufferu) vysly ze
      // smeti - alokace pak selhala a hudba menu se nerozjela.
      v2 = AilMinimumSampleBufferSize_14197D((_DWORD *)dword_184388, 22050, 2);
      a2 = v2 * v5;
      dword_184433 = v2 * v5;
      dword_1AE0A4[0] = nmalloc(v2 * v5);
      dword_1AE0A8 = nmalloc(dword_184433);
      v5 -= 2;
    }
    if ( !dword_1AE0A4[0] || !dword_1AE0A8 )
      ExitWithMessage_126487(aOutOfMemory, a2);
    dword_184427 = 1;
  }
  if ( streamMusicSample_18442B )
    AilStopSample_1410E0(streamMusicSample_18442B);
  if ( dword_18442F )
    fclose(dword_18442F);
  dword_18443F = 0;
  dword_184443 = v8;
  memset(dword_1AE0A4[0], 0, dword_184433);
  memset(dword_1AE0A8, 0, dword_184433);
  PortDebug_Checkpoint("hudba.113765_hledani", FileExists_11181C((int)aStreamLbx_0));
  PortDebug_Checkpoint("hudba.113765_jmeno0", (uint8_t)aStreamLbx_0[0]);
  if ( FileExists_11181C((int)aStreamLbx_0) )
  {
    dword_18442F = fopen(aStreamLbx_0, aRb_2);
  }
  else
  {
    strcpy(v6, byte_184544);
    strcat(v6, aStreamLbx_0);
    if ( !FileExists_11181C((int)v6) )
      return 0;
    dword_18442F = fopen(v6, aRb_2);
  }
  if ( !dword_18442F )
    return 0;
  fread(unk_1AD854, 2048, 1, dword_18442F);
  fseek(dword_18442F, *(int *)((char *)unk_1AD854 + 8 + 4 * v8), SEEK_SET);
  fread(dword_1AE0A4[0], 1, 44, dword_18442F);
  dword_18443F = *(_DWORD *)(dword_1AE0A4[0] + 40);
  strcpy(byte_1AE054, aStreamLbx_0);
  dword_184437 = 1;
  streamMusicSample_18442B = dword_1B0670[v9];
  dword_184447 = v9;
  AilInitSample_140DFC((int *)streamMusicSample_18442B);
  AilSetSampleType_140FF1(streamMusicSample_18442B, 2, 0);
  AilSetSamplePlaybackRate_141227(streamMusicSample_18442B, 22050);
  SetStreamMusicSampleVolume_113AF2(v7);
  sub_1131F0(0, (int)aStreamLbx_0);
  PortDebug_Checkpoint("hudba.113765_hotovo_handle", streamMusicSample_18442B);
  return v9;
}
// 12685D: using guessed type int fopen(_DWORD, _DWORD);
// 12697A: using guessed type int fclose(_DWORD);
// 1288DB: using guessed type int fread(_DWORD, _DWORD, _DWORD, _DWORD);
// 129C70: using guessed type int memset(_DWORD, _DWORD, _DWORD);
// 13CB78: using guessed type int nmalloc(_DWORD);
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 184388: using guessed type int dword_184388;
// 184427: using guessed type int dword_184427;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184433: using guessed type int dword_184433;
// 184437: using guessed type int dword_184437;
// 18443F: using guessed type int dword_18443F;
// 184443: using guessed type int dword_184443;
// 184447: using guessed type int dword_184447;
// 184453: using guessed type int streamMusicEnabled_184453;
// 1AE0A4: using guessed type int dword_1AE0A4[];
// 1AE0A8: using guessed type int dword_1AE0A8;
// 1B0670: using guessed type int dword_1B0670[17];


//----- (00113A20) --------------------------------------------------------
int PlayStreamMusicDefaultVolume_113A20(int a1)
{
  return PlayStreamMusic_113765(a1, streamMusicVolume_18444B);
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113A4E) --------------------------------------------------------
int StopStreamMusic_113A4E()
{
  int result=0; // eax

  if ( soundFxEnabled_184380 && streamMusicSample_18442B )
  {
    AilStopSample_1410E0(streamMusicSample_18442B);
    result = 4 * dword_184447;
    dword_1B06B4[dword_184447] = 0;
    dword_184437 = 0;
    if ( dword_18442F )
      result = fclose(dword_18442F);
    dword_18442F = 0;
    streamMusicSample_18442B = 0;
    dword_184447 = 0;
    dword_18444F = -1;
    streamMusicLoops_18443B = 0;
    dword_1843AB = 0;
  }
  return result;
}
// 12697A: using guessed type int fclose(_DWORD);
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18442F: using guessed type int dword_18442F;
// 184437: using guessed type int dword_184437;
// 18443B: using guessed type int streamMusicLoops_18443B;
// 184447: using guessed type int dword_184447;
// 18444F: using guessed type int dword_18444F;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113AF2) --------------------------------------------------------
void SetStreamMusicSampleVolume_113AF2(int a1)
{
  int v1; // [esp+0h] [ebp-4h]
  int v2; // [esp+0h] [ebp-4h]

  v1 = a1;
  if ( soundFxEnabled_184380 )
  {
    if ( a1 > streamMusicVolume_18444B )
      v1 = streamMusicVolume_18444B;
    v2 = 127 * v1 / 100;
    if ( streamMusicSample_18442B )
      AilSetSampleVolume_14129D(streamMusicSample_18442B, v2);
  }
}
// 184380: using guessed type int soundFxEnabled_184380;
// 18442B: using guessed type int streamMusicSample_18442B;
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113B56) --------------------------------------------------------
int GetStreamMusicSampleVolume_113B56()
{
  int v0; // eax

  if ( !streamMusicSample_18442B )
    return 0;
  v0 = AilSampleVolume_1415D5(streamMusicSample_18442B);   /* 113B7B mov [var_8], eax */
  return 100 * v0 / 127;
}
// 18442B: using guessed type int streamMusicSample_18442B;


//----- (00113BAC) --------------------------------------------------------
int SetStreamMusicLoops_113BAC(int result)
{
  streamMusicLoops_18443B = result;
  return result;
}
// 18443B: using guessed type int streamMusicLoops_18443B;


//----- (00113BCE) --------------------------------------------------------
bool sub_113BCE()
{
  int v0; // eax
  int v2; // [esp+0h] [ebp-4h]

  if ( soundFxEnabled_184380 )
  {
    v2 = 0;
    if ( streamMusicSample_18442B )
    {
      v0 = AilSampleStatus_1413FF(streamMusicSample_18442B);   /* 113C08 */
      if ( v0 == 4 )
        return 1;
    }
  }
  else
  {
    return 0;
  }
  return v2;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 18442B: using guessed type int streamMusicSample_18442B;


//----- (00113C28) --------------------------------------------------------
int FadeOutStreamMusic_113C28(int result)
{
  if ( soundFxEnabled_184380 )
  {
    if ( dword_184447 > 0 )
    {
      dword_1843AB = 0;
      return sub_112C96(dword_184447, result);
    }
  }
  return result;
}
// 184380: using guessed type int soundFxEnabled_184380;
// 1843AB: using guessed type int dword_1843AB;
// 184447: using guessed type int dword_184447;


//----- (00113C6B) --------------------------------------------------------
unsigned int SetStreamMusicVolume_113C6B(unsigned int result)
{
  if ( result <= 0x64 )
    streamMusicVolume_18444B = result;
  return result;
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113C9B) --------------------------------------------------------
int GetStreamMusicVolume_113C9B()
{
  return streamMusicVolume_18444B;
}
// 18444B: using guessed type int streamMusicVolume_18444B;


//----- (00113CBD) --------------------------------------------------------
int FadeInStreamMusic_113CBD(int result)
{
  // PORT (docasne mereni): `dword_1B06B4` ma 17 prvku a index se nikde
  // nekontroluje - podezreni na zapis mimo pole (soused dword_1B06F8/FC uz
  // jednou obeti prepisu byl).
  PortDebug_Checkpoint("hudba.113CBD_index", dword_184447);
  dword_1B06B4[dword_184447] = 0;
  dword_18444F = result;
  dword_1843AB = 1;
  return result;
}
// 1843AB: using guessed type int dword_1843AB;
// 184447: using guessed type int dword_184447;
// 18444F: using guessed type int dword_18444F;
// 1B06B4: using guessed type int dword_1B06B4[17];


//----- (00113CFB) --------------------------------------------------------
void EnableStreamMusic_113CFB()
{
  if ( dword_18439C )
    streamMusicEnabled_184453 = 1;
}
// 18439C: using guessed type int dword_18439C;
// 184453: using guessed type int streamMusicEnabled_184453;


//----- (00113D23) --------------------------------------------------------
int DisableStreamMusic_113D23()
{
  int result; // eax

  result = StopStreamMusic_113A4E();
  streamMusicEnabled_184453 = 0;
  return result;
}
// 184453: using guessed type int streamMusicEnabled_184453;


//----- (00113D47) --------------------------------------------------------
void RunGameAndExit_113D47(int a1, _BYTE *a2) // vlna 13: odebran, funkce se vraci
{
  int v2 = 0; // eax
  int16_t v3; // [esp+0h] [ebp-8h]

  v3 = a1;
  PortDebug_Checkpoint("RunGame.enter", a1);
  sub_113E08(a1, (int)a2);
  PortDebug_Checkpoint("RunGame.after_113E08", 0);
  SetVideoMode_1248AB(v3);
  PortDebug_Checkpoint("RunGame.after_1248AB", 0);
  LOBYTE(v2) = sub_13372A();
  InstallKeyboardIsr_12C420(v2, (int16_t)a2);
  PortDebug_Checkpoint("RunGame.after_InstallKbd", 0);
  sub_117262();
  PortDebug_Checkpoint("RunGame.after_117262", 0);
  sub_111F3E();
  PortDebug_Checkpoint("RunGame.after_111F3E", 0);
  if ( *a2 )
    sub_120526((int)a2);
  else
    sub_144348((int)a2, (int)a2);
  PortDebug_Checkpoint("RunGame.after_mainloop", 0);
  SetAnimBufferToBackPage_12D78E();
  atexit(ShutdownSystems_113DBD);
  CalibrateCpuTick_132AA4();
  // VLNA 13: nasledujici dve akce v dekompilatu CHYBELY - Hex-Rays je
  // zahodil jako nedosazitelne, protoze CalibrateCpuTick_132AA4 mylne oznacil za
  // (selhana dekompilace, viz komentar u ni). Overeno
  // disassemblovanim originalu (DOSBox DUMPMEM, runtime 0x337D47):
  //   call 0x356AA4 (CalibrateCpuTick_132AA4)  ; kalibrace - VRACI SE
  //   call 0x347491 (InitMouse_123491)  ; inicializace mysi (INT 33h)
  //   mov esp,ebp; pop ...; ret   ; normalni navrat!
  PortDebug_Checkpoint("RunGame.before_MouseInit", 0);
  InitMouse_123491();
  PortDebug_Checkpoint("RunGame.after_MouseInit", 0);
}
// 144906: using guessed type int atexit(_DWORD);


//----- (00113DBD) --------------------------------------------------------
int ShutdownSystems_113DBD()
{
  int result; // eax

  if ( !dword_184460 )
  {
    ShutdownMouse_123DD9();
    SetTextMode_124ACE();
    RestoreKeyboardIsr_12C493();
    sub_11215B();
    result = sub_139062();
  }
  dword_184460 = 1;
  return result;
}
// 184460: using guessed type int dword_184460;


//----- (00113E08) --------------------------------------------------------
int sub_113E08(int a1, int a2)
{
  int result; // eax

  dword_1B06F8 = (unsigned int)PoolAllocFallback_110C62(0x2000) >> 4;
  dword_1B06FC = 16 * dword_1B06F8;
  word_1B0700 = dword_1B06F8;
  result = 16 * dword_1B06F8;
  MemSet_127678((char *)(16 * dword_1B06F8), 0x2000u, 0);
  return result;
}
// 1B06F8: using guessed type int dword_1B06F8;
// 1B06FC: using guessed type int dword_1B06FC;
// 1B0700: using guessed type int16_t word_1B0700;


//----- (00113E65) --------------------------------------------------------
int16_t GetFieldCount_113E65()
{
  return numFields_1B3E0E;
}
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00113E92) --------------------------------------------------------
void sub_113E92()
{
  word_1844B0 = 1;
}
// 1844B0: using guessed type int16_t word_1844B0;


//----- (00113EE2) --------------------------------------------------------
void sub_113EE2()
{
  LOWORD(off_1844B2) = 1;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (00113F0A) --------------------------------------------------------
void sub_113F0A()
{
  LOWORD(off_1844B2) = 0;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (00113F32) --------------------------------------------------------
int16_t sub_113F32()
{
  return word_1844DE;
}
// 1844DE: using guessed type int16_t word_1844DE;


//----- (00113F5F) --------------------------------------------------------
int16_t sub_113F5F()
{
  return word_1844E0;
}
// 1844E0: using guessed type int16_t word_1844E0;


//----- (00113F8C) --------------------------------------------------------
int16_t sub_113F8C()
{
  return word_1844A6;
}
// 1844A6: using guessed type int16_t word_1844A6;


//----- (00113FB9) --------------------------------------------------------
int GetFieldUnderMouse_113FB9()
{
  int v1; // [esp+4h] [ebp-2Ch]
  int v2; // [esp+8h] [ebp-28h]
  int16_t v3; // [esp+Ch] [ebp-24h]
  int16_t v4; // [esp+10h] [ebp-20h]
  int i; // [esp+14h] [ebp-1Ch]
  int v6; // [esp+18h] [ebp-18h]

  v3 = GetMouseX_123ABA();
  v4 = GetMouseY_123AE7();
  v6 = 0;
  FindMouseRegion_123EA7();
  LOWORD(dword_1B3E14) = sub_123FFB();
  for ( i = 1; (int16_t)i < numFields_1B3E0E; ++i )
  {
    if ( ((int16_t)dword_1B3E14) + v3 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i)
      && ((int16_t)dword_1B3E14) + v3 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 4)
      && ((int16_t)dword_1B3E14) + v4 >= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 2)
      && ((int16_t)dword_1B3E14) + v4 <= *(int16_t *)((char *)fields_184480 + 55 * (int16_t)i + 6) )
    {
      if ( *(int *)((char *)fields_184480 + 55 * (int16_t)i + 6) >> 16 != 14 )
        return i;
      v2 = v3 - (*(int *)((char *)fields_184480 + 55 * (int16_t)i + 22) >> 16);
      v1 = v4 - (*(int *)((char *)fields_184480 + 55 * (int16_t)i + 26) >> 16);
      if ( v1 * v1 + v2 * v2 <= *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)i + 32) )
        return i;
    }
  }
  return v6;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (00114177) --------------------------------------------------------
char *GetHoverField_114177()
{
  char *v0; // eax
  int v1; // ebx
  int v2; // edx
  int v4; // [esp+Ch] [ebp-18h]

  GetMouseX_123ABA();
  GetMouseY_123AE7();
  FindMouseRegion_123EA7();
  LOWORD(dword_1B3E14) = sub_123FFB();
  v4 = GetFieldUnderMouse_113FB9();
  if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 == 9 )
  {
    *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 32) = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v4 + 28);
    v0 = (char *)fields_184480 + 55 * (int16_t)v4;
    LOWORD(v0) = *((_WORD *)v0 + 12);
    return v0;
  }
  else if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 != 10
         || *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v4 + 18) )
  {
    if ( *(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 6) >> 16 == 12
      && (dword_18448E >> 16 == -1 || *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 12) )
    {
      v1 = *(int16_t *)((char *)fields_184480 + 55 * (int16_t)v4);
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 36) = (GetMouseX_123ABA() - v1)
                                                               / (*(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 26) >> 16);
      v2 = *(int *)((char *)fields_184480 + 55 * (int16_t)v4) >> 16;
      *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * (int16_t)v4 + 40) = (GetMouseY_123AE7() - v2)
                                                               / (*(int *)((char *)fields_184480 + 55 * (int16_t)v4 + 30) >> 16);
    }
    return (char *)v4;
  }
  else
  {
    return 0;
  }
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1B3E14: using guessed type int dword_1B3E14;


/* 1.50: every call but EFB34 goes through sub_1E02A2 (the text through sub_1E6D6F first) */
unsigned int AddHiddenField_11438B( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  if ( g_orion150 )
    a5 = (_BYTE *)sub_1E6D6F((char *)a5);
  return AddHiddenField_11438B_131(a1, a2, a3, a4, a5, a6);
}

//----- (0011438B) --------------------------------------------------------
unsigned int AddHiddenField_11438B_131( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  unsigned int v6; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  /* PORT (vlna 102): hlaska hry sama o sobe nerika, KDO obdelnik poslal ani
     jak vypadal - a je to fatalni konec, takze uz se to jinak nezjisti.
     Tyhle dva radky to doplni (a jdou i do reorion2_crash.log). */
  if ( a1 > a3 || a2 > a4 )
  {
    PortDebug_CrashLog("AddHiddenField_11438B: obdelnik (%d,%d)-(%d,%d)", a1, a2, a3, a4);
    PortDebug_Symbolize("AddHiddenField_11438B.volajici", _ReturnAddress());
    ExitWithMessage_126487(aErrorBadRectIn, a2);
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  HIWORD(v6) = HIWORD(fields_184480);
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u )   /* 1.50 1144B5: jmp - the hotkey letter stays lower case */
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001146FD) --------------------------------------------------------
int AddCircleField_1146FD( int a1, int a2, int a3, _BYTE *a4, int a5)
{
  int v5; // edx
  unsigned int v6; // eax
  int v8; // [esp+0h] [ebp-24h]
  int v9; // [esp+4h] [ebp-20h]
  int v10; // [esp+10h] [ebp-14h]

  v8 = a1 - a3;
  v9 = a3 + a1;
  v10 = a2 - a3;
  v5 = a3 + a2;
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, v5);
  if ( dword_1BBA4A >> 16 > v9 || (int16_t)dword_1BBA4E < v8 )
    return -10000;
  if ( dword_1BBA4E >> 16 > v5 || (int16_t)dword_1BBA52 < v10 )
    return -10000;
  if ( dword_1BBA4A >> 16 > v8 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = HIWORD(dword_1BBA4A);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = v8;
  if ( (int16_t)dword_1BBA4E < v9 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = dword_1BBA4E;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = v9;
  if ( dword_1BBA4E >> 16 > v10 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = HIWORD(dword_1BBA4E);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = v10;
  if ( (int16_t)dword_1BBA52 < v5 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = dword_1BBA52;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = v5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a2;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a3 * a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 14;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a5;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a4;
  v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v6 > 0x60 )   /* 1.50 114992: jmp - the hotkey letter stays lower case */
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00114A00) --------------------------------------------------------
int AddHiddenFieldClipped_114A00( int a1, int a2, int a3, int a4, _BYTE *a5, int a6)
{
  unsigned int v6; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  if ( a3 < SHIWORD(dword_1BBA4A) || a1 > (int16_t)dword_1BBA4E )
    return -10000;
  if ( a4 < SHIWORD(dword_1BBA4E) || a2 > (int16_t)dword_1BBA52 )
    return -10000;
  if ( a1 < SHIWORD(dword_1BBA4A) )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = HIWORD(dword_1BBA4A);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  if ( a3 > (int16_t)dword_1BBA4E )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = dword_1BBA4E;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3;
  if ( a2 < SHIWORD(dword_1BBA4E) )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = HIWORD(dword_1BBA4E);
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  if ( a4 > (int16_t)dword_1BBA52 )
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = dword_1BBA52;
  else
    *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( v6 > 0x60 )
  {
    v6 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v6 < 0x7B )
    {
      v6 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v6 + 52) -= 32;
    }
  }
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00114C72) --------------------------------------------------------
unsigned int AddHotKey_114C72(_BYTE *a1, int a2)
{
  unsigned int v2; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = 5000;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 7;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a1;
  v2 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v2 > 0x60 )   /* 1.50 114D5B: jmp - the hotkey letter stays lower case */
  {
    v2 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v2 < 0x7B )
    {
      v2 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v2 + 52) -= 32;
    }
  }
  LOWORD(v2) = ++numFields_1B3E0E;
  return v2 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00114DCA) --------------------------------------------------------
unsigned int sub_114DCA( int a1, int a2, int a3, int a4, int a5, int a6,
        int64_t a7, int a8)
{
  unsigned int v8; // eax

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a1 + a5 * a3 - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a2 + a6 * a4 - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 12;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a4;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = 0;
  *(_QWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a7;
  v8 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( v8 > 0x60 )
  {
    v8 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v8 < 0x7B )
    {
      v8 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v8 + 52) -= 32;
    }
  }
  LOWORD(v8) = ++numFields_1B3E0E;
  return v8 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00114FBA) --------------------------------------------------------
unsigned int InitPictureField_114FBA( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6)
{
  unsigned int result; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E028A */
    a5 = (_BYTE *)sub_1E6D6F((char *)a5);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = *a4
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E)
                                                                                        - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4[1]
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2)
                                                                                        - 1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = GetFontColors_12222E();
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a6;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = sub_12B6D4((int)a4);
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a5;
  result = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && result > 0x60 )   /* 1.50 115156: jmp - the hotkey letter stays lower case */
  {
    result = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( result < 0x7B )
    {
      result = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(result + 52) -= 32;
    }
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;


//----- (001151B0) --------------------------------------------------------
char *AddButtonField_1151B0( int a1, int a2, int a3, _WORD *a4, _BYTE *a5, int a6)
{
  char *v6; // eax

  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a5, a6);
  v6 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v6 + 4) = 0;
  LOWORD(v6) = ++numFields_1B3E0E;
  return v6 - 1;
}
// 1151B0: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (0011523B) --------------------------------------------------------
int AddToggleButtonField_11523B( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7)
{
  int v7 = 0; // eax

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a6, a7);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 1;
  HIWORD(v7) = HIWORD(a5);
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  LOWORD(v7) = ++numFields_1B3E0E;
  return v7 - 1;
}
// 11523B: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001152DF) --------------------------------------------------------
int AddLockableButtonField_1152DF( int a1, int a2, int a3, _WORD *a4, int a5, _BYTE *a6, int a7)
{
  int v7 = 0; // eax

  a7 = (int16_t)a7;   /* wave 185: the stack word arg_8 is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a6, a7);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 2;
  HIWORD(v7) = HIWORD(a5);
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  LOWORD(v7) = ++numFields_1B3E0E;
  return v7 - 1;
}
// 1152DF: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115383) --------------------------------------------------------
int AddMultiButtonField_115383( int a1, int a2, int a3, _WORD *a4, int a5, int a6, _BYTE *a7, int a8)
{
  int v8 = 0; // eax

  a8 = (int16_t)a8;   /* wave 185: the stack word arg_C is read as a word */
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  InitPictureField_114FBA(a1, a2, a3, a4, a7, a8);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 3;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a5;
  HIWORD(v8) = HIWORD(a6);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a6;
  LOWORD(v8) = ++numFields_1B3E0E;
  return v8 - 1;
}
// 115383: could not find valid save-restore pair for ebx
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115478) --------------------------------------------------------
unsigned int sub_115478( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
        int a9,
        _BYTE *a10, int a11)
{
  unsigned int v11; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E02CE */
    a10 = (_BYTE *)sub_1E6D6F((char *)a10);
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a7
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a8
                                                                                        + *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a3;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 40) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a11;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a7 <= a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 8) = 6;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a9;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a10;
  v11 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
  if ( !g_orion150 && v11 > 0x60 )   /* 1.50 115674: jmp - the hotkey letter stays lower case */
  {
    v11 = *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52);
    if ( v11 < 0x7B )
    {
      v11 = (unsigned int)fields_184480 + 55 * numFields_1B3E0E;
      *(_BYTE *)(v11 + 52) -= 32;
    }
  }
  LOWORD(v11) = ++numFields_1B3E0E;
  return v11 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001156E2) --------------------------------------------------------
int sub_1156E2( int a1)
{
  char *v1; // eax
  char *v2; // eax
  int16_t v3; // ax
  char *v4; // eax
  char *v5; // eax
  char *v6; // eax
  char *v7; // eax
  int result; // eax
  int16_t v9; // [esp+4h] [ebp-10h]
  int v11; // [esp+Ch] [ebp-8h]
  int16_t v12; // [esp+10h] [ebp-4h]
  int16_t v13; // [esp+10h] [ebp-4h]

  if ( *(_WORD *)((char *)fields_184480 + 55 * a1 + 44) )
  {
    v13 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 6) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 2);
    v3 = GetMouseY_123AE7();
    if ( (int16_t)(v3 + dword_1B3E14) < *(int16_t *)((char *)fields_184480 + 55 * a1 + 6) )
    {
      if ( (int16_t)(v3 + dword_1B3E14) > *(int16_t *)((char *)fields_184480 + 55 * a1 + 2) )
      {
        v11 = ((*(int *)((char *)fields_184480 + 55 * a1 + 38) >> 16) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
            * ((*(int *)((char *)fields_184480 + 55 * a1 + 4) >> 16) - (int16_t)(v3 + dword_1B3E14))
            / v13;
      }
      else
      {
        v5 = (char *)fields_184480 + 55 * a1;
        LOWORD(v5) = *((_WORD *)v5 + 20);
        v11 = (int)v5;
      }
    }
    else
    {
      v4 = (char *)fields_184480 + 55 * a1;
      LOWORD(v4) = *((_WORD *)v4 + 18);
      v11 = (int)v4;
    }
  }
  else
  {
    v12 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 4) - *(_WORD *)((char *)fields_184480 + 55 * a1);
    v9 = GetMouseX_123ABA() + dword_1B3E14;
    if ( v9 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 4) )
    {
      v2 = (char *)fields_184480 + 55 * a1;
      LOWORD(v2) = *((_WORD *)v2 + 18);
      if ( v9 > *(int16_t *)((char *)fields_184480 + 55 * a1) )
        v2 += ((*(int *)((char *)fields_184480 + 55 * a1 + 38) >> 16) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
            * (v9 - *(int16_t *)((char *)fields_184480 + 55 * a1))
            / v12;
      v11 = (int)v2;
    }
    else
    {
      v1 = (char *)fields_184480 + 55 * a1;
      LOWORD(v1) = *((_WORD *)v1 + 20);
      v11 = (int)v1;
    }
  }
  if ( (int16_t)v11 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 24) )
  {
    v6 = (char *)fields_184480 + 55 * a1;
    LOWORD(v6) = *((_WORD *)v6 + 12);
    v11 = (int)v6;
  }
  if ( (int16_t)v11 > *(int16_t *)((char *)fields_184480 + 55 * a1 + 28) )
  {
    v7 = (char *)fields_184480 + 55 * a1;
    LOWORD(v7) = *((_WORD *)v7 + 14);
    v11 = (int)v7;
  }
  result = v11;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = v11;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E14: using guessed type int dword_1B3E14;


//----- (00115994) --------------------------------------------------------
char *sub_115994( int a1)
{
  char *v1; // eax
  char *v2; // eax
  char *result; // eax
  int v4; // [esp+4h] [ebp-10h]
  char *v6; // [esp+Ch] [ebp-8h]
  int16_t v7; // [esp+10h] [ebp-4h]

  v7 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 40) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 36);
  /* vlna 89: bylo `**(int16_t **)(...)`; asm ma `mov eax, [eax+20h] /
     mov ax, [eax]`, tedy ctyrbajtovy ukazatel a JEDNA dereference. */
  v4 = 100
     * (*PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * a1 + 32) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
     / v7
     + 5;
  v1 = (char *)fields_184480 + 55 * a1;
  if ( (int16_t)v4 <= 100 )
  {
    LOWORD(v1) = *((_WORD *)v1 + 18);
    v1 += v7 * (int16_t)v4 / 100;
  }
  else
  {
    LOWORD(v1) = *((_WORD *)v1 + 14);
  }
  v6 = v1;
  if ( (int16_t)v1 > *(int16_t *)((char *)fields_184480 + 55 * a1 + 28) )
  {
    v2 = (char *)fields_184480 + 55 * a1;
    LOWORD(v2) = *((_WORD *)v2 + 14);
    v6 = v2;
  }
  result = v6;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = (_WORD)v6;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00115AC0) --------------------------------------------------------
char *sub_115AC0( int a1)
{
  char *v1; // eax
  char *v2; // eax
  char *result; // eax
  int16_t v4; // [esp+4h] [ebp-10h]
  char *v6; // [esp+Ch] [ebp-8h]
  int16_t v7; // [esp+10h] [ebp-4h]

  v7 = *(_WORD *)((char *)fields_184480 + 55 * a1 + 40) - *(_WORD *)((char *)fields_184480 + 55 * a1 + 36);
  v4 = 100
     * (*PORT_PTR32(int16_t *, (char *)fields_184480 + 55 * a1 + 32) - (*(int *)((char *)fields_184480 + 55 * a1 + 34) >> 16))
     / v7
     - 5;
  v1 = (char *)fields_184480 + 55 * a1;
  if ( v4 >= 0 )
  {
    LOWORD(v1) = *((_WORD *)v1 + 18);
    v1 += v7 * v4 / 100;
  }
  else
  {
    LOWORD(v1) = *((_WORD *)v1 + 12);
  }
  v6 = v1;
  if ( (int16_t)v1 < *(int16_t *)((char *)fields_184480 + 55 * a1 + 24) )
  {
    v2 = (char *)fields_184480 + 55 * a1;
    LOWORD(v2) = *((_WORD *)v2 + 12);
    v6 = v2;
  }
  result = v6;
  *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * a1 + 32) = (_WORD)v6;
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00115BEA) --------------------------------------------------------
char *sub_115BEA( int a1, int a2, int a3, int a4,
        int a5, int a6, int a7,
        int a8, int a9, int a10)
{
  char *v10; // eax
  int i; // [esp+0h] [ebp-20h]
  char *v13; // [esp+4h] [ebp-1Ch]
  char *v14; // [esp+8h] [ebp-18h]

  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  v13 = GetFontColors_12222E();
  v14 = GetFontColors_12222E();
  for ( i = 0; i < 8; ++i )
  {
    byte_1B070C[i] = v13[i];
    byte_1B0704[i] = v14[i];
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = byte_1B070C;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 20) = byte_1B0704;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3 + a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = a4 + a2;
  if ( a6 > 256 )
    a6 = 256;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a6;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = 0;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a9;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a5;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = 0;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 28) = a8;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 48) = a10;
  v10 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v10 + 4) = 11;
  LOWORD(v10) = ++numFields_1B3E0E;
  return v10 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00115E3B) --------------------------------------------------------
char *sub_115E3B( int a1, int a2, int a3,
        int a4, int a5, int a6, int a7, int a8,
        int a9,
        _BYTE *a10, int a11)
{
  char *v11; // eax

  if ( g_orion150 )   /* 1.50: every call goes through sub_1E02E6 */
    a10 = (_BYTE *)sub_1E6D6F((char *)a10);
  if ( numFields_1B3E0E >= maxFields_18447E )
    ExitWithMessage_126487(aTooManyFields, a2);
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E) = a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 2) = a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 10) = GetFontIndex_122201();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 12) = GetFontColors_12222E();
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 20) = GetFontColors_12222E();
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 4) = a3 + a1;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 6) = GetFontHeight_122259() + a2;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 44) = a5;
  *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) = *a10;
  if ( !g_orion150 && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) > 0x60u   /* 1.50 115F8D: jmp - the hotkey letter stays lower case */
    && *((uint8_t *)fields_184480 + 55 * numFields_1B3E0E + 52) < 0x7Bu )
  {
    *((_BYTE *)fields_184480 + 55 * numFields_1B3E0E + 52) -= 32;
  }
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 53) = a11;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 24) = a4;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 32) = a6;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 36) = a7;
  *(_WORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 40) = a8;
  *(_DWORD *)((char *)fields_184480 + 55 * numFields_1B3E0E + 48) = a9;
  v11 = (char *)fields_184480 + 55 * numFields_1B3E0E;
  *((_WORD *)v11 + 4) = 4;
  LOWORD(v11) = ++numFields_1B3E0E;
  return v11 - 1;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (001160AE) --------------------------------------------------------
int16_t sub_1160AE(int a1)
{
  char *v1; // eax
  _WORD *v2; // eax
  int16_t v3; // ax
  int v4 = 0; // eax
  int v5 = 0; // eax
  int v6 = 0; // eax
  int16_t v7; // ax
  int16_t v8; // ax
  int16_t v9; // ax
  int16_t result; // ax
  int v11; // [esp+0h] [ebp-74h]
  _BYTE v12[68]; // [esp+4h] [ebp-70h] BYREF
  int v13; // [esp+48h] [ebp-2Ch]
  int v14; // [esp+4Ch] [ebp-28h]
  char *v15; // [esp+50h] [ebp-24h]
  int v16; // [esp+54h] [ebp-20h]
  int v17; // [esp+58h] [ebp-1Ch]
  int v18; // [esp+5Ch] [ebp-18h]
  int v19; // [esp+60h] [ebp-14h]
  int i; // [esp+64h] [ebp-10h]
  int v21; // [esp+68h] [ebp-Ch]
  int v22; // [esp+6Ch] [ebp-8h]
  _WORD *v23; // [esp+70h] [ebp-4h]

  v17 = a1;
  v21 = 4;
  while ( GetMouseButtons_124075() )
    CallAutoFunction_1192D1();
  HIWORD(dword_1844C2) = 0;
  LOWORD(dword_1844C6) = 0;
  v1 = (char *)fields_184480 + 55 * (int16_t)v17;
  LOWORD(v1) = *((_WORD *)v1 + 22);
  v15 = v1;
  v2 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
  LOWORD(v2) = v2[2] - *v2;
  v23 = v2;
  v16 = 0;
  sub_123A30();
  v13 = 0;
  v22 = 0;
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 12));
  strcpy(v12, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24));
  while ( v12[(int16_t)v13] )
    ++v13;
  while ( 1 )
  {
    v3 = GetStringWidth_12066F((int)v12);
    if ( v3 <= (int16_t)v23 || (int16_t)v13 <= 0 )
      break;
    v13 = 0;
    v12[0] = 0;
  }
  HIWORD(dword_1844C2) = v13;
  if ( (int16_t)v13 >= (int16_t)v15 )
    HIWORD(dword_1844C2) = (_WORD)v15;
  strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24), v12);
  LOWORD(v4) = GetFontHeight_122259();
  v18 = v4;
  sub_1166F5((int16_t)v17, (int)v12);
  v19 = 0;
  while ( (int16_t)v22 != 7181 && (int16_t)v22 != -8179 && !(_WORD)v19 )
  {
    v22 = 0;
    while ( !(_WORD)v22 )
    {
      if ( (_WORD)v19 )
        break;
      v22 = sub_12C5AE();
      if ( !(_WORD)v21 )
        break;
      // PORT (vlna 26 pokr. 53): stejny vzor jako v sub_11CEF5 - `sub_123C48`
      // plni jen AX a horni pulka EAX prezije z predchoziho volani, takze
      // dekompilatorovo `LOWORD(v5) = ...` nad neinicializovanym lokalem
      // hlasi "kliknuto" i kdyz se neklikalo. Testuje se 16bitova hodnota.
      if ( GetMouseButtons_124075() || (uint16_t)sub_123C48() )
      {
        v19 = 1;
        break;
      }
      LOWORD(dword_1844C6) = dword_1844C6 + 1;
      if ( *(int *)((char *)&dword_1844C2 + 2) >> 16 > 2 * (int16_t)v18 - 1 )
        LOWORD(dword_1844C6) = 0;
      sub_1166F5((int16_t)v17, (int)v12);
    }
    if ( !(_WORD)v21 || (_WORD)v19 )
      break;
    HIWORD(v6) = HIWORD(v22);
    v11 = v22;
    if ( (uint16_t)v22 < 0x4BE0u )
    {
      if ( (uint16_t)v11 < 0xE08u )
        goto LABEL_76;
      if ( (uint16_t)v11 > 0xE08u )
      {
        if ( (_WORD)v11 == 7181 )
          goto LABEL_105;
LABEL_76:
        v14 = 0;
        if ( (int16_t)v22 == 283 )
        {
          v19 = 2;
          v14 = 0;
        }
        else
        {
          v22 = (int16_t)v22 % 256;
          if ( (int16_t)v22 > 64 && (int16_t)v22 < 93
            || (int16_t)v22 > 45 && (int16_t)v22 < 59
            || (int16_t)v22 == 32
            || (int16_t)v22 == 45
            || (int16_t)v22 > 96 && (int16_t)v22 < 123 )
          {
            v14 = 1;
          }
        }
        if ( (int16_t)v14 == 1 )
        {
          v16 = 1;
          v12[(int16_t)v13] = v22;
          v12[(int16_t)v13 + 1] = 0;
          if ( (int16_t)v13 < (int16_t)v15 && (v8 = GetStringWidth_12066F((int)v12), v8 <= (int16_t)v23) )
          {
            v12[(int16_t)v13] = 0;
            if ( SHIWORD(dword_1844C2) >= (int16_t)v13 )
            {
              v12[(int16_t)v13++] = v22;
              v12[(int16_t)v13] = 32;
              v12[(int16_t)v13 + 1] = 0;
              if ( (int16_t)v13 < (int16_t)v15 )
              {
                v9 = GetStringWidth_12066F((int)v12);
                if ( v9 <= (int16_t)v23 )
                  ++HIWORD(dword_1844C2);
              }
              v12[(int16_t)v13] = 0;
              LOWORD(dword_1844C6) = 0;
            }
            else
            {
              for ( i = v13; (int16_t)i > SHIWORD(dword_1844C2); --i )
                v12[(int16_t)i] = v12[(int16_t)i - 1];
              ++v13;
              v12[dword_1844C2 >> 16] = v22;
              ++HIWORD(dword_1844C2);
              v12[(int16_t)v13] = 0;
              LOWORD(dword_1844C6) = 0;
            }
          }
          else
          {
            v12[(int16_t)v13] = 0;
          }
        }
        goto LABEL_105;
      }
      if ( (_WORD)v16 )
      {
        if ( (int16_t)v13 > 0 )
        {
          if ( SHIWORD(dword_1844C2) < (int16_t)v13 )
          {
            if ( SHIWORD(dword_1844C2) > 0 )
            {
              LOWORD(v6) = HIWORD(dword_1844C2);
              for ( i = v6; (int16_t)i < (int16_t)v13; ++i )
                v12[(int16_t)i - 1] = v12[(int16_t)i];
              --v13;
              --HIWORD(dword_1844C2);
              LOWORD(dword_1844C6) = 0;
              v12[(int16_t)v13] = 0;
            }
          }
          else
          {
            v12[(int16_t)--v13] = 0;
            --HIWORD(dword_1844C2);
            LOWORD(dword_1844C6) = 0;
          }
        }
      }
      else
      {
        v12[0] = 0;
        v13 = 0;
        HIWORD(dword_1844C2) = 0;
        LOWORD(dword_1844C6) = 0;
        v16 = 1;
      }
    }
    else if ( (uint16_t)v11 <= 0x4BE0u )
    {
      v16 = 1;
      if ( SHIWORD(dword_1844C2) > 0 )
      {
        --HIWORD(dword_1844C2);
        LOWORD(dword_1844C6) = 0;
      }
    }
    else if ( (uint16_t)v11 < 0x53E0u )
    {
      if ( (_WORD)v11 != 19936 )
        goto LABEL_76;
      if ( SHIWORD(dword_1844C2) < (int16_t)v15 && SHIWORD(dword_1844C2) < (int16_t)v13 )
      {
        ++HIWORD(dword_1844C2);
        LOWORD(dword_1844C6) = 0;
        if ( SHIWORD(dword_1844C2) >= (int16_t)v13 )
        {
          v12[(int16_t)v13] = 32;
          v12[(int16_t)v13 + 1] = 0;
          if ( SHIWORD(dword_1844C2) >= (int16_t)v15 || (v7 = GetStringWidth_12066F((int)v12), v7 > (int16_t)v23) )
            --HIWORD(dword_1844C2);
          v12[(int16_t)v13] = 0;
        }
      }
    }
    else
    {
      if ( (uint16_t)v11 > 0x53E0u )
      {
        if ( (_WORD)v11 == 0xE00D )
          goto LABEL_105;
        goto LABEL_76;
      }
      if ( (int16_t)v13 > 0 && SHIWORD(dword_1844C2) < (int16_t)v13 )
      {
        LOWORD(v6) = HIWORD(dword_1844C2);
        for ( i = v6; (int16_t)i < (int16_t)v13; ++i )
          v12[(int16_t)i] = v12[(int16_t)i + 1];
        --v13;
        LOWORD(dword_1844C6) = 0;
        v12[(int16_t)v13] = 0;
      }
    }
LABEL_105:
    sub_1166F5((int16_t)v17, (int)v12);
  }
  strcpy(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 24), v12);
  if ( (_WORD)v19 )
  {
    while ( GetMouseButtons_124075() )
      ;
  }
  result = sub_123A64();
  HIWORD(dword_18448E) = -1;
  HIWORD(dword_1844C2) = 0;
  LOWORD(dword_1844C6) = 0;
  return result;
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;


//----- (001166F5) --------------------------------------------------------
int sub_1166F5(int a1, int a2)
{
  _WORD *v2; // edx
  int v3 = 0; // eax
  int16_t v4; // ax
  _WORD *v5; // edx
  int v6; // eax
  int v7; // eax
  char *v8; // eax
  _WORD *v9; // edx
  int v10; // eax
  char *v11; // eax
  _BYTE v13[64]; // [esp+4h] [ebp-7Ch] BYREF
  _BYTE v14[16]; // [esp+44h] [ebp-3Ch] BYREF
  int v15; // [esp+54h] [ebp-2Ch]
  int v16; // [esp+58h] [ebp-28h]
  int v17; // [esp+5Ch] [ebp-24h]
  char *v18; // [esp+60h] [ebp-20h]
  int v19; // [esp+64h] [ebp-1Ch]
  char *v20; // [esp+68h] [ebp-18h]
  _WORD *v21; // [esp+6Ch] [ebp-14h]
  int v22; // [esp+70h] [ebp-10h]
  int v23; // [esp+74h] [ebp-Ch]
  _BYTE v24[4]; // [esp+78h] [ebp-8h] BYREF
  int v25; // [esp+7Ch] [ebp-4h]

  v19 = a1;
  v15 = a2;
  MarkTime_12C2A0();
  SetPageOff_124D41();
  strcpy(v14, *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19 + 48));
  strcpy(v13, v15);
  CallAutoFunction_1192D1();
  v2 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v19);
  LOWORD(v2) = v2[2] - *v2;
  v21 = v2;
  v17 = v19;
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v19 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19 + 12));
  LOWORD(v3) = GetFontHeight_122259();
  v25 = v3 - 1;
  if ( *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 32) )
    Fill_128C32(
      (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17) - 1),
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17) >> 16,
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) >> 16,
      *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 4) >> 16,
      HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 30)));
  v24[1] = 0;
  v4 = *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 40);
  if ( v4 )
  {
    if ( v4 == 1 )
    {
      v24[0] = v13[dword_1844C2 >> 16];
      v13[dword_1844C2 >> 16] = 0;
      v9 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
      v10 = GetStringWidth_12066F((int)v13);
      LOWORD(v9) = *v9;
      v18 = (char *)v9 + v10;
      v13[dword_1844C2 >> 16] = v24[0];
      if ( !v24[0] )
        v24[0] = 32;
      v23 = GetStringWidth_12066F((int)v24);
      v22 = (*(int *)((char *)&dword_1844C2 + 2) >> 16) % 3;
      if ( (_WORD)v22 || HIWORD(dword_1844C6) )
      {
        if ( !(_WORD)v22 && dword_1844C6 >> 16 == 1 )
          HIWORD(dword_1844C6) = 0;
      }
      else
      {
        HIWORD(dword_1844C6) = 1;
      }
      v11 = (char *)fields_184480 + 55 * (int16_t)v17;
      LOWORD(v11) = *((_WORD *)v11 + 1);
      v20 = &v11[v25];
      if ( HIWORD(dword_1844C6) )
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)((_WORD)v20 + 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)((_WORD)v20 + 1),
          v14[0]);
    }
  }
  else
  {
    v24[0] = v13[dword_1844C2 >> 16];
    v13[dword_1844C2 >> 16] = 0;
    v5 = (_WORD *)((char *)fields_184480 + 55 * (int16_t)v17);
    v6 = GetStringWidth_12066F((int)v13);
    LOWORD(v5) = *v5;
    v18 = (char *)v5 + v6;
    v13[dword_1844C2 >> 16] = v24[0];
    if ( !v24[0] )
      v24[0] = 32;
    v7 = GetStringWidth_12066F((int)v24);
    v23 = v7;
    if ( (int16_t)dword_1844C6 > 0 && (int16_t)dword_1844C6 <= (int16_t)v25 )
    {
      LOWORD(v7) = dword_1844C6;
      v22 = v7;
      v8 = (char *)fields_184480 + 55 * (int16_t)v17;
      LOWORD(v8) = *((_WORD *)v8 + 1);
      v20 = &v8[v25];
      v16 = 0;
      while ( (int16_t)v22 > 0 )
      {
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)((_WORD)v20 - v22 + 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)((_WORD)v20 - v22 + 1),
          (uint8_t)v14[(int16_t)v16++]);
        --v22;
      }
    }
    else if ( (_WORD)dword_1844C6 )
    {
      LOWORD(v7) = dword_1844C6;
      v22 = v25 - (v7 - v25);
      v16 = 0;
      while ( (int16_t)v22 > 0 )
      {
        DrawLine_134D2D(
          (int16_t)v18,
          (int16_t)(v22 + *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) - 1),
          (int16_t)(v23 + (_WORD)v18 + 1),
          (int16_t)(v22 + *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 2) - 1),
          (uint8_t)v13[(int16_t)v25 - (int16_t)v16++ + 63]);
        --v22;
      }
    }
  }
  SetFontStyle_120BB5(
    *(int *)((char *)fields_184480 + 55 * (int16_t)v17 + 8) >> 16,
    *(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v17 + 12));
  Print_1212B3(
    *(_WORD *)((char *)fields_184480 + 55 * (int16_t)v19),
    HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * (int16_t)v19)),
    (int)v13);
  ApplyPaletteChanges_131F7B();
  TogglePages_124ECB();
  return ReleaseTime_12C2C6((int)off_184496 >> 16);
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;


//----- (00117174) --------------------------------------------------------
int16_t sub_117174( int a1)
{
  HIWORD(dword_1B3E10) = a1;
  sub_123C48();
  return sub_123C84();
}
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001171AB) --------------------------------------------------------
int GetInput_1171AB(int a1, int a2, int a3, int a4)
{
  int v4; // eax
  int v6; // [esp+0h] [ebp-Ch]
  int v7 = 0; // [esp+4h] [ebp-8h]

  if ( SHIWORD(dword_1B3E10) <= 0 )
  {
    if ( dword_1B3E10 < 0 )
      HIWORD(dword_1B3E10) = 0;
    if ( numFields_1B3E0E > 1 )
    {
      v4 = sub_11CEF5(numFields_1B3E0E, a2, a3, a4);
      v6 = v4;
      SetPageOff_124D41();
      if ( (_WORD)v6 )
      {
        if ( (v6 & 0x8000u) == 0 )
          LOWORD(v7) = v6;
        else
          v7 = -v6;
        sub_112399(*(uint16_t *)((char *)fields_184480 + 55 * (int16_t)v7 + 53));
      }
      return v6;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    --HIWORD(dword_1B3E10);
    return 0;
  }
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (00117262) --------------------------------------------------------
int16_t sub_117262()
{
  SetMouseList_123E6C((int)unk_18449A, 1);
  HIWORD(dword_1B3E10) = 0;
  HIWORD(dword_18448E) = -1;
  word_1844B0 = 0;
  return ClearFields_11C2F0();
}
// 18448E: using guessed type int dword_18448E;
// 1844B0: using guessed type int16_t word_1844B0;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001172B0) --------------------------------------------------------
void sub_1172B0(int a1, int a2)
{
  ExitWithMemoryInfo_12643D(a1, a2);
}


//----- (001172D4) --------------------------------------------------------
void sub_1172D4()
{
  LOWORD(dword_1844E6) = 0;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (001172FC) --------------------------------------------------------
void sub_1172FC()
{
  LOWORD(dword_1844E6) = 1;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (00117324) --------------------------------------------------------
char *sub_117324( int a1)
{
  char *result; // eax

  result = (char *)fields_184480 + 55 * a1;
  LOWORD(result) = *((_WORD *)result + 4);
  switch ( (int16_t)result )
  {
    case 0:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -1001;
      break;
    case 1:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -1;
      break;
    case 2:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -2;
      break;
    case 3:
      result = (char *)fields_184480 + 55 * a1;
      *((_WORD *)result + 4) = -3;
      break;
    default:
      return result;
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (001173DC) --------------------------------------------------------
int16_t sub_1173DC( int a1)
{
  char *v1; // eax

  LOWORD(v1) = *(_WORD *)((char *)fields_184480 + 55 * a1 + 8);
  if ( (uint16_t)v1 < 0xFFFDu )
  {
    if ( (_WORD)v1 == 0xFC17 )
    {
      v1 = (char *)fields_184480 + 55 * a1;
      *((_WORD *)v1 + 4) = 0;
    }
  }
  else if ( (uint16_t)v1 <= 0xFFFDu )
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 3;
  }
  else if ( (_WORD)v1 == 0xFFFF )
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 1;
  }
  else
  {
    v1 = (char *)fields_184480 + 55 * a1;
    *((_WORD *)v1 + 4) = 2;
  }
  return (int16_t)v1;
}
// 184480: using guessed type _UNKNOWN *fields_184480;


//----- (00117493) --------------------------------------------------------
int sub_117493()
{
  int result; // eax

  *(int *)((char *)&dword_1844E6 + 2) = 1;
  result = sub_11E718();
  *(int *)((char *)&dword_1844E6 + 2) = 0;
  return result;
}
// 1844E6: using guessed type int dword_1844E6;


//----- (001174CB) --------------------------------------------------------
int sub_1174CB()
{
  int v0; // kr04_4
  int16_t v1; // ax
  int16_t v2; // ax
  int16_t v3; // ax
  int16_t v5; // [esp+Ch] [ebp-30h]
  int16_t k; // [esp+Ch] [ebp-30h]
  int16_t j; // [esp+10h] [ebp-2Ch]
  int16_t i; // [esp+10h] [ebp-2Ch]
  int16_t v9; // [esp+10h] [ebp-2Ch]
  int v10; // [esp+14h] [ebp-28h]
  int v11; // [esp+14h] [ebp-28h]
  int v12; // [esp+18h] [ebp-24h]
  int16_t v13; // [esp+1Ch] [ebp-20h]
  _BOOL2 v14; // [esp+28h] [ebp-14h]
  int16_t v15; // [esp+2Ch] [ebp-10h]
  int16_t v16; // [esp+38h] [ebp-4h]

  v15 = HIWORD(dword_1BBA4A);
  v0 = dword_1BBA4E;
  v16 = dword_1BBA52;
  ResetWindow_128BE7();
  SetPageBack_124D7A();
  if ( (_WORD)dword_1844E6 )
  {
    v5 = 1;
    while ( v5 < numFields_1B3E0E )
    {
      if ( HIWORD(dword_18448E) == v5
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 4
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 12
        && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 10 )
      {
        sub_11B05A((char *)v5, 1);
        goto LABEL_5;
      }
      switch ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 8) )
      {
        case 0:
          sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
          FlicDraw_12A478(
            *(_WORD *)((char *)fields_184480 + 55 * v5),
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
            *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
          if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            goto LABEL_46;
          goto LABEL_114;
        case 1:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_46;
          }
          goto LABEL_114;
        case 2:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_53;
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
              goto LABEL_46;
          }
          goto LABEL_114;
        case 3:
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v5 + 28) )
          {
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
            {
              FlicSetFrame_12B753(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44), 1);
            }
            else
            {
              sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            }
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            {
LABEL_53:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              v11 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                *(_WORD *)((char *)fields_184480 + 55 * v5)
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v5)) / 2
              + dword_184492,
                HIWORD(dword_184492)
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v5) >> 16))
              / 2
              + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5))
              - v11,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            }
          }
          else
          {
            sub_12B726(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            FlicDraw_12A478(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44));
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24) && *PORT_PTR32(uint8_t *, (char *)fields_184480 + 55 * v5 + 24) )
            {
LABEL_46:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              v10 = (GetFontHeight_122259() - 1) / 2;
              PrintCentered_1210FD(
                ((*(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16) - *(int16_t *)((char *)fields_184480 + 55 * v5)) / 2
              + *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5))
              + ((*(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16) - (*(int *)((char *)fields_184480 + 55 * v5) >> 16))
              / 2
              - v10,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            }
          }
          goto LABEL_114;
        case 4:
          if ( HIWORD(dword_18448E) != v5 )
          {
            SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
            SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
                *(int *)((char *)fields_184480 + 55 * v5) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 36) )
              PrintRight_1210B7(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 2)),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
            else
              Print_1212B3(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          goto LABEL_114;
        case 6:
          v13 = *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32);
          if ( v13 < *(int16_t *)((char *)fields_184480 + 55 * v5 + 24) )
            v13 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 24);
          if ( v13 > *(int16_t *)((char *)fields_184480 + 55 * v5 + 28) )
            v13 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 28);
          *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) = v13;
          goto LABEL_114;
        case 0xA:
          SetFontStyle_120BB5(*(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16, *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          v12 = sub_122286() / 2;
          if ( !(_WORD)v12 )
            LOWORD(v12) = 1;
          v1 = GetFontHeight_122259();
          if ( *PORT_PTR32(uint16_t *, (char *)fields_184480 + 55 * v5 + 32) == *(_WORD *)((char *)fields_184480 + 55 * v5 + 28) )
          {
            sub_129B84(
              *(_WORD *)((char *)fields_184480 + 55 * v5) - 1,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)) - v12 + 1,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 2)),
              v1 + HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)) + 1,
              *(int *)((char *)fields_184480 + 55 * v5 + 14) >> 16,
              ((uint8_t *)(uintptr_t)*(uint32_t *)((char *)fields_184480 + 55 * v5 + 36)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 40),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 44),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 48));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              *(_WORD *)((char *)fields_184480 + 55 * v5 + 2) + 1,
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          else
          {
            if ( !*(_WORD *)((char *)fields_184480 + 55 * v5 + 18) )
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5),
              *(_WORD *)((char *)fields_184480 + 55 * v5 + 2) + 1,
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
          }
          goto LABEL_114;
        case 0xB:
          if ( HIWORD(dword_1844CE) == v5 )
          {
            v3 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 48);
            if ( v3 < 0 )
            {
              if ( v3 == -1 )
              {
                SetFontStyleShadow_120CCB(
                  HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
                  *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
              }
              else
              {
LABEL_92:
                SetFontStyle_120BB5(
                  *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                  *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
                SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
              }
            }
            else
            {
              if ( v3 != 1 )
                goto LABEL_92;
              sub_120D05(
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              SetFontColors2_120EB9(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 20));
            }
            UseFontColors2_121B8C();
            if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
              Fill_128C32(
                (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
                *(int *)((char *)fields_184480 + 55 * v5) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
                *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
            v14 = dword_1844C6 >> 16 != (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            HIWORD(dword_1844C6) = (*(int *)((char *)&dword_1844C2 + 2) >> 16) / 2;
            LOWORD(dword_1844C6) = dword_1844C6 + 1;
            if ( *(int *)((char *)&dword_1844C2 + 2) >> 16 > 3 )
              LOWORD(dword_1844C6) = 0;
            if ( v14 )
            {
              if ( HIWORD(dword_1844C6) )
              {
                for ( i = 0; byte_1B071C[i] && i < (*(int *)((char *)fields_184480 + 55 * v5 + 42) >> 16) - 1; ++i )
                  ;
                if ( i < (*(int *)((char *)fields_184480 + 55 * v5 + 42) >> 16) - 1 )
                  strcat(byte_1B071C, asc_17A59D);
              }
              else
              {
                for ( j = 0; byte_1B071C[j] != 95 && j < *(int16_t *)((char *)fields_184480 + 55 * v5 + 44); ++j )
                  ;
                byte_1B071C[j] = 0;
              }
            }
            if ( *(_DWORD *)((char *)fields_184480 + 55 * v5 + 28) )
              FlicDraw_12A478(
                *(_WORD *)((char *)fields_184480 + 55 * v5),
                HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 28));
            Print_1212B3(
              *(_WORD *)((char *)fields_184480 + 55 * v5) + 10,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
              (int)byte_1B071C);
            UseFontColors1_121B40();
            goto LABEL_114;
          }
          v2 = *(_WORD *)((char *)fields_184480 + 55 * v5 + 48);
          if ( v2 < 0 )
          {
            if ( v2 != -1 )
            {
LABEL_81:
              SetFontStyle_120BB5(
                *(int *)((char *)fields_184480 + 55 * v5 + 8) >> 16,
                *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
              goto LABEL_82;
            }
            SetFontStyleShadow_120CCB(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          }
          else
          {
            if ( v2 != 1 )
              goto LABEL_81;
            sub_120D05(
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 8)),
              *(_DWORD *)((char *)fields_184480 + 55 * v5 + 12));
          }
LABEL_82:
          if ( *(_WORD *)((char *)fields_184480 + 55 * v5 + 32) )
            Fill_128C32(
              (int16_t)(*(_WORD *)((char *)fields_184480 + 55 * v5) - 1),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5 + 30)));
          Print_1212B3(
            *(_WORD *)((char *)fields_184480 + 55 * v5) + 10,
            HIWORD(*(_DWORD *)((char *)fields_184480 + 55 * v5)),
            *(_DWORD *)((char *)fields_184480 + 55 * v5 + 24));
LABEL_114:
          if ( word_1844CC && *(int *)((char *)fields_184480 + 55 * v5 + 6) >> 16 != 8 )
          {
            EnableClipping_12B634();
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int16_t *)((char *)fields_184480 + 55 * v5),
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DrawLine_134D2D(
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 2) >> 16,
              *(int *)((char *)fields_184480 + 55 * v5 + 4) >> 16,
              SHIWORD(off_1844B2));
            DisableClipping_12B65C();
          }
LABEL_5:
          ++v5;
          break;
        default:
          goto LABEL_114;
      }
    }
  }
  if ( (_WORD)dword_1844CE && helpListCount_1844DA )
  {
    for ( k = 0; k < helpListCount_1844DA; ++k )
    {
      v9 = 5 * k;
      if ( *(int16_t *)(2 * (int16_t)(5 * k) + helpList_1B0838) != -1 )
      {
        EnableClipping_12B634();
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(2 * v9 + helpList_1B0838) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DrawLine_134D2D(
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 2) >> 16,
          *(int *)(helpList_1B0838 + 2 * v9 + 4) >> 16,
          *(int *)(2 * v9 + helpList_1B0838 + 6) >> 16,
          word_1844B6);
        DisableClipping_12B65C();
      }
    }
  }
  return SetWindow_128AB6(v15, SHIWORD(v0), v0, v16);
}
// 13F220: using guessed type int strcat(_DWORD, _DWORD);
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 184492: using guessed type int dword_184492;
// 1844B2: using guessed type _UNKNOWN *off_1844B2;
// 1844B6: using guessed type int16_t word_1844B6;
// 1844C2: using guessed type int dword_1844C2;
// 1844C6: using guessed type int dword_1844C6;
// 1844CC: using guessed type int16_t word_1844CC;
// 1844CE: using guessed type int dword_1844CE;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1844E6: using guessed type int dword_1844E6;
// 1B0838: using guessed type int helpList_1B0838;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1BBA4A: using guessed type int dword_1BBA4A;
// 1BBA4E: using guessed type int dword_1BBA4E;
// 1BBA52: using guessed type int dword_1BBA52;


//----- (00118FD4) --------------------------------------------------------
int16_t sub_118FD4( int result, int a2, int a3)
{
  int16_t v3; // [esp+0h] [ebp-10h]
  int16_t v4; // [esp+4h] [ebp-Ch]
  int16_t v5; // [esp+8h] [ebp-8h]

  v3 = result;
  v4 = a2;
  v5 = a3;
  if ( a2 >= 0 )
  {
    result = a2;
    if ( a2 < 640 && a3 >= 0 )
    {
      result = a3;
      if ( a3 < 480 )
      {
        sub_123A30();
        if ( v3 != HIWORD(dword_18448E) )
        {
          if ( dword_18448E >> 16 == -1 )
          {
            HIWORD(dword_18448E) = v3;
            sub_11B05A((char *)v3, 1);
            if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 4 )
            {
              v4 = GetMouseX_123ABA();
              v5 = GetMouseY_123AE7();
            }
LABEL_23:
            SetMousePosition_123B14(v4, v5);
            return sub_123A64();
          }
          if ( HIWORD(dword_18448E) != v3 )
          {
            if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 != 3
              || *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 3 )
            {
              if ( *(int *)((char *)fields_184480 + 55 * (dword_18448E >> 16) + 6) >> 16 == 10 )
              {
                if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 10
                  && *(_WORD *)((char *)fields_184480 + 55 * v3 + 18) )
                {
                  sub_11B05A((char *)(dword_18448E >> 16), 0);
                }
              }
              else
              {
                sub_11B05A((char *)(dword_18448E >> 16), 0);
              }
            }
            HIWORD(dword_18448E) = v3;
            sub_11B05A((char *)v3, 1);
            if ( *(int *)((char *)fields_184480 + 55 * v3 + 6) >> 16 == 4 )
            {
              v4 = GetMouseX_123ABA();
              v5 = GetMouseY_123AE7();
            }
            goto LABEL_23;
          }
        }
        return sub_123A64();
      }
    }
  }
  return result;
}
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;


//----- (0011919E) --------------------------------------------------------
int sub_11919E(int result)
{
  dword_184488 = result;
  return result;
}
// 184488: using guessed type int dword_184488;


//----- (001191CA) --------------------------------------------------------
int AssignAutoFunction_1191CA(int result, int a2)
{
  autoFunction_1B0840 = result;
  autoFunctionActive_18448C = 1;
  if ( (int16_t)a2 > 0 && (result = (int16_t)a2, (int16_t)a2 < 10) )
  {
    result = a2;
    HIWORD(off_184496) = a2;
  }
  else
  {
    HIWORD(off_184496) = 2;
  }
  return result;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 184496: using guessed type _UNKNOWN *off_184496;
// 1B0840: using guessed type int autoFunction_1B0840;


//----- (00119226) --------------------------------------------------------
int SaveAutoFunction_119226()
{
  int result; // eax

  result = autoFunction_1B0840;
  savedAutoFunction_1B0844 = autoFunction_1B0840;
  return result;
}
// 1B0840: using guessed type int autoFunction_1B0840;
// 1B0844: using guessed type int savedAutoFunction_1B0844;


//----- (0011924F) --------------------------------------------------------
int RestoreAutoFunction_11924F()
{
  int result; // eax

  result = savedAutoFunction_1B0844;
  autoFunction_1B0840 = savedAutoFunction_1B0844;
  autoFunctionActive_18448C = 1;
  return result;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 1B0840: using guessed type int autoFunction_1B0840;
// 1B0844: using guessed type int savedAutoFunction_1B0844;


//----- (00119281) --------------------------------------------------------
void DeactivateAutoFunction_119281()
{
  autoFunctionActive_18448C = 0;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001192A9) --------------------------------------------------------
void ActivateAutoFunction_1192A9()
{
  autoFunctionActive_18448C = 1;
}
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001192D1) --------------------------------------------------------
int CallAutoFunction_1192D1()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
    return autoFunction_1B0840();
  return result;
}
// 1B0840: invalid function type '?' has been ignored
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 1B0840: using guessed type int (*autoFunction_1B0840)(void);


//----- (00119300) --------------------------------------------------------
int sub_119300()
{
  return savedAutoFunction_1B0844();
}
// 1B0844: invalid function type '?' has been ignored
// 1B0844: using guessed type int (*savedAutoFunction_1B0844)(void);


//----- (00119325) --------------------------------------------------------
int sub_119325()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CallAutoFunction_1192D1();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6(1);
    if ( dword_184488 )
      return dword_184488(result);
  }
  else
  {
    MarkTime_12C2A0();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6(1);
    if ( dword_184488 )
      return dword_184488(result);
  }
  return result;
}
// 184488: invalid function type '?' has been ignored
// 184488: using guessed type int (*dword_184488)(_DWORD);
// 18448C: using guessed type int16_t autoFunctionActive_18448C;


//----- (001193A0) --------------------------------------------------------
int sub_1193A0()
{
  int result; // eax

  if ( autoFunctionActive_18448C )
  {
    MarkTime_12C2A0();
    SetPageOff_124D41();
    CallAutoFunction_1192D1();
    TogglePages_124ECB();
    result = ReleaseTime_12C2C6((int)off_184496 >> 16);
  }
  else
  {
    result = TogglePages_124ECB();
  }
  if ( dword_184488 )
    return dword_184488(result);
  return result;
}
// 184488: using guessed type int (*dword_184488)(_DWORD);
// 18448C: using guessed type int16_t autoFunctionActive_18448C;
// 184496: using guessed type _UNKNOWN *off_184496;


//----- (00119400) --------------------------------------------------------
int16_t RestoreFieldCount_119400( int a1)
{
  numFields_1B3E0E = a1 + 1;
  HIWORD(dword_18448E) = -1;
  sub_123C48();
  return sub_123C84();
}
// 18448E: using guessed type int dword_18448E;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;


//----- (00119441) --------------------------------------------------------
int16_t sub_119441()
{
  sub_123C48();
  return sub_123C84();
}


//----- (0011946A) --------------------------------------------------------
int16_t sub_11946A( int result)
{
  HIWORD(off_1844B2) = result;
  return result;
}
// 1844B2: using guessed type _UNKNOWN *off_1844B2;


//----- (001194C4) --------------------------------------------------------
int16_t sub_1194C4()
{
  word_1844E4 = 1;
  sub_123C48();
  return sub_123C84();
}
// 1844E4: using guessed type int16_t word_1844E4;


//----- (001194F6) --------------------------------------------------------
void sub_1194F6()
{
  word_1844E4 = 0;
}
// 1844E4: using guessed type int16_t word_1844E4;


//----- (0011951E) --------------------------------------------------------
int16_t ClearKeyboardBuffer_11951E()
{
  int v0; // eax

  word_1844A6 = 0;
  while ( 1 )
  {
    v0 = (uint8_t)KeyPressed_12C392();
    if ( !v0 )
      break;
    ReadKey_12C2E1();
  }
  while ( GetMouseButtons_124075() )
    sub_1193A0();
  sub_123C48();
  return sub_123C84();
}
// 1844A6: using guessed type int16_t word_1844A6;


//----- (001196B8) --------------------------------------------------------
int SetHelpList_1196B8(int a1, int a2)
{
  int result; // eax

  helpList_1B0838 = a1;
  helpListActive_1844D8 = 1;
  result = a2;
  helpListCount_1844DA = a2;
  return result;
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (001196F7) --------------------------------------------------------
void DeactivateHelpList_1196F7()
{
  helpListActive_1844D8 = 0;
  helpListCount_1844DA = 0;
  helpList_1B0838 = 0;
}
// 1844D8: using guessed type int16_t helpListActive_1844D8;
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (00119732) --------------------------------------------------------
int sub_119732()
{
  int16_t v0; // ax
  int16_t v3; // [esp+4h] [ebp-14h]
  int16_t i; // [esp+Ch] [ebp-Ch]
  int16_t v5; // [esp+10h] [ebp-8h]

  v3 = GetMouseX_123ABA();
  v0 = GetMouseY_123AE7();
  if ( !helpListCount_1844DA )
    return 1;
  for ( i = 0; ; ++i )
  {
    if ( i >= helpListCount_1844DA )
      return 1;
    v5 = 5 * i;
    if ( *(int16_t *)(2 * (int16_t)(5 * i) + helpList_1B0838) != -1
      && v3 >= *(int16_t *)(2 * v5 + helpList_1B0838 + 2)
      && v3 <= *(int16_t *)(2 * v5 + helpList_1B0838 + 6)
      && v0 >= *(int16_t *)(2 * v5 + helpList_1B0838 + 4)
      && v0 <= *(int16_t *)(2 * v5 + helpList_1B0838 + 8) )
    {
      break;
    }
  }
  ShowHelpPage_A59A1(*(int16_t *)(2 * v5 + helpList_1B0838));   /* 119821 [dword_1A8838 + 2 * var_8] */
  return 0;
}
// 1844DA: using guessed type int16_t helpListCount_1844DA;
// 1B0838: using guessed type int helpList_1B0838;


//----- (00119861) --------------------------------------------------------
int16_t SaveFieldState_119861()
{
  dword_1B0828 = numFields_1B3E0E;
  dword_1B0830 = dword_1B3E10 >> 16;
  dword_1B0834 = dword_18448E >> 16;
  dword_1B0820 = word_1844A6;   /* wave 179: asm 0x1198A0 `mov eax, dword ptr unk_17C4A4; sar eax, 10h` */
  dword_1B082C = *(int *)((char *)&dword_1844C6 + 2) >> 16;
  dword_1B0824 = dword_1844CE >> 16;
  fields_184480 = (_UNKNOWN *)((char *)fields_184480 + 55 * numFields_1B3E0E);
  maxFields_18447E -= numFields_1B3E0E;
  return ClearFields_11C2F0();
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 18448E: using guessed type int dword_18448E;
// 1844C6: using guessed type int dword_1844C6;
// 1844CE: using guessed type int dword_1844CE;
// 1B0820: using guessed type int dword_1B0820;
// 1B0824: using guessed type int dword_1B0824;
// 1B0828: using guessed type int dword_1B0828;
// 1B082C: using guessed type int dword_1B082C;
// 1B0830: using guessed type int dword_1B0830;
// 1B0834: using guessed type int dword_1B0834;
// 1B3E0A: using guessed type int dword_1B3E0A;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (001198F9) --------------------------------------------------------
void *RestoreFieldState_1198F9()
{
  void *result; // eax

  numFields_1B3E0E = dword_1B0828;
  HIWORD(dword_1B3E10) = dword_1B0830;
  HIWORD(dword_18448E) = dword_1B0834;
  word_1844A6 = dword_1B0820;
  word_1844CA = dword_1B082C;
  HIWORD(dword_1844CE) = dword_1B0824;
  result = off_184484;
  fields_184480 = off_184484;
  maxFields_18447E = 250;
  return result;
}
// 18447E: using guessed type int16_t maxFields_18447E;
// 184480: using guessed type _UNKNOWN *fields_184480;
// 184484: using guessed type _UNKNOWN *off_184484;
// 18448E: using guessed type int dword_18448E;
// 1844A6: using guessed type int16_t word_1844A6;
// 1844CA: using guessed type int16_t word_1844CA;
// 1844CE: using guessed type int dword_1844CE;
// 1B0820: using guessed type int dword_1B0820;
// 1B0824: using guessed type int dword_1B0824;
// 1B0828: using guessed type int dword_1B0828;
// 1B082C: using guessed type int dword_1B082C;
// 1B0830: using guessed type int dword_1B0830;
// 1B0834: using guessed type int dword_1B0834;
// 1B3E0E: using guessed type int16_t numFields_1B3E0E;
// 1B3E10: using guessed type int dword_1B3E10;


//----- (00119D61) --------------------------------------------------------
int sub_119D61( int a1, int a2, int a3)
{
  int result; // eax
  int16_t i; // [esp+Ch] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 6 )
      break;
    sub_11C358(i + a1 + 3, a2 + 2, *(_BYTE *)(a3 + i + 1));
    sub_11C358(i + a1 + 3, a2 + 3, *(_BYTE *)(a3 + i + 1));
  }
  return result;
}


//----- (0011A2C8) --------------------------------------------------------
int sub_11A2C8()
{
  int result; // eax
  int v1 = 0; // eax
  int v2; // edx
  int v3 = 0; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  _BYTE v7[200]; // [esp+0h] [ebp-E0h] BYREF
  int v8; // [esp+C8h] [ebp-18h]
  int v9; // [esp+CCh] [ebp-14h]
  int v10; // [esp+D0h] [ebp-10h]
  int i; // [esp+D4h] [ebp-Ch]
  int v12; // [esp+D8h] [ebp-8h]
  int v13; // [esp+DCh] [ebp-4h]

  sub_11A7B9();
  for ( i = 0; ; ++i )
  {
    result = (uint8_t)byte_1B3E1C;
    if ( (uint8_t)byte_1B3E1C <= (int16_t)i )
      break;
    if ( *(_BYTE *)(intptr_t)*(uint32_t *)(dword_1B081C + 40 * (int16_t)i) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(40 * (int16_t)i + dword_1B081C + 37), 40 * (int16_t)i + dword_1B081C + 13);
      LOWORD(v1) = GetFontHeight_122259();
      v13 = v1;
      v2 = 40 * (int16_t)i + dword_1B081C;
      LOWORD(v2) = *(_WORD *)(v2 + 10) - *(_WORD *)(v2 + 6);
      v12 = v2 + 1;
      Print_1212B3(
        word_184475 + *(_WORD *)(dword_1B081C + 40 * (int16_t)i + 4),
        HIWORD(*(_DWORD *)(40 * (int16_t)i + dword_1B081C + 4)),
        *(_DWORD *)(40 * (int16_t)i + dword_1B081C));
    }
    if ( dword_1B3E02 >> 16 != -1
      && *(_BYTE *)(40 * (dword_1B3E02 >> 16) + dword_1B081C + 39)
      && (_WORD)i == HIWORD(dword_1B3E02) )
    {
      SetFontStyle_120BB5(*(uint8_t *)(40 * (int16_t)i + dword_1B081C + 37), 40 * (int16_t)i + dword_1B081C + 13);
      LOWORD(v3) = GetFontHeight_122259();
      v13 = v3;
      v4 = dword_1B081C + 40 * (int16_t)i;
      LOWORD(v4) = *(_WORD *)(v4 + 10) - *(_WORD *)(v4 + 6);
      v12 = v4 + 1;
      if ( strlen(*(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16))) < 200 && (uint8_t)byte_1B3E1B < 0xC8u )
      {
        strcpy(v7, *(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16)));
        v7[(uint8_t)byte_1B3E1B] = 0;
        v10 = GetStringWidth_12066F((int)v7);
      }
      else
      {
        v10 = GetStringWidth_12066F(*(_DWORD *)(dword_1B081C + 40 * (dword_1B3E02 >> 16)));
      }
      v5 = 40 * (dword_1B3E02 >> 16) + dword_1B081C;
      LOWORD(v5) = *(_WORD *)(v5 + 4);
      v8 = v10 + v5;
      v6 = dword_1B081C + 40 * (dword_1B3E02 >> 16);
      LOWORD(v6) = *(_WORD *)(v6 + 6);
      v9 = v13 + v6;
      if ( byte_184479 )
        sub_119D61(v8, v9, dword_1B081C + 40 * (dword_1B3E02 >> 16) + 13);
    }
  }
  return result;
}
// 13F37F: using guessed type int strcpy(_DWORD, _DWORD);
// 14432F: using guessed type int strlen(_DWORD);
// 184475: using guessed type int16_t word_184475;
// 184479: using guessed type char byte_184479;
// 1B081C: using guessed type int dword_1B081C;
// 1B3E02: using guessed type int dword_1B3E02;
// 1B3E1B: using guessed type char byte_1B3E1B;
// 1B3E1C: using guessed type char byte_1B3E1C;


