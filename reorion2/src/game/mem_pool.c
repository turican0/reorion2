#include <stdarg.h>
#include "orion_common.h"

/* memory pool (0x1101F0 - 0x111499) */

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


