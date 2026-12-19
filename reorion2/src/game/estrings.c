#include <stdarg.h>
#include "orion_common.h"

/* ESTRINGS (0xCDF5C - 0xCED16) */

//----- (000CDF5C) --------------------------------------------------------
int GetEString_CDF5C( int a1)
{
  a1 = (int16_t)a1;   /* wave 162: asm starts with `cwde` - only AX is used */
  return eStrings_1A6578[a1];
}
// 1A6578: using guessed type int eStrings_1A6578[368];


//----- (000CDF65) --------------------------------------------------------
int LoadEStrings_CDF65(int a1, int a2, char *a3)
{
  char *v3; // eax
  int i; // edx
  int result; // eax
  _DWORD *v6; // edi
  char *v7; // esi
  _DWORD *v8; // edi
  char *v9; // esi

  switch ( language_199CAE )
  {
    case 0:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstringsLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
LABEL_13:
      a3 = v3;
      break;
    case 1:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstrgermLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
      goto LABEL_13;
    case 2:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstrfrenLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
      goto LABEL_13;
    case 3:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstrspanLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
      goto LABEL_13;
    case 4:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstritalLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
      goto LABEL_13;
    case 5:
      v3 = (char *)LbxLoadRecordsTo_126C91((int)aEstrpoliLbx, 0, (int)&eStringsData_1A1370, 0, 1u, 21000);
      goto LABEL_13;
  }
  for ( i = 0; (unsigned int)(int16_t)i < 0x32C; ++i )
  {
    eStrings_1A6578[(int16_t)i] = (int)a3;
    a3 += strlen(a3) + 1;
  }
  // PORT: the original `if (a3 > (char*)eStrings_1A6578) ExitWithMessage_126487(aYouBlewTheArra, i);`
  // (Debug/diss/Orion2.exe.asm LoadEStrings_CDF65: `cmp ebx, offset dword_19E578; jbe ...`)
  // is an unsigned-address sanity check that only made sense in the original DOS4GW
  // flat memory layout, where the resource pool a3 points into and this static
  // array happened to sit in a specific relative order. In a modern process the
  // heap-allocated a3 (from LbxLoadRecordsTo_126C91's PoolAlloc-backed loader) is unrelated to
  // eStrings_1A6578's static address and typically compares greater regardless of
  // whether the 812 strings actually fit - it always fired here (wave 23), even
  // though the loop itself completed correctly. Dropped; the loop bound (0x32C)
  // is the real overflow guard now that eStrings_1A6578 is sized to match it.
  result = InitEStringTables_CE0E5();
  /* wave 180: v6 = the VALUE of dword_1A6B38 (asm 0xCE05F mov edi, dword_19EB38) -
     entry 368 of the table filled above; the file name goes into that string. */
  if ( language_199CAE == 1 )
  {
    v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
    v7 = aMaingermLbx;
  }
  else if ( language_199CAE )
  {
    switch ( language_199CAE )
    {
      case 2:
        v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
        v7 = aMainfrenLbx;
        break;
      case 3:
        v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
        v7 = aMainspanLbx;
        break;
      case 4:
        v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
        v7 = aMainitalLbx;
        break;
      case 5:
        v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
        v7 = aMainpoliLbx;
        break;
      default:
        return result;
    }
  }
  else
  {
    v6 = (_DWORD *)(intptr_t)*(int *)dword_1A6B38;
    v7 = aMaintextLbx;
  }
  *v6 = *(_DWORD *)v7;
  v9 = v7 + 4;
  v8 = v6 + 1;
  *v8 = *(_DWORD *)v9;
  v9 += 4;
  *++v8 = *(_DWORD *)v9;
  *((_BYTE *)v8 + 4) = v9[4];
  return result;
}
// 199CAE: using guessed type char language_199CAE;
// 1A6578: using guessed type int eStrings_1A6578[368];
// 1A6B38: using guessed type int dword_1A6B38;


