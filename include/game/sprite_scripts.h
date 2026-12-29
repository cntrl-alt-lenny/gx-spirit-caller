#ifndef GAME_SPRITE_SCRIPTS_H_
#define GAME_SPRITE_SCRIPTS_H_

#include "game/script_player.h"

/* Each list begins with the marker read by Script_Open. Commands follow it or occupy separate arrays. */

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[25];
} SpriteScript_020ce420;
extern SpriteScript_020ce420 gEffectE0000Script;

typedef struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[15];
    u32 commands1[45];
    u32 commands2[7];
    u32 commands3[11];
} SpriteScript_020ce4f0;
extern SpriteScript_020ce4f0 gEffectE0001Script;

typedef struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[7];
    u32 commands1[4];
    u32 commands2[20];
    u32 commands3[7];
    u32 commands4[4];
    u32 commands5[28];
    u32 commands6[6];
    u32 commands7[5];
    u32 commands8[7];
    u32 commands9[10];
    u32 commands10[7];
    u32 commands11[10];
    u32 commands12[8];
    u32 commands13[5];
} SpriteScript_020ce650;
extern SpriteScript_020ce650 gEffectE0002Script;

typedef struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[19];
    u32 commands1[26];
    u32 commands2[26];
    u32 commands3[7];
    u32 commands4[10];
} SpriteScript_020ced10;
extern SpriteScript_020ced10 gEffectE0003Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[27];
    u32 commands1[11];
} SpriteScript_020ceea0;
extern SpriteScript_020ceea0 gEffectE0004Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[18];
    u32 commands1[11];
    u32 commands2[2];
} SpriteScript_020cef50;
extern SpriteScript_020cef50 gEffectE0005Script;
extern SpriteScript_020cef50 gEffectE1105Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[13];
    u32 commands1[4];
    u32 commands2[4];
    u32 commands3[29];
} SpriteScript_020cf010;
extern SpriteScript_020cf010 gEffectE0006Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[37];
} SpriteScript_020cf0f0;
extern SpriteScript_020cf0f0 gEffectE0007Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[16];
} SpriteScript_020cf640;
extern SpriteScript_020cf640 gEffectE0008Script;
extern SpriteScript_020cf640 gEffectE0016Script;
extern SpriteScript_020cf640 gEffectE0030Script;
extern SpriteScript_020cf640 gEffectE0036Script;
extern SpriteScript_020cf640 gEffectE1117Script;
extern SpriteScript_020cf640 gEffectE1130Script;

typedef struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[25];
    u32 commands1[63];
    u32 commands2[72];
    u32 commands3[9];
    u32 commands4[8];
    u32 commands5[10];
} SpriteScript_020cf690;
extern SpriteScript_020cf690 gEffectE0009Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[36];
    u32 commands1[10];
} SpriteScript_020cf9c0;
extern SpriteScript_020cf9c0 gEffectE0010Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[15];
} SpriteScript_020cfa90;
extern SpriteScript_020cfa90 gEffectE0011Script;
extern SpriteScript_020cfa90 gEffectE1111Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[14];
} SpriteScript_020cfb90;
extern SpriteScript_020cfb90 gEffectE0012Script;
extern SpriteScript_020cfb90 gEffectE0015Script;
extern SpriteScript_020cfb90 gEffectE1108Script;

typedef struct {
    u32 begin;
    ScriptPart parts[7];
    u32 end;
    u32 commands0[8];
    u32 commands1[16];
    u32 commands2[6];
} SpriteScript_020cfd10;
extern SpriteScript_020cfd10 gEffectE0013Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[8];
    u32 commands1[21];
} SpriteScript_020d0480;
extern SpriteScript_020d0480 gEffectE0014Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[24];
} SpriteScript_020d0e80;
extern SpriteScript_020d0e80 gEffectE0017Script;
extern SpriteScript_020d0e80 gEffectE0037Script;
extern SpriteScript_020d0e80 gEffectM5451Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
} SpriteScript_020d0f60;
extern SpriteScript_020d0f60 gEffectE0019Script;
extern SpriteScript_020d0f60 gEffectM4766Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[12];
    u32 commands1[12];
    u32 commands2[52];
    u32 commands3[7];
    u32 commands4[7];
    u32 commands5[7];
    u32 commands6[7];
    u32 commands7[7];
} SpriteScript_020d0fc0;
extern SpriteScript_020d0fc0 gEffectE0022Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[11];
} SpriteScript_020d1200;
extern SpriteScript_020d1200 gEffectE0023Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[39];
    u32 commands1[8];
    u32 commands2[9];
} SpriteScript_020d12a0;
extern SpriteScript_020d12a0 gEffectE0024Script;

