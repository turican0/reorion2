#include <stdarg.h>
#include "orion_common.h"

/* LBX message decoding (0x249F9 - 0x24E96) */

//----- (000249F9) --------------------------------------------------------
char LoadLbxMessage_249F9(char *a1, int a2, char *a3, int a4)
{
  int16_t v5; // di
  int16_t v6; // di
  _DWORD *v7; // eax
  unsigned int v8; // kr04_4
  int16_t v9; // cx
  char result; // al
  char v11[100]; // [esp+0h] [ebp-70h] BYREF
  char *v12; // [esp+64h] [ebp-Ch]
  int v13; // [esp+68h] [ebp-8h]
  int v14; // [esp+6Ch] [ebp-4h]

  v14 = a2;
  v12 = a3;
  v13 = a4;
  v5 = (uint8_t)language_199CAE;
  if ( (uint8_t)language_199CAE > 5u )
    v5 = 0;
  v6 = 6 * v14 + v5;
  ((void (*)(void))ServiceAudioTick_FE8BE)();
  v7 = LbxLoadRecordsTo_126C91((int)a1, v6, (int)v11, 0, 1u, 100);
  ServiceAudioTick_FE8BE(v7, 0, 0, 0);
  v8 = strlen(v11) + 1;
  v9 = v8 - 1;
  if ( (int16_t)(v8 - 1) >= (int16_t)v13 - 1 || v9 >= 99 )
  {
    sprintf(v11, "Message #%d in %s too long (%d).", (int16_t)v14, a1, v9);
    ExitWithMessage_126487(v11, (int16_t)(v8 - 1));
  }
  strcpy(v12, v11);
  return result;
}
// FE8BE: using guessed type int ServiceAudioTick_FE8BE(_DWORD);
// 1265F2: using guessed type _DWORD sprintf(_DWORD, char *, ...);
// 199CAE: using guessed type char language_199CAE;


//----- (00024ACA) --------------------------------------------------------
/* vlna 139: SKUTECNA signatura podle asm (Orion2.exe.lst, cseg01:00024ACA).
   Prolog `enter 0F4h,0` + `push eax/edx/ebx/ecx` + `sub ebp, 82h` uklada
   ctyri registrove argumenty do ramce; IDA z nich udelala neinicializovane
   lokalky v50..v53 (sama to hlasi: "variable 'v51'/'v52' is possibly
   undefined"). `v53` je pritom BUFFER, ktery se cte i prepisuje - proto se
   v portu nedosazovalo do textu nic (na INFO chybelo cislo v "Net Income").
   Skutecne zasobnikove argumenty zacinaji na [ebp_orig+10h] = [ebp'+92h];
   IDA je pojmenovala s posunem 0x10 (arg_82 = offset 92h = argument 1).
   Prirazeni s1..s5 k puvodnim a33..a37 je overene misto po miste proti asm. */