//----- (000CE0E5) --------------------------------------------------------
int InitEStringTables_CE0E5()
{
  int result; // eax

  dword_197FA0[0] = GetEString_CDF5C(616);
  dword_197FA4 = GetEString_CDF5C(617);
  dword_197FA8 = GetEString_CDF5C(618);
  dword_197FAC = GetEString_CDF5C(619);
  dword_197FB0 = GetEString_CDF5C(620);
  dword_197FB4 = GetEString_CDF5C(621);
  dword_197FB8 = GetEString_CDF5C(622);
  dword_192210[0] = GetEString_CDF5C(623);
  dword_192214 = GetEString_CDF5C(624);
  dword_192218 = GetEString_CDF5C(625);
  dword_19221C = GetEString_CDF5C(626);
  dword_192220 = GetEString_CDF5C(627);
  dword_192224 = GetEString_CDF5C(628);
  dword_199150[0] = GetEString_CDF5C(629);
  dword_199154 = GetEString_CDF5C(630);
  dword_199158 = GetEString_CDF5C(631);
  dword_19915C = GetEString_CDF5C(632);
  dword_199160 = GetEString_CDF5C(633);
  dword_199164 = GetEString_CDF5C(634);
  dword_199168 = GetEString_CDF5C(635);
  dword_192228[0] = GetEString_CDF5C(636);
  dword_19222C = GetEString_CDF5C(637);
  dword_192230 = GetEString_CDF5C(638);
  dword_192234 = GetEString_CDF5C(639);
  dword_192238 = GetEString_CDF5C(640);
  dword_19223C = GetEString_CDF5C(641);
  dword_192240 = GetEString_CDF5C(642);
  dword_192244 = GetEString_CDF5C(643);
  dword_192630[0] = GetEString_CDF5C(645);
  dword_192634 = GetEString_CDF5C(646);
  dword_192638 = GetEString_CDF5C(647);
  dword_19263C = GetEString_CDF5C(648);
  dword_192640 = GetEString_CDF5C(649);
  dword_192644[0] = GetEString_CDF5C(650);
  dword_192648 = GetEString_CDF5C(651);
  dword_19264C = GetEString_CDF5C(652);
  dword_192650 = GetEString_CDF5C(653);
  dword_192654 = GetEString_CDF5C(654);
  dword_192658 = GetEString_CDF5C(655);
  dword_19265C = GetEString_CDF5C(656);
  dword_192660 = GetEString_CDF5C(657);
  dword_192664 = GetEString_CDF5C(658);
  dword_192668 = GetEString_CDF5C(659);
  dword_19266C = GetEString_CDF5C(173);
  dword_192670 = GetEString_CDF5C(246);
  dword_192674 = GetEString_CDF5C(272);
  dword_192678 = GetEString_CDF5C(281);
  dword_19267C = GetEString_CDF5C(324);
  dword_192C08[0] = GetEString_CDF5C(142);
  dword_192C0C = GetEString_CDF5C(660);
  dword_192C10 = GetEString_CDF5C(661);
  dword_192C14 = GetEString_CDF5C(662);
  dword_192C18 = GetEString_CDF5C(663);
  dword_192C1C = GetEString_CDF5C(664);
  dword_192C20 = GetEString_CDF5C(665);
  dword_192C24 = GetEString_CDF5C(666);
  dword_192C28 = GetEString_CDF5C(667);
  dword_192C2C = GetEString_CDF5C(668);
  dword_192C30 = GetEString_CDF5C(669);
  dword_192C34 = GetEString_CDF5C(670);
  dword_192C38 = GetEString_CDF5C(671);
  dword_192C3C = GetEString_CDF5C(672);
  dword_192C40 = GetEString_CDF5C(673);
  dword_192C44 = GetEString_CDF5C(674);
  dword_192C48 = GetEString_CDF5C(675);
  dword_192C58 = GetEString_CDF5C(676);
  dword_192C5C = GetEString_CDF5C(677);
  dword_192C60 = GetEString_CDF5C(678);
  dword_192C64 = GetEString_CDF5C(679);
  dword_192C68 = GetEString_CDF5C(680);
  dword_192C6C = GetEString_CDF5C(681);
  dword_192C70 = GetEString_CDF5C(682);
  dword_192BE0[0] = GetEString_CDF5C(683);
  dword_192BE4 = GetEString_CDF5C(480);
  dword_192BE8 = GetEString_CDF5C(371);
  dword_192BEC = GetEString_CDF5C(360);
  dword_192BF0 = GetEString_CDF5C(323);
  dword_192BF4[0] = GetEString_CDF5C(684);
  dword_192BF8 = GetEString_CDF5C(423);
  dword_192BFC = GetEString_CDF5C(685);
  dword_192C00 = GetEString_CDF5C(450);
  dword_192C04 = GetEString_CDF5C(686);
  dword_192C74[0] = GetEString_CDF5C(687);
  dword_192C78 = GetEString_CDF5C(688);
  dword_192C7C = GetEString_CDF5C(689);
  dword_192C4C = GetEString_CDF5C(690);
  dword_192C50 = GetEString_CDF5C(691);
  dword_192C54 = GetEString_CDF5C(692);
  dword_18F9E8 = GetEString_CDF5C(693);
  dword_18F9EC = GetEString_CDF5C(694);
  dword_18F9F0 = GetEString_CDF5C(695);
  dword_18F9F4 = GetEString_CDF5C(696);
  dword_18F9B8[0] = GetEString_CDF5C(697);
  dword_18F9BC = GetEString_CDF5C(698);
  dword_18F9C0 = GetEString_CDF5C(699);
  dword_18F9C4 = GetEString_CDF5C(700);
  dword_18F9C8 = GetEString_CDF5C(701);
  dword_18F9CC = GetEString_CDF5C(702);
  dword_18F9D0 = GetEString_CDF5C(703);
  dword_18F9D4 = GetEString_CDF5C(704);
  dword_18F9D8 = GetEString_CDF5C(705);
  dword_18F9DC = GetEString_CDF5C(706);
  dword_18F9E0 = GetEString_CDF5C(707);
  dword_18F9E4 = GetEString_CDF5C(708);
  dword_18F968 = GetEString_CDF5C(709);
  dword_18F96C = GetEString_CDF5C(710);
  dword_18F970 = GetEString_CDF5C(711);
  dword_18F974 = GetEString_CDF5C(712);
  dword_18F978 = GetEString_CDF5C(713);
  dword_18F97C = GetEString_CDF5C(714);
  dword_18F980 = GetEString_CDF5C(715);
  dword_18F984 = GetEString_CDF5C(716);
  dword_18F988 = GetEString_CDF5C(717);
  dword_18F98C = GetEString_CDF5C(718);
  dword_18F990[0] = GetEString_CDF5C(539);
  dword_18F994 = GetEString_CDF5C(719);
  dword_18F998 = GetEString_CDF5C(720);
  dword_18F99C = GetEString_CDF5C(721);
  dword_18F9A0 = GetEString_CDF5C(722);
  dword_18F9A4 = GetEString_CDF5C(399);
  dword_18F9A8 = GetEString_CDF5C(501);
  dword_18F9AC = GetEString_CDF5C(184);
  dword_18F9B0 = GetEString_CDF5C(723);
  dword_18F9B4 = GetEString_CDF5C(303);
  dword_17D222 = GetEString_CDF5C(724);
  dword_17D234 = GetEString_CDF5C(725);
  dword_17D246 = GetEString_CDF5C(726);
  dword_17D258 = GetEString_CDF5C(727);
  dword_17D26A = GetEString_CDF5C(623);
  dword_17D27C = GetEString_CDF5C(728);
  dword_17D28E = GetEString_CDF5C(729);
  dword_17D2A0 = GetEString_CDF5C(730);
  dword_17D2B2 = GetEString_CDF5C(731);
  dword_17D2C4 = GetEString_CDF5C(732);
  dword_17D2D6 = GetEString_CDF5C(733);
  dword_17D2E8 = GetEString_CDF5C(734);
  dword_17D2FA = GetEString_CDF5C(735);
  dword_17D30C = GetEString_CDF5C(736);
  dword_17D31E = GetEString_CDF5C(737);
  dword_17D330 = GetEString_CDF5C(738);
  dword_17D342 = GetEString_CDF5C(739);
  dword_17D354 = GetEString_CDF5C(740);
  dword_17D366 = GetEString_CDF5C(741);
  dword_17D378 = GetEString_CDF5C(742);
  dword_17D38A = GetEString_CDF5C(743);
  dword_17D39C = GetEString_CDF5C(744);
  dword_17D3AE = GetEString_CDF5C(745);
  dword_17D3C0 = GetEString_CDF5C(746);
  dword_17D3D2 = GetEString_CDF5C(747);
  dword_17D3E4 = GetEString_CDF5C(748);
  dword_17D3F6 = GetEString_CDF5C(749);
  dword_17D408 = GetEString_CDF5C(750);
  dword_17D41A = GetEString_CDF5C(751);
  dword_17D42C = GetEString_CDF5C(752);
  dword_17D43E = GetEString_CDF5C(753);
  dword_17D450 = GetEString_CDF5C(754);
  dword_17D462 = GetEString_CDF5C(755);
  dword_17D474 = GetEString_CDF5C(756);
  dword_17D486 = GetEString_CDF5C(757);
  dword_17D498 = GetEString_CDF5C(758);
  dword_17D4AA = GetEString_CDF5C(759);
  dword_17D4BC = GetEString_CDF5C(760);
  dword_17D4CE = GetEString_CDF5C(761);
  dword_17D4E0 = GetEString_CDF5C(762);
  dword_17D4F2 = GetEString_CDF5C(672);
  dword_17D504 = GetEString_CDF5C(763);
  dword_17D516 = GetEString_CDF5C(764);
  dword_17D528 = GetEString_CDF5C(765);
  dword_17D53A = GetEString_CDF5C(766);
  dword_17D54C = GetEString_CDF5C(767);
  dword_17D55E = GetEString_CDF5C(768);
  dword_17D570 = GetEString_CDF5C(769);
  dword_17D582 = GetEString_CDF5C(770);
  dword_17D594 = GetEString_CDF5C(771);
  dword_17D5A6 = GetEString_CDF5C(772);
  dword_17D5B8 = GetEString_CDF5C(773);
  dword_17D5CA = GetEString_CDF5C(774);
  dword_17D5DC = GetEString_CDF5C(775);
  dword_193130 = GetEString_CDF5C(731);
  dword_193134 = GetEString_CDF5C(735);
  dword_193138 = GetEString_CDF5C(739);
  dword_19313C = GetEString_CDF5C(745);
  dword_193140 = GetEString_CDF5C(747);
  dword_193144 = GetEString_CDF5C(749);
  dword_193148 = GetEString_CDF5C(761);
  dword_19314C = GetEString_CDF5C(764);
  dword_193150 = GetEString_CDF5C(768);
  dword_190430[0] = GetEString_CDF5C(776);
  dword_190434 = GetEString_CDF5C(777);
  dword_190438 = GetEString_CDF5C(778);
  dword_19043C = GetEString_CDF5C(779);
  dword_190440 = GetEString_CDF5C(780);
  dword_190444 = GetEString_CDF5C(781);
  dword_190448[0] = GetEString_CDF5C(782);
  dword_19044C = GetEString_CDF5C(783);
  dword_190450 = GetEString_CDF5C(784);
  dword_190454 = GetEString_CDF5C(785);
  dword_190458 = GetEString_CDF5C(786);
  dword_19045C = GetEString_CDF5C(787);
  result = dword_1A6F88;
  dword_199170 = dword_1A6F88;
  return result;
}
// 17D222: using guessed type int dword_17D222;
// 17D234: using guessed type int dword_17D234;
// 17D246: using guessed type int dword_17D246;
// 17D258: using guessed type int dword_17D258;
// 17D26A: using guessed type int dword_17D26A;
// 17D27C: using guessed type int dword_17D27C;
// 17D28E: using guessed type int dword_17D28E;
// 17D2A0: using guessed type int dword_17D2A0;
// 17D2B2: using guessed type int dword_17D2B2;
// 17D2C4: using guessed type int dword_17D2C4;
// 17D2D6: using guessed type int dword_17D2D6;
// 17D2E8: using guessed type int dword_17D2E8;
// 17D2FA: using guessed type int dword_17D2FA;
// 17D30C: using guessed type int dword_17D30C;
// 17D31E: using guessed type int dword_17D31E;
// 17D330: using guessed type int dword_17D330;
// 17D342: using guessed type int dword_17D342;
// 17D354: using guessed type int dword_17D354;
// 17D366: using guessed type int dword_17D366;
// 17D378: using guessed type int dword_17D378;
// 17D38A: using guessed type int dword_17D38A;
// 17D39C: using guessed type int dword_17D39C;
// 17D3AE: using guessed type int dword_17D3AE;
// 17D3C0: using guessed type int dword_17D3C0;
// 17D3D2: using guessed type int dword_17D3D2;
// 17D3E4: using guessed type int dword_17D3E4;
// 17D3F6: using guessed type int dword_17D3F6;
// 17D408: using guessed type int dword_17D408;
// 17D41A: using guessed type int dword_17D41A;
// 17D42C: using guessed type int dword_17D42C;
// 17D43E: using guessed type int dword_17D43E;
// 17D450: using guessed type int dword_17D450;
// 17D462: using guessed type int dword_17D462;
// 17D474: using guessed type int dword_17D474;
// 17D486: using guessed type int dword_17D486;
// 17D498: using guessed type int dword_17D498;
// 17D4AA: using guessed type int dword_17D4AA;
// 17D4BC: using guessed type int dword_17D4BC;
// 17D4CE: using guessed type int dword_17D4CE;
// 17D4E0: using guessed type int dword_17D4E0;
// 17D4F2: using guessed type int dword_17D4F2;
// 17D504: using guessed type int dword_17D504;
// 17D516: using guessed type int dword_17D516;
// 17D528: using guessed type int dword_17D528;
// 17D53A: using guessed type int dword_17D53A;
// 17D54C: using guessed type int dword_17D54C;
// 17D55E: using guessed type int dword_17D55E;
// 17D570: using guessed type int dword_17D570;
// 17D582: using guessed type int dword_17D582;
// 17D594: using guessed type int dword_17D594;
// 17D5A6: using guessed type int dword_17D5A6;
// 17D5B8: using guessed type int dword_17D5B8;
// 17D5CA: using guessed type int dword_17D5CA;
// 17D5DC: using guessed type int dword_17D5DC;
// 18F968: using guessed type int dword_18F968;
// 18F96C: using guessed type int dword_18F96C;
// 18F970: using guessed type int dword_18F970;
// 18F974: using guessed type int dword_18F974;
// 18F978: using guessed type int dword_18F978;
// 18F97C: using guessed type int dword_18F97C;
// 18F980: using guessed type int dword_18F980;
// 18F984: using guessed type int dword_18F984;
// 18F988: using guessed type int dword_18F988;
// 18F98C: using guessed type int dword_18F98C;
// 18F990: using guessed type int dword_18F990[];
// 18F994: using guessed type int dword_18F994;
// 18F998: using guessed type int dword_18F998;
// 18F99C: using guessed type int dword_18F99C;
// 18F9A0: using guessed type int dword_18F9A0;
// 18F9A4: using guessed type int dword_18F9A4;
// 18F9A8: using guessed type int dword_18F9A8;
// 18F9AC: using guessed type int dword_18F9AC;
// 18F9B0: using guessed type int dword_18F9B0;
// 18F9B4: using guessed type int dword_18F9B4;
// 18F9B8: using guessed type int dword_18F9B8[];
// 18F9BC: using guessed type int dword_18F9BC;
// 18F9C0: using guessed type int dword_18F9C0;
// 18F9C4: using guessed type int dword_18F9C4;
// 18F9C8: using guessed type int dword_18F9C8;
// 18F9CC: using guessed type int dword_18F9CC;
// 18F9D0: using guessed type int dword_18F9D0;
// 18F9D4: using guessed type int dword_18F9D4;
// 18F9D8: using guessed type int dword_18F9D8;
// 18F9DC: using guessed type int dword_18F9DC;
// 18F9E0: using guessed type int dword_18F9E0;
// 18F9E4: using guessed type int dword_18F9E4;
// 18F9E8: using guessed type int dword_18F9E8;
// 18F9EC: using guessed type int dword_18F9EC;
// 18F9F0: using guessed type int dword_18F9F0;
// 18F9F4: using guessed type int dword_18F9F4;
// 190430: using guessed type int dword_190430[];
// 190434: using guessed type int dword_190434;
// 190438: using guessed type int dword_190438;
// 19043C: using guessed type int dword_19043C;
// 190440: using guessed type int dword_190440;
// 190444: using guessed type int dword_190444;
// 190448: using guessed type int dword_190448[];
// 19044C: using guessed type int dword_19044C;
// 190450: using guessed type int dword_190450;
// 190454: using guessed type int dword_190454;
// 190458: using guessed type int dword_190458;
// 19045C: using guessed type int dword_19045C;
// 192210: using guessed type int dword_192210;
// 192214: using guessed type int dword_192214;
// 192218: using guessed type int dword_192218;
// 19221C: using guessed type int dword_19221C;
// 192220: using guessed type int dword_192220;
// 192224: using guessed type int dword_192224;
// 192228: using guessed type int dword_192228[];
// 19222C: using guessed type int dword_19222C;
// 192230: using guessed type int dword_192230;
// 192234: using guessed type int dword_192234;
// 192238: using guessed type int dword_192238;
// 19223C: using guessed type int dword_19223C;
// 192240: using guessed type int dword_192240;
// 192244: using guessed type int dword_192244;
// 192630: using guessed type int dword_192630[];
// 192634: using guessed type int dword_192634;
// 192638: using guessed type int dword_192638;
// 19263C: using guessed type int dword_19263C;
// 192640: using guessed type int dword_192640;
// 192644: using guessed type int dword_192644[];
// 192648: using guessed type int dword_192648;
// 19264C: using guessed type int dword_19264C;
// 192650: using guessed type int dword_192650;
// 192654: using guessed type int dword_192654;
// 192658: using guessed type int dword_192658;
// 19265C: using guessed type int dword_19265C;
// 192660: using guessed type int dword_192660;
// 192664: using guessed type int dword_192664;
// 192668: using guessed type int dword_192668;
// 19266C: using guessed type int dword_19266C;
// 192670: using guessed type int dword_192670;
// 192674: using guessed type int dword_192674;
// 192678: using guessed type int dword_192678;
// 19267C: using guessed type int dword_19267C;
// 192BE0: using guessed type int dword_192BE0[];
// 192BE4: using guessed type int dword_192BE4;
// 192BE8: using guessed type int dword_192BE8;
// 192BEC: using guessed type int dword_192BEC;
// 192BF0: using guessed type int dword_192BF0;
// 192BF4: using guessed type int dword_192BF4[];
// 192BF8: using guessed type int dword_192BF8;
// 192BFC: using guessed type int dword_192BFC;
// 192C00: using guessed type int dword_192C00;
// 192C04: using guessed type int dword_192C04;
// 192C08: using guessed type int dword_192C08;
// 192C0C: using guessed type int dword_192C0C;
// 192C10: using guessed type int dword_192C10;
// 192C14: using guessed type int dword_192C14;
// 192C18: using guessed type int dword_192C18;
// 192C1C: using guessed type int dword_192C1C;
// 192C20: using guessed type int dword_192C20;
// 192C24: using guessed type int dword_192C24;
// 192C28: using guessed type int dword_192C28;
// 192C2C: using guessed type int dword_192C2C;
// 192C30: using guessed type int dword_192C30;
// 192C34: using guessed type int dword_192C34;
// 192C38: using guessed type int dword_192C38;
// 192C3C: using guessed type int dword_192C3C;
// 192C40: using guessed type int dword_192C40;
// 192C44: using guessed type int dword_192C44;
// 192C48: using guessed type int dword_192C48;
// 192C4C: using guessed type int dword_192C4C;
// 192C50: using guessed type int dword_192C50;
// 192C54: using guessed type int dword_192C54;
// 192C58: using guessed type int dword_192C58;
// 192C5C: using guessed type int dword_192C5C;
// 192C60: using guessed type int dword_192C60;
// 192C64: using guessed type int dword_192C64;
// 192C68: using guessed type int dword_192C68;
// 192C6C: using guessed type int dword_192C6C;
// 192C70: using guessed type int dword_192C70;
// 192C74: using guessed type int dword_192C74[];
// 192C78: using guessed type int dword_192C78;
// 192C7C: using guessed type int dword_192C7C;
// 193130: using guessed type int dword_193130;
// 193134: using guessed type int dword_193134;
// 193138: using guessed type int dword_193138;
// 19313C: using guessed type int dword_19313C;
// 193140: using guessed type int dword_193140;
// 193144: using guessed type int dword_193144;
// 193148: using guessed type int dword_193148;
// 19314C: using guessed type int dword_19314C;
// 193150: using guessed type int dword_193150;
// 197FA0: using guessed type int dword_197FA0;
// 197FA4: using guessed type int dword_197FA4;
// 197FA8: using guessed type int dword_197FA8;
// 197FAC: using guessed type int dword_197FAC;
// 197FB0: using guessed type int dword_197FB0;
// 197FB4: using guessed type int dword_197FB4;
// 197FB8: using guessed type int dword_197FB8;
// 199150: using guessed type int dword_199150[];
// 199154: using guessed type int dword_199154;
// 199158: using guessed type int dword_199158;
// 19915C: using guessed type int dword_19915C;
// 199160: using guessed type int dword_199160;
// 199164: using guessed type int dword_199164;
// 199168: using guessed type int dword_199168;
// 199170: using guessed type int dword_199170;
// 1A6F88: using guessed type int dword_1A6F88;