typedef struct {
    u32 begin;
    ScriptPart parts[16];
    u32 end;
    u32 commands0[15];
    u32 commands1[2];
    u32 commands2[9];
    u32 commands3[9];
    u32 commands4[9];
    u32 commands5[9];
    u32 commands6[9];
    u32 commands7[7];
    u32 commands8[10];
    u32 commands9[17];
    u32 commands10[13];
    u32 commands11[5];
} SpriteScript_020d13a0;
extern SpriteScript_020d13a0 gEffectE0025Script;
extern SpriteScript_020d13a0 gEffectE1125Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[5];
    u32 commands1[15];
} SpriteScript_020d1c30;
extern SpriteScript_020d1c30 gEffectE0028Script;

typedef struct {
    u32 begin;
    ScriptPart parts[22];
    u32 end;
} SpriteScript_020d1c90;
extern SpriteScript_020d1c90 gEffectE0029Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
    u32 commands4[3];
} SpriteScript_020d2120;
extern SpriteScript_020d2120 gEffectE1001Script;
extern SpriteScript_020d2120 gEffectE1005Script;
extern SpriteScript_020d2120 gEffectE1006Script;
extern SpriteScript_020d2120 gEffectE1007Script;
extern SpriteScript_020d2120 gEffectE1027Script;
extern SpriteScript_020d2120 gEffectE1028Script;
extern SpriteScript_020d2120 gEffectE1029Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_020d21d0;
extern SpriteScript_020d21d0 gEffectE1002Script;
extern SpriteScript_020d21d0 gEffectE1011Script;
extern SpriteScript_020d21d0 gEffectE1018Script;
extern SpriteScript_020d21d0 gEffectE1019Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[13];
    u32 commands2[3];
    u32 commands3[3];
    u32 commands4[4];
} SpriteScript_020d2280;
extern SpriteScript_020d2280 gEffectE1004Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[23];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_020d2550;
extern SpriteScript_020d2550 gEffectE1009Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[13];
    u32 commands2[3];
    u32 commands3[3];
} SpriteScript_020d26c0;
extern SpriteScript_020d26c0 gEffectE1013Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[32];
    u32 commands1[17];
    u32 commands2[9];
    u32 commands3[12];
    u32 commands4[2];
    u32 commands5[2];
} SpriteScript_020d2780;
extern SpriteScript_020d2780 gEffectE1014Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
} SpriteScript_020d28d0;
extern SpriteScript_020d28d0 gEffectE1015Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[32];
    u32 commands1[26];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_020d2a60;
extern SpriteScript_020d2a60 gEffectE1016Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[19];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_020d2ef0;
extern SpriteScript_020d2ef0 gEffectE1030Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[30];
    u32 commands1[10];
    u32 commands2[7];
} SpriteScript_020d2fa0;
extern SpriteScript_020d2fa0 gEffectE1100Script;

typedef struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[15];
    u32 commands1[46];
    u32 commands2[7];
    u32 commands3[10];
} SpriteScript_020d30a0;
extern SpriteScript_020d30a0 gEffectE1101Script;