char DecodeMessage_24ACA(
        char *bufEax,      /* eax -> [ebp-0F8h] (IDA var_76) - buffer se sablonou */
        int16_t regEdx,    /* edx -> [ebp-0FCh] (var_7A) */
        int16_t regEbx,    /* ebx -> [ebp-100h] (var_7E) */
        int16_t regEcx,    /* ecx -> [ebp-104h] (var_82) */
        int16_t s1,        /* zasobnikovy argument 1 (arg_82) - cislo pro itoa */
        int16_t s2,        /* 2 (arg_86) */
        int16_t s3,        /* 3 (arg_8A) */
        int16_t s4,        /* 4 (arg_8E) */
        int16_t s5)        /* 5 (arg_92) - velikost ciloveho bufferu */
{
  int16_t v37; // di
  char *v38; // esi
  int v39; // eax
  int16_t v40; // dx
  int16_t v41; // ax
  char *v42; // eax
  char *v43; // edi
  unsigned int v44; // kr08_4
  int v45; // edx
  char *v46; // eax
  int v47; // esi
  int64_t v48; // rax
  char result = 0; // al
  /* vlna 139: ctyri registrove argumenty, ktere ulozil prolog */
  int16_t v50 = regEcx;   /* [ebp-104h] */
  int16_t v51 = regEbx;   /* [ebp-100h] */
  int16_t v52 = regEdx;   /* [ebp-0FCh] */
  char *v53 = bufEax;     /* [ebp-0F8h] - buffer se sablonou */
  char v54[114]; // [esp+82h] [ebp-72h] BYREF
  /* vlna 139: `arg_46` (56h) a `arg_6E` (7Eh) jsou po `sub ebp,82h` UVNITR
     ramce, tedy lokalky - v dekompilatu vystupovaly jako `scratch`
     a `*(_DWORD *)((char *)&a29 + 2)`. Buffer saha do 7Dh, tedy 40 B. */
  char scratch[40];       /* arg_46: sem itoa/sprintf/strcpy sklada vysledek */
  int16_t i;              /* arg_6E: citac smycky (asm `cmp word ptr ..., 0C8h`) */
  unsigned int a1 = 0;    /* ecx pro itoa; asm ho nenastavuje, itoa ho ignoruje */

  v37 = 0;
  for ( i = 0; i < 200; ++i )
  {
    v46 = &v53[i];
    if ( !*v46 )
      break;
    switch ( *v46 )
    {
      case -128:
        v54[v37] = 0;
        v38 = (char *)((uint8_t*)players_197F98 + 3753 * v52 + 1);
        goto LABEL_12;
      case -127:
        v54[v37] = 0;
        v38 = (char *)(113 * v51 + ((uint8_t*)stars_19306C));
        goto LABEL_12;
      case -126:
        v38 = scratch;
        v54[v37] = 0;
        itoa(s1, scratch, 10, a1);
        goto LABEL_12;
      case -125:
        v40 = v52;
        v54[v37] = 0;
        v41 = v50;
        goto LABEL_9;
      case -124:
        v54[v37] = 0;
        v38 = (char *)(3753 * s2 + (uint8_t*)players_197F98 + 1);
        goto LABEL_12;
      case -123:
        v40 = s2;
        v54[v37] = 0;
        v41 = s3;
LABEL_9:
        v42 = GetTechNameWithLevel_10F7A1(v41, v40);
        goto LABEL_10;
      case -122:
        v54[v37] = 0;
        v39 = v52;
        goto LABEL_5;
      case -121:
        v54[v37] = 0;
        v39 = s2;
LABEL_5:
        v38 = (char *)((uint8_t*)players_197F98 + 3753 * v39 + 21);
        goto LABEL_12;
      case -120:
        v54[v37] = 0;
        if ( language_199CAE )
          sprintf(scratch, "%d,%d", stardate_192FD8 / 10, stardate_192FD8 % 10);
        else
          sprintf(scratch, "%d.%d", stardate_192FD8 / 10, stardate_192FD8 % 10);
        goto LABEL_11;
      case -119:
        v54[v37] = 0;
        v42 = GetResearchFieldName_10F772(s4);
        goto LABEL_10;
      case -118:
        v54[v37] = 0;
        v42 = (char *)GetPlanetName_77B28(v51);
LABEL_10:
        strcpy(scratch, v42);
LABEL_11:
        v38 = scratch;
LABEL_12:
        v43 = (char *)v54 - 1;   /* vlna 124: cil je sousedni buffer v54, ne &v53 */
        do
          ++v43;
        while ( *v43 );
        strcpy(v43, v38);
        v44 = strlen(v54) + 1;
        a1 = v44 - 1;
        v37 = v44 - 1;
        break;
      default:
        v45 = v37++;
        v54[v45] = v53[i];
        break;
    }
  }
  v47 = s5;
  v54[v37] = 0;
  if ( strlen(v54) >= v47 - 1 )
  {
    v48 = sprintf(v54, "Decode message too long (%d).\n%s", v47, v53);
    ExitWithMessage_126487(v54, SHIDWORD(v48));
  }
  strcpy(v53, v54);
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 1288C0: using guessed type int itoa(_DWORD, _DWORD, _DWORD, _DWORD);
// 192FD8: using guessed type int stardate_192FD8;
// 19306C: using guessed type int stars_19306C;
// 197F98: using guessed type int (uint8_t*)players_197F98;
// 199CAE: using guessed type char language_199CAE;


//----- (00024D30) --------------------------------------------------------
int DecodeMsgPlayer_24D30(char *a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24D30) */
  return DecodeMessage_24ACA(a1, a2, -1, -1, -1, -1, -1, -1, a3);
}



//----- (00024D4C) --------------------------------------------------------
int DecodeMsgPlayerNum_24D4C(char *a1, int a2, int a3, int a4)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24D4C) */
  return DecodeMessage_24ACA(a1, a2, -1, -1, a3, -1, -1, -1, a4);
}



