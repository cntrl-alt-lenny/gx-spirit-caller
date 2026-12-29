#ifndef GAME_SPRITE_SCRIPTS_H_
#define GAME_SPRITE_SCRIPTS_H_

#include "../game/script_player.h"

/* Each list begins with the marker read by Script_Open. Commands follow it or occupy separate arrays. */

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[25];
} SpriteScript_E0000;
extern SpriteScript_E0000 gEffectE0000Script;

typedef struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[15];
    u32 commands1[45];
    u32 commands2[7];
    u32 commands3[11];
} SpriteScript_E0001;
extern SpriteScript_E0001 gEffectE0001Script;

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
} SpriteScript_E0002;
extern SpriteScript_E0002 gEffectE0002Script;

typedef struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[19];
    u32 commands1[26];
    u32 commands2[26];
    u32 commands3[7];
    u32 commands4[10];
} SpriteScript_E0003;
extern SpriteScript_E0003 gEffectE0003Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[27];
    u32 commands1[11];
} SpriteScript_E0004;
extern SpriteScript_E0004 gEffectE0004Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[18];
    u32 commands1[11];
    u32 commands2[2];
} SpriteScript_E0005;
extern SpriteScript_E0005 gEffectE0005Script;
extern SpriteScript_E0005 gEffectE1105Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[13];
    u32 commands1[4];
    u32 commands2[4];
    u32 commands3[29];
} SpriteScript_E0006;
extern SpriteScript_E0006 gEffectE0006Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[37];
} SpriteScript_E0007;
extern SpriteScript_E0007 gEffectE0007Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[16];
} SpriteScript_E0008;
extern SpriteScript_E0008 gEffectE0008Script;
extern SpriteScript_E0008 gEffectE0016Script;
extern SpriteScript_E0008 gEffectE0030Script;
extern SpriteScript_E0008 gEffectE0036Script;
extern SpriteScript_E0008 gEffectE1117Script;
extern SpriteScript_E0008 gEffectE1130Script;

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
} SpriteScript_E0009;
extern SpriteScript_E0009 gEffectE0009Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[36];
    u32 commands1[10];
} SpriteScript_E0010;
extern SpriteScript_E0010 gEffectE0010Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[15];
} SpriteScript_E0011;
extern SpriteScript_E0011 gEffectE0011Script;
extern SpriteScript_E0011 gEffectE1111Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[14];
} SpriteScript_E0012;
extern SpriteScript_E0012 gEffectE0012Script;
extern SpriteScript_E0012 gEffectE0015Script;
extern SpriteScript_E0012 gEffectE1108Script;

typedef struct {
    u32 begin;
    ScriptPart parts[7];
    u32 end;
    u32 commands0[8];
    u32 commands1[16];
    u32 commands2[6];
} SpriteScript_E0013;
extern SpriteScript_E0013 gEffectE0013Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[8];
    u32 commands1[21];
} SpriteScript_E0014;
extern SpriteScript_E0014 gEffectE0014Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[24];
} SpriteScript_E0017;
extern SpriteScript_E0017 gEffectE0017Script;
extern SpriteScript_E0017 gEffectE0037Script;
extern SpriteScript_E0017 gEffectM5451Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
} SpriteScript_E0019;
extern SpriteScript_E0019 gEffectE0019Script;
extern SpriteScript_E0019 gEffectM4766Script;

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
} SpriteScript_E0022;
extern SpriteScript_E0022 gEffectE0022Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[11];
} SpriteScript_E0023;
extern SpriteScript_E0023 gEffectE0023Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[39];
    u32 commands1[8];
    u32 commands2[9];
} SpriteScript_E0024;
extern SpriteScript_E0024 gEffectE0024Script;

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
} SpriteScript_E0025;
extern SpriteScript_E0025 gEffectE0025Script;
extern SpriteScript_E0025 gEffectE1125Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[5];
    u32 commands1[15];
} SpriteScript_E0028;
extern SpriteScript_E0028 gEffectE0028Script;