typedef struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[7];
    u32 commands1[4];
    u32 commands2[3];
    u32 commands3[7];
    u32 commands4[4];
    u32 commands5[34];
    u32 commands6[6];
    u32 commands7[9];
    u32 commands8[7];
    u32 commands9[10];
    u32 commands10[7];
    u32 commands11[10];
    u32 commands12[8];
    u32 commands13[5];
} SpriteScript_020d3200;
extern SpriteScript_020d3200 gEffectE1102Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[46];
    u32 commands1[7];
    u32 commands2[11];
} SpriteScript_020d36c0;
extern SpriteScript_020d36c0 gEffectE1103Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[31];
    u32 commands1[11];
} SpriteScript_020d37e0;
extern SpriteScript_020d37e0 gEffectE1104Script;

typedef struct {
    u32 begin;
    ScriptPart parts[8];
    u32 end;
    u32 commands0[13];
    u32 commands1[6];
    u32 commands2[27];
    u32 commands3[22];
    u32 commands4[37];
    u32 commands5[39];
    u32 commands6[41];
    u32 commands7[49];
    u32 commands8[57];
    u32 commands9[65];
    u32 commands10[38];
} SpriteScript_020d39c0;
extern SpriteScript_020d39c0 gEffectE1109Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[35];
    u32 commands1[11];
} SpriteScript_020d4420;
extern SpriteScript_020d4420 gEffectE1110Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[14];
} SpriteScript_020d45f0;
extern SpriteScript_020d45f0 gEffectE1112Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[51];
    u32 commands1[8];
    u32 commands2[9];
} SpriteScript_020d4750;
extern SpriteScript_020d4750 gEffectE1124Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[11];
    u32 commands1[14];
} SpriteScript_020d5270;
extern SpriteScript_020d5270 gEffectE1138Script;

typedef struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[49];
    u32 commands1[48];
    u32 commands2[5];
    u32 commands3[3];
    u32 commands4[7];
    u32 commands5[10];
} SpriteScript_020d5cf0;
extern SpriteScript_020d5cf0 gEffectE1117_2Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[26];
} SpriteScript_020d5f00;
extern SpriteScript_020d5f00 gEffectM4998Script;
extern SpriteScript_020d5f00 gEffectM4999Script;
extern SpriteScript_020d5f00 gEffectM5000Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[26];
    u32 commands1[23];
} SpriteScript_020d6330;
extern SpriteScript_020d6330 gEffectM4999SingleScript;
extern SpriteScript_020d6330 gEffectM5000SingleScript;
extern SpriteScript_020d6330 gEffectM4998SingleScript;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[23];
    u32 commands1[22];
    u32 commands2[14];
    u32 commands3[8];
    u32 commands4[8];
    u32 commands5[8];
    u32 commands6[8];
    u32 commands7[7];
    u32 commands8[11];
    u32 commands9[8];
    u32 commands10[8];
    u32 commands11[7];
    u32 commands12[4];
    u32 commands13[16];
    u32 commands14[8];
    u32 commands15[8];
    u32 commands16[8];
    u32 commands17[8];
    u32 commands18[7];
    u32 commands19[13];
    u32 commands20[8];
    u32 commands21[8];
    u32 commands22[7];
} SpriteScript_020e0980;
extern SpriteScript_020e0980 gEffectMesh3Paths67And68Script;

typedef struct {
    u32 begin;
    ScriptPart parts[7];
    u32 end;
    u32 commands0[3];
    u32 commands1[7];
    u32 commands2[7];
    u32 commands3[7];
    u32 commands4[7];
    u32 commands5[7];
    u32 commands6[32];
    u32 commands7[28];
} SpriteScript_020d6690;
extern SpriteScript_020d6690 gEffectE0001CardScript;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[52];
    u32 commands1[7];
    u32 commands2[9];
} SpriteScript_020e0d40;
extern SpriteScript_020e0d40 gEffectE0001CardMesh12And13Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[18];
    u32 commands1[4];
    u32 commands2[4];
    u32 commands3[4];
    u32 commands4[4];
    u32 commands5[4];
    u32 commands6[12];
    u32 commands7[6];
    u32 commands8[12];
    u32 commands9[8];
} SpriteScript_020d6880;
extern SpriteScript_020d6880 gEffectDuelResultScript;

#endif