//----- (00024D6A) --------------------------------------------------------
int DecodeMsgPlayerStar_24D6A(char *a1, int a2, int a3, int a4)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24D6A) */
  return DecodeMessage_24ACA(a1, a2, a3, -1, -1, -1, -1, -1, a4);
}



//----- (00024D83) --------------------------------------------------------
int DecodeMsgPlayerTech_24D83(char *a1, int a2, int a3, int a4)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24D83) */
  return DecodeMessage_24ACA(a1, a2, -1, a3, -1, -1, -1, -1, a4);
}



//----- (00024D9C) --------------------------------------------------------
int DecodeMsgTwoPlayersTech_24D9C(char *a1, int a2, int a3, int a4, int a5)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24D9C) */
  return DecodeMessage_24ACA(a1, a2, -1, -1, -1, a3, a4, -1, a5);
}



//----- (00024DC5) --------------------------------------------------------
int DecodeMsgPlayerTwoTechs_24DC5(char *a1, int a2, int a3, int a4, int a5, int a6)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a6 = (int16_t)a6;   /* wave 185: the stack word arg_4 is read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24DC5) */
  return DecodeMessage_24ACA(a1, a2, -1, a4, -1, a3, a5, -1, a6);
}



//----- (00024DF0) --------------------------------------------------------
int DecodeMsgTwoPlayers_24DF0(char *a1, int a2, int a3, int a4)
{
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24DF0) */
  return DecodeMessage_24ACA(a1, a2, -1, -1, -1, a3, -1, -1, a4);
}



//----- (00024E08) --------------------------------------------------------
/* vlna 139: thunk do DecodeMessage_24ACA - dosadi CISLO do sablony textu.
   asm (cseg01:00024E08):
       push ecx / movsx ebx,bx / push ebx    ; zasobnikovy argument 5 = velikost
       push -1 / push -1 / push -1           ; argumenty 4, 3, 2
       movsx edx,dx / mov ecx,-1 / push edx  ; argument 1 = cislo
     loc_24E1C: mov ebx, ecx                 ; ebx = -1
     loc_24E1E: mov edx, ecx                 ; edx = -1
     loc_24E20: call DecodeMessage_24ACA / pop ecx / retn
   Posledni `push` lezi nejnize, je to tedy argument 1; sedi to i vyznamove -
   argument 1 jde do `itoa` a argument 5 do kontroly delky bufferu.
   Registrove argumenty: eax = buffer (nemeni se), edx = ebx = ecx = -1. */
int DecodeMsgNum_24E08(char *a1, int a2, int a3)
{
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24E08) */
  return DecodeMessage_24ACA(a1, -1, -1, -1, a2, -1, -1, -1, a3);
}



//----- (00024E27) --------------------------------------------------------
int DecodeMsgStar_24E27(char *a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24E27) */
  return DecodeMessage_24ACA(a1, -1, a2, -1, -1, -1, -1, -1, a3);
}



//----- (00024E3E) --------------------------------------------------------
int DecodeMsgField_24E3E(char *a1, int a2, int a3)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24E3E) */
  return DecodeMessage_24ACA(a1, -1, -1, -1, -1, -1, -1, a2, a3);
}



//----- (00024E54) --------------------------------------------------------
int DecodeMsgPlain_24E54(char *a1, int a2)
{
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24E54) */
  return DecodeMessage_24ACA(a1, -1, -1, -1, -1, -1, -1, -1, a2);
}



//----- (00024E73) --------------------------------------------------------
int DecodeMsgPlayerTechPlayer_24E73(char *a1, int a2, int a3, int a4, int a5)
{
  a5 = (int16_t)a5;   /* wave 185: the stack word arg_0 is read as a word */
  a2 = (int16_t)a2;   /* wave 185: the original reads only the low word */
  a3 = (int16_t)a3;   /* wave 185: the original reads only the low word */
  a4 = (int16_t)a4;   /* wave 185: the original reads only the low word */
  /* wave 182: thunk into DecodeMessage_24ACA (asm 0x24E73) */
  return DecodeMessage_24ACA(a1, a2, -1, a3, -1, a4, -1, -1, a5);
}



//----- (00024E96) --------------------------------------------------------
int16_t sub_24E96(int a1)
{
  DrawPictureToBitmap_12F578(dword_19F7C4, a1);
  ClearCursorImage_12E332(0);
  sub_12E1E0(0, 0, (int16_t *)dword_19F7C4, 0);
  return SetMouseList_123E6C((int)defaultMouseList_17CF00, 1);
}
// 19F7C4: using guessed type int dword_19F7C4;