//----- (000CEC99) --------------------------------------------------------
int sub_CEC99(int a1, int a2, _WORD *a3)
{
  int16_t v3; // cx
  char *v4; // eax
  _WORD *v5; // eax
  int result; // eax
  _BYTE v8[500]; // [esp+0h] [ebp-1F4h] BYREF

  a2 = (int16_t)a2;   /* wave 181: the original reads only the low word (movsx) */
  v3 = 11 * *a3;
  v4 = (char *)GetEString_CDF5C(75);
  sprintf(v8, v4, &unk_179F43, a1, &unk_179F40, a2);
  SetColonyFont_BB04E(2u);
  v5 = (_WORD *)LbxCacheLoad_127C27((int)aColgcbtLbx, 21, lbxCachePool_193174);
  result = PrintWrappedTextAltEx_103BC4(0xBu, v3 + 339, *v5 - 18, (int)v8, 0);
  ++*a3;
  return result;
}
// 1265F2: using guessed type int64_t sprintf(_DWORD, char *, ...);
// 193174: using guessed type int lbxCachePool_193174;


//----- (000CED16) --------------------------------------------------------
int sub_CED16(int result, _WORD *a2)
{
  uint8_t *v2; // esi

  v2 = (uint8_t *)result;
  if ( *(_BYTE *)(result + 36) )
    result = sub_CEC99((int)off_17E0EE, *(uint8_t *)(result + 36), a2);
  if ( v2[41] )
    result = sub_CEC99(*(int *)((char *)&off_17E079 + 13 * v2[41]), v2[42], a2);
  if ( v2[43] )
    result = sub_CEC99(*(int *)((char *)&off_17E079 + 13 * v2[43]), v2[44], a2);
  if ( v2[45] )
    return sub_CEC99(*(int *)((char *)&off_17E079 + 13 * v2[45]), v2[46], a2);
  return result;
}
// 17E079: using guessed type _UNKNOWN *off_17E079;
// 17E0EE: using guessed type _UNKNOWN *off_17E0EE;


