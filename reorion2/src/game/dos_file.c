#include <stdarg.h>
#include "orion_common.h"

/* files, MOX.SET path (0x1114D7 - 0x111932) */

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