typedef struct {
    u32 begin;
    ScriptPart parts[22];
    u32 end;
} SpriteScript_E0029;
extern SpriteScript_E0029 gEffectE0029Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
    u32 commands4[3];
} SpriteScript_E1001;
extern SpriteScript_E1001 gEffectE1001Script;
extern SpriteScript_E1001 gEffectE1005Script;
extern SpriteScript_E1001 gEffectE1006Script;
extern SpriteScript_E1001 gEffectE1007Script;
extern SpriteScript_E1001 gEffectE1027Script;
extern SpriteScript_E1001 gEffectE1028Script;
extern SpriteScript_E1001 gEffectE1029Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_E1002;
extern SpriteScript_E1002 gEffectE1002Script;
extern SpriteScript_E1002 gEffectE1011Script;
extern SpriteScript_E1002 gEffectE1018Script;
extern SpriteScript_E1002 gEffectE1019Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[13];
    u32 commands2[3];
    u32 commands3[3];
    u32 commands4[4];
} SpriteScript_E1004;
extern SpriteScript_E1004 gEffectE1004Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[23];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_E1009;
extern SpriteScript_E1009 gEffectE1009Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[13];
    u32 commands2[3];
    u32 commands3[3];
} SpriteScript_E1013;
extern SpriteScript_E1013 gEffectE1013Script;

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
} SpriteScript_E1014;
extern SpriteScript_E1014 gEffectE1014Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
} SpriteScript_E1015;
extern SpriteScript_E1015 gEffectE1015Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[32];
    u32 commands1[26];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_E1016;
extern SpriteScript_E1016 gEffectE1016Script;

typedef struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[19];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} SpriteScript_E1030;
extern SpriteScript_E1030 gEffectE1030Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[30];
    u32 commands1[10];
    u32 commands2[7];
} SpriteScript_E1100;
extern SpriteScript_E1100 gEffectE1100Script;

typedef struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[15];
    u32 commands1[46];
    u32 commands2[7];
    u32 commands3[10];
} SpriteScript_E1101;
extern SpriteScript_E1101 gEffectE1101Script;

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
} SpriteScript_E1102;
extern SpriteScript_E1102 gEffectE1102Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[46];
    u32 commands1[7];
    u32 commands2[11];
} SpriteScript_E1103;
extern SpriteScript_E1103 gEffectE1103Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[31];
    u32 commands1[11];
} SpriteScript_E1104;
extern SpriteScript_E1104 gEffectE1104Script;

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
} SpriteScript_E1109;
extern SpriteScript_E1109 gEffectE1109Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[35];
    u32 commands1[11];
} SpriteScript_E1110;
extern SpriteScript_E1110 gEffectE1110Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[14];
} SpriteScript_E1112;
extern SpriteScript_E1112 gEffectE1112Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[51];
    u32 commands1[8];
    u32 commands2[9];
} SpriteScript_E1124;
extern SpriteScript_E1124 gEffectE1124Script;

typedef struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[11];
    u32 commands1[14];
} SpriteScript_E1138;
extern SpriteScript_E1138 gEffectE1138Script;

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
} SpriteScript_E1117_2;
extern SpriteScript_E1117_2 gEffectE1117_2Script;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[26];
} SpriteScript_M4998;
extern SpriteScript_M4998 gEffectM4998Script;
extern SpriteScript_M4998 gEffectM4999Script;
extern SpriteScript_M4998 gEffectM5000Script;

typedef struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[26];
    u32 commands1[23];
} SpriteScript_M4999Single;
extern SpriteScript_M4999Single gEffectM4999SingleScript;
extern SpriteScript_M4999Single gEffectM5000SingleScript;
extern SpriteScript_M4999Single gEffectM4998SingleScript;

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
} SpriteScript_Mesh3Paths67And68;
extern SpriteScript_Mesh3Paths67And68 gEffectMesh3Paths67And68Script;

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
} SpriteScript_E0001Card;
extern SpriteScript_E0001Card gEffectE0001CardScript;

typedef struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[52];
    u32 commands1[7];
    u32 commands2[9];
} SpriteScript_E0001CardMesh12And13;
extern SpriteScript_E0001CardMesh12And13 gEffectE0001CardMesh12And13Script;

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
} SpriteScript_DuelResult;
extern SpriteScript_DuelResult gEffectDuelResultScript;

#endif
