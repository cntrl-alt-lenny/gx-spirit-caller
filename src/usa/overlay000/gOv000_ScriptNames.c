/* The 15 duelist suffixes and all the BSC script names share this string pool.
 * Each name starts on a word boundary.
 * The separate pointer table gOv000_ScriptNames starts at 0x021be5fc after this pool.
 * Declaration order accounts for the compiler reordering strings of equal size. */
#include "../game/ov000_story.h"

#pragma explicit_zero_data on
char gOv000_ScriptName_Empty[4] = "";
char gOv000_ScriptName_WIN[4] = "WIN";
#pragma explicit_zero_data off
char gOv000_ScriptName_FASTINP[8] = "FASTINP";
char gOv000_ScriptName_BEBTL[8] = "BEBTL";
char gOv000_ScriptName_LOSE[8] = "LOSE";
char gOv000_ScriptName_REGIST[8] = "REGIST";
char gOv000_ScriptName_TOROKU[8] = "TOROKU";
char gOv000_ScriptName_NOBTL[8] = "NOBTL";
char gOv000_ScriptName_PLZCARD[8] = "PLZCARD";
char gOv000_ScriptName_DRAW[8] = "DRAW";
char gOv000_ScriptName_CH10_6_3[12] = "CH10_6_3";
char gOv000_ScriptName_CH17_4_0[12] = "CH17_4_0";
char gOv000_ScriptName_CH19_3_3[12] = "CH19_3_3";
char gOv000_ScriptName_CH26_4_3[12] = "CH26_4_3";
char gOv000_ScriptName_CH20_1_3[12] = "CH20_1_3";
char gOv000_ScriptName_CH31_6_2[12] = "CH31_6_2";
char gOv000_ScriptName_CH28_6_0[12] = "CH28_6_0";
char gOv000_ScriptName_CH18_1_2[12] = "CH18_1_2";
char gOv000_ScriptName_CH04_7_1[12] = "CH04_7_1";
char gOv000_ScriptName_CH34_3_2[12] = "CH34_3_2";
char gOv000_ScriptName_CH18_1_1[12] = "CH18_1_1";
char gOv000_ScriptName_CH28_1_0[12] = "CH28_1_0";
char gOv000_ScriptName_CH17_3_2[12] = "CH17_3_2";
char gOv000_ScriptName_CH44_3_3[12] = "CH44_3_3";
char gOv000_ScriptName_CH21_3_4[12] = "CH21_3_4";
char gOv000_ScriptName_CH06_2_0[12] = "CH06_2_0";
char gOv000_ScriptName_CH04_8_0[12] = "CH04_8_0";
char gOv000_ScriptName_CH27_4_2[12] = "CH27_4_2";
char gOv000_ScriptName_CH04_7_2[12] = "CH04_7_2";
char gOv000_ScriptName_CH19_2_0[12] = "CH19_2_0";
char gOv000_ScriptName_CH28_8_0[12] = "CH28_8_0";
char gOv000_ScriptName_CH31_5_0[12] = "CH31_5_0";
char gOv000_ScriptName_CH35_2_0[12] = "CH35_2_0";
char gOv000_ScriptName_CH44_1_2[12] = "CH44_1_2";
char gOv000_ScriptName_CH24_3_0[12] = "CH24_3_0";
char gOv000_ScriptName_CH14_6_2[12] = "CH14_6_2";
char gOv000_ScriptName_CH04_9_0[12] = "CH04_9_0";
char gOv000_ScriptName_CH29_5_0[12] = "CH29_5_0";
char gOv000_ScriptName_CH10_6_2[12] = "CH10_6_2";
char gOv000_ScriptName_CH23_3_0[12] = "CH23_3_0";
char gOv000_ScriptName_CH34_1_1[12] = "CH34_1_1";
char gOv000_ScriptName_CH43_2_0[12] = "CH43_2_0";
char gOv000_ScriptName_CH05_2_3[12] = "CH05_2_3";
char gOv000_ScriptName_CH05_4_0[12] = "CH05_4_0";
char gOv000_ScriptName_CH32_2_0[12] = "CH32_2_0";
char gOv000_ScriptName_CH20_1_1[12] = "CH20_1_1";
char gOv000_ScriptName_CH13_3_0[12] = "CH13_3_0";
char gOv000_ScriptName_CH08_3_1[12] = "CH08_3_1";
char gOv000_ScriptName_CH23_5_3[12] = "CH23_5_3";
char gOv000_ScriptName_CH03_3_2[12] = "CH03_3_2";
char gOv000_ScriptName_CH14_3_1[12] = "CH14_3_1";
char gOv000_ScriptName_CH19_3_1[12] = "CH19_3_1";
char gOv000_ScriptName_CH03_1_1[12] = "CH03_1_1";
char gOv000_ScriptName_CH04_4_0[12] = "CH04_4_0";
char gOv000_ScriptName_CH44_3_4[12] = "CH44_3_4";
char gOv000_ScriptName_CH03_2_0[12] = "CH03_2_0";
char gOv000_ScriptName_CH09_1_3[12] = "CH09_1_3";
char gOv000_ScriptName_CH43_3_1[12] = "CH43_3_1";
char gOv000_ScriptName_CH32_3_3[12] = "CH32_3_3";
char gOv000_ScriptName_CH28_3_0[12] = "CH28_3_0";
char gOv000_ScriptName_CH02_8_0[12] = "CH02_8_0";
char gOv000_ScriptName_CH19_3_2[12] = "CH19_3_2";
char gOv000_ScriptName_CH23_5_4[12] = "CH23_5_4";
char gOv000_ScriptName_CH31_6_6[12] = "CH31_6_6";
char gOv000_ScriptName_CH41_7_1[12] = "CH41_7_1";
char gOv000_ScriptName_CH02_5_0[12] = "CH02_5_0";
char gOv000_ScriptName_CH02_7_0[12] = "CH02_7_0";
char gOv000_ScriptName_CH25_1_2[12] = "CH25_1_2";
char gOv000_ScriptName_CH31_2_0[12] = "CH31_2_0";
char gOv000_ScriptName_CH41_7_2[12] = "CH41_7_2";
char gOv000_ScriptName_CH34_2_0[12] = "CH34_2_0";
char gOv000_ScriptName_CH14_1_0[12] = "CH14_1_0";
char gOv000_ScriptName_CH32_2_1[12] = "CH32_2_1";
char gOv000_ScriptName_GETBCLOTH[12] = "GETBCLOTH";
char gOv000_ScriptName_CH01_2_0[12] = "CH01_2_0";
char gOv000_ScriptName_CH14_5_1[12] = "CH14_5_1";
char gOv000_ScriptName_CH41_7_3[12] = "CH41_7_3";
char gOv000_ScriptName_CH41_6_0[12] = "CH41_6_0";
char gOv000_ScriptName_CH25_1_1[12] = "CH25_1_1";
char gOv000_ScriptName_CH26_3_0[12] = "CH26_3_0";
char gOv000_ScriptName_CH44_4_0[12] = "CH44_4_0";
char gOv000_ScriptName_CH35_3_0[12] = "CH35_3_0";
char gOv000_ScriptName_CH38_1_3[12] = "CH38_1_3";
char gOv000_ScriptName_CH42_1_0[12] = "CH42_1_0";
char gOv000_ScriptName_CH33_4_3[12] = "CH33_4_3";
char gOv000_ScriptName_CH25_2_0[12] = "CH25_2_0";
char gOv000_ScriptName_CH39_3_0[12] = "CH39_3_0";
char gOv000_ScriptName_CH33_4_4[12] = "CH33_4_4";
char gOv000_ScriptName_CH34_1_0[12] = "CH34_1_0";
char gOv000_ScriptName_SYSMSG_SAVE[12] = "SYSMSG_SAVE";
char gOv000_ScriptName_CH40_2_0[12] = "CH40_2_0";
char gOv000_ScriptName_CH25_1_3[12] = "CH25_1_3";
char gOv000_ScriptName_CH10_2_0[12] = "CH10_2_0";
char gOv000_ScriptName_CH35_3_3[12] = "CH35_3_3";
char gOv000_ScriptName_CH14_5_0[12] = "CH14_5_0";
char gOv000_ScriptName_CH23_5_0[12] = "CH23_5_0";
char gOv000_ScriptName_CH26_4_0[12] = "CH26_4_0";
char gOv000_ScriptName_CH02_2_0[12] = "CH02_2_0";
char gOv000_ScriptName_CH02_9_0[12] = "CH02_9_0";
char gOv000_ScriptName_CH41_5_0[12] = "CH41_5_0";
char gOv000_ScriptName_CH28_4_0[12] = "CH28_4_0";
char gOv000_ScriptName_CH02_1_0[12] = "CH02_1_0";
char gOv000_ScriptName_GETSPDUEL[12] = "GETSPDUEL";
char gOv000_ScriptName_GETNCLOTH[12] = "GETNCLOTH";
char gOv000_ScriptName_SCR_TEST_0[12] = "SCR_TEST_0";
char gOv000_ScriptName_CH13_5_3[12] = "CH13_5_3";
char gOv000_ScriptName_CH02_3_0[12] = "CH02_3_0";
char gOv000_ScriptName_CH26_4_2[12] = "CH26_4_2";
char gOv000_ScriptName_CH26_2_0[12] = "CH26_2_0";
char gOv000_ScriptName_CH05_2_4[12] = "CH05_2_4";
char gOv000_ScriptName_CH24_1_0[12] = "CH24_1_0";
char gOv000_ScriptName_CH14_3_0[12] = "CH14_3_0";
char gOv000_ScriptName_CH08_3_3[12] = "CH08_3_3";
char gOv000_ScriptName_CH04_7_0[12] = "CH04_7_0";
char gOv000_ScriptName_CH31_6_1[12] = "CH31_6_1";
char gOv000_ScriptName_CH16_1_3[12] = "CH16_1_3";
char gOv000_ScriptName_GETCLOTH[12] = "GETCLOTH";
char gOv000_ScriptName_CH33_4_2[12] = "CH33_4_2";
char gOv000_ScriptName_CH33_4_0[12] = "CH33_4_0";
char gOv000_ScriptName_CH44_3_0[12] = "CH44_3_0";
char gOv000_ScriptName_CH20_1_0[12] = "CH20_1_0";
char gOv000_ScriptName_CH10_3_0[12] = "CH10_3_0";
char gOv000_ScriptName_CH38_1_0[12] = "CH38_1_0";
char gOv000_ScriptName_CH23_6_0[12] = "CH23_6_0";
char gOv000_ScriptName_CH32_3_0[12] = "CH32_3_0";
char gOv000_ScriptName_CH17_3_3[12] = "CH17_3_3";
char gOv000_ScriptName_CH17_2_0[12] = "CH17_2_0";
char gOv000_ScriptName_CH24_2_0[12] = "CH24_2_0";
char gOv000_ScriptName_CH27_4_0[12] = "CH27_4_0";
char gOv000_ScriptName_CH11_1_2[12] = "CH11_1_2";
char gOv000_ScriptName_CH03_4_0[12] = "CH03_4_0";
char gOv000_ScriptName_CH17_3_1[12] = "CH17_3_1";
char gOv000_ScriptName_CH10_6_0[12] = "CH10_6_0";
char gOv000_ScriptName_CH29_2_0[12] = "CH29_2_0";
char gOv000_ScriptName_CH30_4_0[12] = "CH30_4_0";
char gOv000_ScriptName_CH16_1_4[12] = "CH16_1_4";
char gOv000_ScriptName_CH17_1_0[12] = "CH17_1_0";
char gOv000_ScriptName_CH05_2_1[12] = "CH05_2_1";
char gOv000_ScriptName_CH03_5_0[12] = "CH03_5_0";
char gOv000_ScriptName_CH29_3_0[12] = "CH29_3_0";
char gOv000_ScriptName_CH32_3_4[12] = "CH32_3_4";
char gOv000_ScriptName_CH43_1_0[12] = "CH43_1_0";
char gOv000_ScriptName_CH34_3_1[12] = "CH34_3_1";
char gOv000_ScriptName_CH10_5_0[12] = "CH10_5_0";
char gOv000_ScriptName_CH02_4_0[12] = "CH02_4_0";
char gOv000_ScriptName_PLZRECIP[12] = "PLZRECIP";
char gOv000_ScriptName_CH06_2_5[12] = "CH06_2_5";
char gOv000_ScriptName_CH29_5_1[12] = "CH29_5_1";
char gOv000_ScriptName_CH19_3_5[12] = "CH19_3_5";
char gOv000_ScriptName_CH13_4_0[12] = "CH13_4_0";
char gOv000_ScriptName_PLZCARD2[12] = "PLZCARD2";
char gOv000_ScriptName_CH30_1_0[12] = "CH30_1_0";
char gOv000_ScriptName_CH26_4_1[12] = "CH26_4_1";
char gOv000_ScriptName_CH33_3_4[12] = "CH33_3_4";
char gOv000_ScriptName_CH19_1_0[12] = "CH19_1_0";
char gOv000_ScriptName_CH21_3_0[12] = "CH21_3_0";
char gOv000_ScriptName_CH31_3_0[12] = "CH31_3_0";
char gOv000_ScriptName_CH03_3_0[12] = "CH03_3_0";
char gOv000_ScriptName_CH32_3_1[12] = "CH32_3_1";
char gOv000_ScriptName_CH04_3_0[12] = "CH04_3_0";
char gOv000_ScriptName_CH44_1_0[12] = "CH44_1_0";
char gOv000_ScriptName_CH33_3_1[12] = "CH33_3_1";
char gOv000_ScriptName_CH19_3_0[12] = "CH19_3_0";
char gOv000_ScriptName_CH29_5_3[12] = "CH29_5_3";
char gOv000_ScriptName_CH03_6_0[12] = "CH03_6_0";
char gOv000_ScriptName_CH06_2_2[12] = "CH06_2_2";
char gOv000_ScriptName_CH34_3_0[12] = "CH34_3_0";
char gOv000_ScriptName_CH27_1_0[12] = "CH27_1_0";
char gOv000_ScriptName_CH37_1_3[12] = "CH37_1_3";
char gOv000_ScriptName_CH32_2_4[12] = "CH32_2_4";
char gOv000_ScriptName_CH31_7_1[12] = "CH31_7_1";
char gOv000_ScriptName_CH30_2_0[12] = "CH30_2_0";
char gOv000_ScriptName_CH31_6_3[12] = "CH31_6_3";
char gOv000_ScriptName_CH04_1_0[12] = "CH04_1_0";
char gOv000_ScriptName_CH09_1_2[12] = "CH09_1_2";
char gOv000_ScriptName_CH09_1_1[12] = "CH09_1_1";
char gOv000_ScriptName_CH26_1_0[12] = "CH26_1_0";
char gOv000_ScriptName_CH16_1_2[12] = "CH16_1_2";
char gOv000_ScriptName_CH12_1_0[12] = "CH12_1_0";
char gOv000_ScriptName_CH22_1_4[12] = "CH22_1_4";
char gOv000_ScriptName_CH17_3_0[12] = "CH17_3_0";
char gOv000_ScriptName_CH33_3_2[12] = "CH33_3_2";
char gOv000_ScriptName_CH21_3_2[12] = "CH21_3_2";
char gOv000_ScriptName_CH21_2_0[12] = "CH21_2_0";
char gOv000_ScriptName_CH09_1_0[12] = "CH09_1_0";
char gOv000_ScriptName_CH31_6_0[12] = "CH31_6_0";
char gOv000_ScriptName_CH33_2_2[12] = "CH33_2_2";
char gOv000_ScriptName_CH04_2_0[12] = "CH04_2_0";
char gOv000_ScriptName_CH33_2_1[12] = "CH33_2_1";
char gOv000_ScriptName_CH28_5_0[12] = "CH28_5_0";
char gOv000_ScriptName_CH22_1_2[12] = "CH22_1_2";
char gOv000_ScriptName_CH33_3_0[12] = "CH33_3_0";
char gOv000_ScriptName_CH35_3_1[12] = "CH35_3_1";
char gOv000_ScriptName_CH08_3_0[12] = "CH08_3_0";
char gOv000_ScriptName_CH14_5_2[12] = "CH14_5_2";
char gOv000_ScriptName_CH15_1_3[12] = "CH15_1_3";
char gOv000_ScriptName_CH21_2_4[12] = "CH21_2_4";
char gOv000_ScriptName_CH22_1_3[12] = "CH22_1_3";
char gOv000_ScriptName_CH29_4_0[12] = "CH29_4_0";
char gOv000_ScriptName_CH05_3_0[12] = "CH05_3_0";
char gOv000_ScriptName_CH41_3_0[12] = "CH41_3_0";
char gOv000_ScriptName_CH37_1_2[12] = "CH37_1_2";
char gOv000_ScriptName_CH40_1_0[12] = "CH40_1_0";
char gOv000_ScriptName_CH10_1_0[12] = "CH10_1_0";
char gOv000_ScriptName_CH19_3_4[12] = "CH19_3_4";
char gOv000_ScriptName_CH27_4_1[12] = "CH27_4_1";
char gOv000_ScriptName_CH28_2_0[12] = "CH28_2_0";
char gOv000_ScriptName_CH20_1_2[12] = "CH20_1_2";
char gOv000_ScriptName_CH11_1_0[12] = "CH11_1_0";
char gOv000_ScriptName_CH13_5_2[12] = "CH13_5_2";
char gOv000_ScriptName_CH33_2_0[12] = "CH33_2_0";
char gOv000_ScriptName_CH06_2_4[12] = "CH06_2_4";
char gOv000_ScriptName_CH34_3_3[12] = "CH34_3_3";
char gOv000_ScriptName_CH30_4_2[12] = "CH30_4_2";
char gOv000_ScriptName_CH15_1_1[12] = "CH15_1_1";
char gOv000_ScriptName_CH27_4_3[12] = "CH27_4_3";
char gOv000_ScriptName_CH06_2_1[12] = "CH06_2_1";
char gOv000_ScriptName_CH44_1_1[12] = "CH44_1_1";
char gOv000_ScriptName_CH38_1_2[12] = "CH38_1_2";
char gOv000_ScriptName_CH37_1_1[12] = "CH37_1_1";
char gOv000_ScriptName_CH44_1_4[12] = "CH44_1_4";
char gOv000_ScriptName_CH38_1_1[12] = "CH38_1_1";
char gOv000_ScriptName_CH37_1_0[12] = "CH37_1_0";
char gOv000_ScriptName_CH01_1_0[12] = "CH01_1_0";
char gOv000_ScriptName_CH35_1_0[12] = "CH35_1_0";
char gOv000_ScriptName_CH10_6_1[12] = "CH10_6_1";
char gOv000_ScriptName_CH22_1_0[12] = "CH22_1_0";
char gOv000_ScriptName_CH15_1_0[12] = "CH15_1_0";
char gOv000_ScriptName_CH07_2_0[12] = "CH07_2_0";
char gOv000_ScriptName_CH39_1_0[12] = "CH39_1_0";
char gOv000_ScriptName_CH23_1_0[12] = "CH23_1_0";
char gOv000_ScriptName_CH28_8_3[12] = "CH28_8_3";
char gOv000_ScriptName_CH33_1_0[12] = "CH33_1_0";
char gOv000_ScriptName_CH33_2_4[12] = "CH33_2_4";
char gOv000_ScriptName_CH28_8_2[12] = "CH28_8_2";
char gOv000_ScriptName_CH23_4_0[12] = "CH23_4_0";
char gOv000_ScriptName_CH41_4_0[12] = "CH41_4_0";
char gOv000_ScriptName_ACDM_TOME_U[12] = "ACDM_TOME_U";
char gOv000_ScriptName_CH10_6_4[12] = "CH10_6_4";
char gOv000_ScriptName_CH29_1_0[12] = "CH29_1_0";
char gOv000_ScriptName_CH28_7_0[12] = "CH28_7_0";
char gOv000_ScriptName_CH28_8_1[12] = "CH28_8_1";
char gOv000_ScriptName_CH14_2_0[12] = "CH14_2_0";
char gOv000_ScriptName_CH04_7_3[12] = "CH04_7_3";
char gOv000_ScriptName_CH33_2_5[12] = "CH33_2_5";
char gOv000_ScriptName_CH44_1_3[12] = "CH44_1_3";
char gOv000_ScriptName_CH13_1_0[12] = "CH13_1_0";
char gOv000_ScriptName_CH21_2_2[12] = "CH21_2_2";
char gOv000_ScriptName_CH01_1_1[12] = "CH01_1_1";
char gOv000_ScriptName_CH14_6_3[12] = "CH14_6_3";
char gOv000_ScriptName_CH07_1_0[12] = "CH07_1_0";
char gOv000_ScriptName_CH08_3_4[12] = "CH08_3_4";
char gOv000_ScriptName_CH43_3_3[12] = "CH43_3_3";
char gOv000_ScriptName_CH14_6_0[12] = "CH14_6_0";
char gOv000_ScriptName_CH21_3_3[12] = "CH21_3_3";
char gOv000_ScriptName_CH18_1_3[12] = "CH18_1_3";
char gOv000_ScriptName_CH22_2_0[12] = "CH22_2_0";
char gOv000_ScriptName_CH14_4_0[12] = "CH14_4_0";
char gOv000_ScriptName_CH20_1_4[12] = "CH20_1_4";
char gOv000_ScriptName_CH14_5_3[12] = "CH14_5_3";
char gOv000_ScriptName_CH35_3_2[12] = "CH35_3_2";
char gOv000_ScriptName_CH05_2_0[12] = "CH05_2_0";
char gOv000_ScriptName_CH16_1_1[12] = "CH16_1_1";
char gOv000_ScriptName_CH22_1_1[12] = "CH22_1_1";
char gOv000_ScriptName_CH21_3_1[12] = "CH21_3_1";
char gOv000_ScriptName_CH18_1_0[12] = "CH18_1_0";
char gOv000_ScriptName_CH29_6_0[12] = "CH29_6_0";
char gOv000_ScriptName_CH18_1_4[12] = "CH18_1_4";
char gOv000_ScriptName_CH13_2_0[12] = "CH13_2_0";
char gOv000_ScriptName_CH21_1_0[12] = "CH21_1_0";
char gOv000_ScriptName_CH31_4_0[12] = "CH31_4_0";
char gOv000_ScriptName_CH08_2_0[12] = "CH08_2_0";
char gOv000_ScriptName_CH08_1_0[12] = "CH08_1_0";
char gOv000_ScriptName_CH13_5_0[12] = "CH13_5_0";
char gOv000_ScriptName_CH15_1_2[12] = "CH15_1_2";
char gOv000_ScriptName_CH33_3_3[12] = "CH33_3_3";
char gOv000_ScriptName_CH44_3_2[12] = "CH44_3_2";
char gOv000_ScriptName_CH39_2_0[12] = "CH39_2_0";
char gOv000_ScriptName_CH05_2_2[12] = "CH05_2_2";
char gOv000_ScriptName_CH02_6_0[12] = "CH02_6_0";
char gOv000_ScriptName_CH33_2_3[12] = "CH33_2_3";
char gOv000_ScriptName_CH33_4_1[12] = "CH33_4_1";
char gOv000_ScriptName_CH36_1_0[12] = "CH36_1_0";
char gOv000_ScriptName_CH38_1_4[12] = "CH38_1_4";
char gOv000_ScriptName_CH01_3_0[12] = "CH01_3_0";
char gOv000_ScriptName_CH27_3_0[12] = "CH27_3_0";
char gOv000_ScriptName_CH07_3_0[12] = "CH07_3_0";
char gOv000_ScriptName_CH41_7_0[12] = "CH41_7_0";
char gOv000_ScriptName_CH04_5_0[12] = "CH04_5_0";
char gOv000_ScriptName_CH06_2_3[12] = "CH06_2_3";
char gOv000_ScriptName_CH31_1_0[12] = "CH31_1_0";
char gOv000_ScriptName_CH23_2_0[12] = "CH23_2_0";
char gOv000_ScriptName_CH44_2_0[12] = "CH44_2_0";
char gOv000_ScriptName_CH41_2_0[12] = "CH41_2_0";
char gOv000_ScriptName_CH20_1_5[12] = "CH20_1_5";
char gOv000_ScriptName_CH41_1_0[12] = "CH41_1_0";
char gOv000_ScriptName_CH44_3_1[12] = "CH44_3_1";
char gOv000_ScriptName_CH02_10_0[12] = "CH02_10_0";
char gOv000_ScriptName_CH31_6_5[12] = "CH31_6_5";
char gOv000_ScriptName_CH30_4_1[12] = "CH30_4_1";
char gOv000_ScriptName_CH27_2_0[12] = "CH27_2_0";
char gOv000_ScriptName_CH23_5_1[12] = "CH23_5_1";
char gOv000_ScriptName_CH32_2_3[12] = "CH32_2_3";
char gOv000_ScriptName_CH21_2_1[12] = "CH21_2_1";
char gOv000_ScriptName_CH30_3_0[12] = "CH30_3_0";
char gOv000_ScriptName_CH34_3_4[12] = "CH34_3_4";
char gOv000_ScriptName_CH15_2_0[12] = "CH15_2_0";
char gOv000_ScriptName_CH32_1_0[12] = "CH32_1_0";
char gOv000_ScriptName_CH05_1_0[12] = "CH05_1_0";
char gOv000_ScriptName_CH34_4_0[12] = "CH34_4_0";
char gOv000_ScriptName_CH43_3_0[12] = "CH43_3_0";
char gOv000_ScriptName_CH30_4_3[12] = "CH30_4_3";
char gOv000_ScriptName_CH21_2_3[12] = "CH21_2_3";
char gOv000_ScriptName_CH31_6_4[12] = "CH31_6_4";
char gOv000_ScriptName_CH13_5_1[12] = "CH13_5_1";
char gOv000_ScriptName_CH06_1_0[12] = "CH06_1_0";
char gOv000_ScriptName_CH10_4_0[12] = "CH10_4_0";
char gOv000_ScriptName_CH32_3_2[12] = "CH32_3_2";
char gOv000_ScriptName_CH43_3_2[12] = "CH43_3_2";
char gOv000_ScriptName_CH25_1_0[12] = "CH25_1_0";
char gOv000_ScriptName_CH16_2_0[12] = "CH16_2_0";
char gOv000_ScriptName_CH03_3_1[12] = "CH03_3_1";
char gOv000_ScriptName_CH35_3_4[12] = "CH35_3_4";
char gOv000_ScriptName_CH14_6_1[12] = "CH14_6_1";
char gOv000_ScriptName_CH03_1_0[12] = "CH03_1_0";
char gOv000_ScriptName_CH16_1_0[12] = "CH16_1_0";
char gOv000_ScriptName_CH04_6_0[12] = "CH04_6_0";
char gOv000_ScriptName_CH29_5_2[12] = "CH29_5_2";
char gOv000_ScriptName_CH23_5_2[12] = "CH23_5_2";
char gOv000_ScriptName_CH14_5_4[12] = "CH14_5_4";
char gOv000_ScriptName_CH08_3_2[12] = "CH08_3_2";
char gOv000_ScriptName_CH31_7_0[12] = "CH31_7_0";
char gOv000_ScriptName_CH32_2_2[12] = "CH32_2_2";
char gOv000_ScriptName_CH44_1_5[12] = "CH44_1_5";
char gOv000_ScriptName_CH10_7_0[12] = "CH10_7_0";
char gOv000_ScriptName_CH11_1_1[12] = "CH11_1_1";
char gOv000_ScriptName_U25_S3401_BEBTL[16] = "U25_S3401_BEBTL";
char gOv000_ScriptName_U69_S0701_WIN[16] = "U69_S0701_WIN";
char gOv000_ScriptName_U19_S4002_WIN[16] = "U19_S4002_WIN";
char gOv000_ScriptName_U85_S0101_BEBTL[16] = "U85_S0101_BEBTL";
char gOv000_ScriptName_U25_S2401_BEBTL[16] = "U25_S2401_BEBTL";
char gOv000_ScriptName_U25_S2102_BEBTL[16] = "U25_S2102_BEBTL";
char gOv000_ScriptName_U62_S4501_WIN[16] = "U62_S4501_WIN";
char gOv000_ScriptName_U84_S0101_BEBTL[16] = "U84_S0101_BEBTL";
char gOv000_ScriptName_U83_S0101_BEBTL[16] = "U83_S0101_BEBTL";
char gOv000_ScriptName_U74_S1801_WIN[16] = "U74_S1801_WIN";
char gOv000_ScriptName_U27_S0701_WIN[16] = "U27_S0701_WIN";
char gOv000_ScriptName_U82_S0101_BEBTL[16] = "U82_S0101_BEBTL";
char gOv000_ScriptName_U19_S3901_BEBTL[16] = "U19_S3901_BEBTL";
char gOv000_ScriptName_U81_S0101_BEBTL[16] = "U81_S0101_BEBTL";
char gOv000_ScriptName_U70_S4501_WIN[16] = "U70_S4501_WIN";
char gOv000_ScriptName_U17_S4105_NOBTL[16] = "U17_S4105_NOBTL";
char gOv000_ScriptName_U14_S0101_WIN[16] = "U14_S0101_WIN";
char gOv000_ScriptName_U66_S0408_WIN[16] = "U66_S0408_WIN";
char gOv000_ScriptName_U05_S4001_LOSE[16] = "U05_S4001_LOSE";
char gOv000_ScriptName_U15_S4501_BEBTL[16] = "U15_S4501_BEBTL";
char gOv000_ScriptName_U15_S4002_BEBTL[16] = "U15_S4002_BEBTL";
char gOv000_ScriptName_U78_S0101_BEBTL[16] = "U78_S0101_BEBTL";
char gOv000_ScriptName_U74_S2502_DRAW[16] = "U74_S2502_DRAW";
char gOv000_ScriptName_U77_S0101_BEBTL[16] = "U77_S0101_BEBTL";
char gOv000_ScriptName_U15_S2001_BEBTL[16] = "U15_S2001_BEBTL";
char gOv000_ScriptName_U12_S2403_LOSE[16] = "U12_S2403_LOSE";
char gOv000_ScriptName_U12_S2403_DRAW[16] = "U12_S2403_DRAW";
char gOv000_ScriptName_U14_S0402_BEBTL[16] = "U14_S0402_BEBTL";
char gOv000_ScriptName_U14_S0101_BEBTL[16] = "U14_S0101_BEBTL";
char gOv000_ScriptName_U75_S4501_BEBTL[16] = "U75_S4501_BEBTL";
char gOv000_ScriptName_U47_S0703_LOSE[16] = "U47_S0703_LOSE";
char gOv000_ScriptName_U13_S0101_BEBTL[16] = "U13_S0101_BEBTL";
char gOv000_ScriptName_U75_S4001_BEBTL[16] = "U75_S4001_BEBTL";
char gOv000_ScriptName_U75_S3401_DRAW[16] = "U75_S3401_DRAW";
char gOv000_ScriptName_U12_S4501_DRAW[16] = "U12_S4501_DRAW";
char gOv000_ScriptName_U12_S4002_BEBTL[16] = "U12_S4002_BEBTL";
char gOv000_ScriptName_U12_S3401_BEBTL[16] = "U12_S3401_BEBTL";
char gOv000_ScriptName_U12_S2403_BEBTL[16] = "U12_S2403_BEBTL";
char gOv000_ScriptName_U13_S0101_DRAW[16] = "U13_S0101_DRAW";
char gOv000_ScriptName_U12_S1201_NOBTL[16] = "U12_S1201_NOBTL";
char gOv000_ScriptName_U74_S4401_BEBTL[16] = "U74_S4401_BEBTL";
char gOv000_ScriptName_U75_S4501_LOSE[16] = "U75_S4501_LOSE";
char gOv000_ScriptName_U75_S4501_DRAW[16] = "U75_S4501_DRAW";
char gOv000_ScriptName_U74_S3302_BEBTL[16] = "U74_S3302_BEBTL";
char gOv000_ScriptName_U09_S4002_BEBTL[16] = "U09_S4002_BEBTL";
char gOv000_ScriptName_U09_S3401_BEBTL[16] = "U09_S3401_BEBTL";
char gOv000_ScriptName_U14_S0101_DRAW[16] = "U14_S0101_DRAW";
char gOv000_ScriptName_U14_S0402_DRAW[16] = "U14_S0402_DRAW";
char gOv000_ScriptName_U15_S1704_LOSE[16] = "U15_S1704_LOSE";
char gOv000_ScriptName_U15_S2001_LOSE[16] = "U15_S2001_LOSE";
char gOv000_ScriptName_U15_S2001_DRAW[16] = "U15_S2001_DRAW";
char gOv000_ScriptName_U09_S0101_NOBTL[16] = "U09_S0101_NOBTL";
char gOv000_ScriptName_U08_S4501_DRAW[16] = "U08_S4501_DRAW";
char gOv000_ScriptName_U08_S4501_LOSE[16] = "U08_S4501_LOSE";
char gOv000_ScriptName_U15_S3401_DRAW[16] = "U15_S3401_DRAW";
char gOv000_ScriptName_U74_S0101_LOSE[16] = "U74_S0101_LOSE";
char gOv000_ScriptName_U08_S3401_DRAW[16] = "U08_S3401_DRAW";
char gOv000_ScriptName_U15_S4501_LOSE[16] = "U15_S4501_LOSE";
char gOv000_ScriptName_U15_S4501_DRAW[16] = "U15_S4501_DRAW";
char gOv000_ScriptName_U08_S1304_DRAW[16] = "U08_S1304_DRAW";
char gOv000_ScriptName_U73_S1101_LOSE[16] = "U73_S1101_LOSE";
char gOv000_ScriptName_U08_S0504_DRAW[16] = "U08_S0504_DRAW";
char gOv000_ScriptName_U17_S4501_DRAW[16] = "U17_S4501_DRAW";
char gOv000_ScriptName_U72_S4501_DRAW[16] = "U72_S4501_DRAW";
char gOv000_ScriptName_U72_S4501_LOSE[16] = "U72_S4501_LOSE";
char gOv000_ScriptName_U38_S4501_LOSE[16] = "U38_S4501_LOSE";
char gOv000_ScriptName_U19_S4002_LOSE[16] = "U19_S4002_LOSE";
char gOv000_ScriptName_U06_S2704_DRAW[16] = "U06_S2704_DRAW";
char gOv000_ScriptName_U03_S1601_LOSE[16] = "U03_S1601_LOSE";
char gOv000_ScriptName_U06_S2201_DRAW[16] = "U06_S2201_DRAW";
char gOv000_ScriptName_U19_S4501_LOSE[16] = "U19_S4501_LOSE";
char gOv000_ScriptName_U70_S4501_LOSE[16] = "U70_S4501_LOSE";
char gOv000_ScriptName_U05_S4501_DRAW[16] = "U05_S4501_DRAW";
char gOv000_ScriptName_U25_S2102_DRAW[16] = "U25_S2102_DRAW";
char gOv000_ScriptName_U25_S2401_LOSE[16] = "U25_S2401_LOSE";
char gOv000_ScriptName_U05_S4001_DRAW[16] = "U05_S4001_DRAW";
char gOv000_ScriptName_U70_S4002_DRAW[16] = "U70_S4002_DRAW";
char gOv000_ScriptName_U70_S4002_LOSE[16] = "U70_S4002_LOSE";
char gOv000_ScriptName_U25_S3107_LOSE[16] = "U25_S3107_LOSE";
char gOv000_ScriptName_U70_S2403_DRAW[16] = "U70_S2403_DRAW";
char gOv000_ScriptName_U08_S2403_LOSE[16] = "U08_S2403_LOSE";
char gOv000_ScriptName_U04_S4501_LOSE[16] = "U04_S4501_LOSE";
char gOv000_ScriptName_U27_S0701_LOSE[16] = "U27_S0701_LOSE";
char gOv000_ScriptName_U04_S3401_DRAW[16] = "U04_S3401_DRAW";
char gOv000_ScriptName_U70_S1801_DRAW[16] = "U70_S1801_DRAW";
char gOv000_ScriptName_U70_S1801_LOSE[16] = "U70_S1801_LOSE";
char gOv000_ScriptName_U27_S2401_LOSE[16] = "U27_S2401_LOSE";
char gOv000_ScriptName_U59_S4501_LOSE[16] = "U59_S4501_LOSE";
char gOv000_ScriptName_U04_S3101_LOSE[16] = "U04_S3101_LOSE";
char gOv000_ScriptName_U27_S4501_DRAW[16] = "U27_S4501_DRAW";
char gOv000_ScriptName_U28_S2401_DRAW[16] = "U28_S2401_DRAW";
char gOv000_ScriptName_U70_S0701_LOSE[16] = "U70_S0701_LOSE";
char gOv000_ScriptName_U70_S0302_DRAW[16] = "U70_S0302_DRAW";
char gOv000_ScriptName_U03_S4501_DRAW[16] = "U03_S4501_DRAW";
char gOv000_ScriptName_U28_S4501_LOSE[16] = "U28_S4501_LOSE";
char gOv000_ScriptName_U03_S2502_DRAW[16] = "U03_S2502_DRAW";
char gOv000_ScriptName_U70_S0101_DRAW[16] = "U70_S0101_DRAW";
char gOv000_ScriptName_U08_S1304_LOSE[16] = "U08_S1304_LOSE";
char gOv000_ScriptName_U94_S1601_LOSE[16] = "U94_S1601_LOSE";
char gOv000_ScriptName_U02_S4401_LOSE[16] = "U02_S4401_LOSE";
char gOv000_ScriptName_U02_S3302_DRAW[16] = "U02_S3302_DRAW";
char gOv000_ScriptName_U69_S4501_LOSE[16] = "U69_S4501_LOSE";
char gOv000_ScriptName_U38_S4002_LOSE[16] = "U38_S4002_LOSE";
char gOv000_ScriptName_U02_S1801_DRAW[16] = "U02_S1801_DRAW";
char gOv000_ScriptName_U69_S4002_DRAW[16] = "U69_S4002_DRAW";
char gOv000_ScriptName_U94_S2502_DRAW[16] = "U94_S2502_DRAW";
char gOv000_ScriptName_U38_S4501_DRAW[16] = "U38_S4501_DRAW";
char gOv000_ScriptName_U02_S0101_DRAW[16] = "U02_S0101_DRAW";
char gOv000_ScriptName_U09_S1304_DRAW[16] = "U09_S1304_DRAW";
char gOv000_ScriptName_U69_S2403_LOSE[16] = "U69_S2403_LOSE";
char gOv000_ScriptName_U94_S4501_DRAW[16] = "U94_S4501_DRAW";
char gOv000_ScriptName_U41_S2401_DRAW[16] = "U41_S2401_DRAW";
char gOv000_ScriptName_U04_S3401_LOSE[16] = "U04_S3401_LOSE";
char gOv000_ScriptName_U45_S1101_LOSE[16] = "U45_S1101_LOSE";
char gOv000_ScriptName_U45_S1101_DRAW[16] = "U45_S1101_DRAW";
char gOv000_ScriptName_U69_S0701_LOSE[16] = "U69_S0701_LOSE";
char gOv000_ScriptName_U69_S0302_DRAW[16] = "U69_S0302_DRAW";
char gOv000_ScriptName_U69_S0302_LOSE[16] = "U69_S0302_LOSE";
char gOv000_ScriptName_U74_S0701_DRAW[16] = "U74_S0701_DRAW";
char gOv000_ScriptName_U69_S0101_LOSE[16] = "U69_S0101_LOSE";
char gOv000_ScriptName_U68_S4501_DRAW[16] = "U68_S4501_DRAW";
char gOv000_ScriptName_U47_S3401_DRAW[16] = "U47_S3401_DRAW";
char gOv000_ScriptName_ACDM_REFERENCE[16] = "ACDM_REFERENCE";
char gOv000_ScriptName_U19_S3901_LOSE[16] = "U19_S3901_LOSE";
char gOv000_ScriptName_U68_S4002_LOSE[16] = "U68_S4002_LOSE";
char gOv000_ScriptName_U68_S2403_DRAW[16] = "U68_S2403_DRAW";
char gOv000_ScriptName_U47_S4001_DRAW[16] = "U47_S4001_DRAW";
char gOv000_ScriptName_U68_S2403_LOSE[16] = "U68_S2403_LOSE";
char gOv000_ScriptName_U68_S1801_DRAW[16] = "U68_S1801_DRAW";
char gOv000_ScriptName_U48_S2401_DRAW[16] = "U48_S2401_DRAW";
char gOv000_ScriptName_U49_S2401_LOSE[16] = "U49_S2401_LOSE";
char gOv000_ScriptName_U68_S0701_LOSE[16] = "U68_S0701_LOSE";
char gOv000_ScriptName_U68_S0301_DRAW[16] = "U68_S0301_DRAW";
char gOv000_ScriptName_U68_S0301_LOSE[16] = "U68_S0301_LOSE";
char gOv000_ScriptName_U53_S4501_LOSE[16] = "U53_S4501_LOSE";
char gOv000_ScriptName_U67_S4501_DRAW[16] = "U67_S4501_DRAW";
char gOv000_ScriptName_U67_S4501_LOSE[16] = "U67_S4501_LOSE";
char gOv000_ScriptName_U04_S0701_DRAW[16] = "U04_S0701_DRAW";
char gOv000_ScriptName_U02_S2502_LOSE[16] = "U02_S2502_LOSE";
char gOv000_ScriptName_U67_S2403_DRAW[16] = "U67_S2403_DRAW";
char gOv000_ScriptName_U67_S2403_LOSE[16] = "U67_S2403_LOSE";
char gOv000_ScriptName_U25_S3401_LOSE[16] = "U25_S3401_LOSE";
char gOv000_ScriptName_U55_S4501_DRAW[16] = "U55_S4501_DRAW";
char gOv000_ScriptName_U67_S1801_LOSE[16] = "U67_S1801_LOSE";
char gOv000_ScriptName_U56_S4501_DRAW[16] = "U56_S4501_DRAW";
char gOv000_ScriptName_U57_S4501_DRAW[16] = "U57_S4501_DRAW";
char gOv000_ScriptName_U59_S4501_DRAW[16] = "U59_S4501_DRAW";
char gOv000_ScriptName_U67_S0301_DRAW[16] = "U67_S0301_DRAW";
char gOv000_ScriptName_U67_S0301_LOSE[16] = "U67_S0301_LOSE";
char gOv000_ScriptName_U66_S4501_DRAW[16] = "U66_S4501_DRAW";
char gOv000_ScriptName_U09_S3401_LOSE[16] = "U09_S3401_LOSE";
char gOv000_ScriptName_U66_S4002_DRAW[16] = "U66_S4002_DRAW";
char gOv000_ScriptName_U66_S4002_LOSE[16] = "U66_S4002_LOSE";
char gOv000_ScriptName_U03_S4501_LOSE[16] = "U03_S4501_LOSE";
char gOv000_ScriptName_U09_S3401_DRAW[16] = "U09_S3401_DRAW";
char gOv000_ScriptName_U66_S1602_DRAW[16] = "U66_S1602_DRAW";
char gOv000_ScriptName_U66_S1602_LOSE[16] = "U66_S1602_LOSE";
char gOv000_ScriptName_U66_S0901_DRAW[16] = "U66_S0901_DRAW";
char gOv000_ScriptName_U69_S4501_DRAW[16] = "U69_S4501_DRAW";
char gOv000_ScriptName_U03_S2502_LOSE[16] = "U03_S2502_LOSE";
char gOv000_ScriptName_U66_S0503_DRAW[16] = "U66_S0503_DRAW";
char gOv000_ScriptName_U65_S0503_LOSE[16] = "U65_S0503_LOSE";
char gOv000_ScriptName_U65_S0503_DRAW[16] = "U65_S0503_DRAW";
char gOv000_ScriptName_U66_S0408_DRAW[16] = "U66_S0408_DRAW";
char gOv000_ScriptName_U66_S0408_LOSE[16] = "U66_S0408_LOSE";
char gOv000_ScriptName_U69_S2403_DRAW[16] = "U69_S2403_DRAW";
char gOv000_ScriptName_U06_S4001_LOSE[16] = "U06_S4001_LOSE";
char gOv000_ScriptName_U65_S1602_DRAW[16] = "U65_S1602_DRAW";
char gOv000_ScriptName_U65_S2401_LOSE[16] = "U65_S2401_LOSE";
char gOv000_ScriptName_U09_S2403_LOSE[16] = "U09_S2403_LOSE";
char gOv000_ScriptName_U65_S4002_LOSE[16] = "U65_S4002_LOSE";
char gOv000_ScriptName_U06_S2704_LOSE[16] = "U06_S2704_LOSE";
char gOv000_ScriptName_U65_S4501_LOSE[16] = "U65_S4501_LOSE";
char gOv000_ScriptName_U03_S1601_DRAW[16] = "U03_S1601_DRAW";
char gOv000_ScriptName_U66_S0503_LOSE[16] = "U66_S0503_LOSE";
char gOv000_ScriptName_U66_S2401_LOSE[16] = "U66_S2401_LOSE";
char gOv000_ScriptName_U66_S2401_DRAW[16] = "U66_S2401_DRAW";
char gOv000_ScriptName_U09_S4501_LOSE[16] = "U09_S4501_LOSE";
char gOv000_ScriptName_U67_S0701_LOSE[16] = "U67_S0701_LOSE";
char gOv000_ScriptName_U67_S1801_DRAW[16] = "U67_S1801_DRAW";
char gOv000_ScriptName_U67_S4002_LOSE[16] = "U67_S4002_LOSE";
char gOv000_ScriptName_U06_S2201_LOSE[16] = "U06_S2201_LOSE";
char gOv000_ScriptName_U68_S0701_DRAW[16] = "U68_S0701_DRAW";
char gOv000_ScriptName_U09_S1304_LOSE[16] = "U09_S1304_LOSE";
char gOv000_ScriptName_U68_S4002_DRAW[16] = "U68_S4002_DRAW";
char gOv000_ScriptName_U69_S0101_DRAW[16] = "U69_S0101_DRAW";
char gOv000_ScriptName_U69_S0701_DRAW[16] = "U69_S0701_DRAW";
char gOv000_ScriptName_U69_S1801_DRAW[16] = "U69_S1801_DRAW";
char gOv000_ScriptName_U01_S4501_LOSE[16] = "U01_S4501_LOSE";
char gOv000_ScriptName_U02_S0701_DRAW[16] = "U02_S0701_DRAW";
char gOv000_ScriptName_U69_S4002_LOSE[16] = "U69_S4002_LOSE";
char gOv000_ScriptName_U09_S0504_LOSE[16] = "U09_S0504_LOSE";
char gOv000_ScriptName_U70_S0101_LOSE[16] = "U70_S0101_LOSE";
char gOv000_ScriptName_U02_S4401_DRAW[16] = "U02_S4401_DRAW";
char gOv000_ScriptName_U70_S0701_DRAW[16] = "U70_S0701_DRAW";
char gOv000_ScriptName_U04_S4501_DRAW[16] = "U04_S4501_DRAW";
char gOv000_ScriptName_U70_S2403_LOSE[16] = "U70_S2403_LOSE";
char gOv000_ScriptName_U05_S3401_LOSE[16] = "U05_S3401_LOSE";
char gOv000_ScriptName_U06_S4501_LOSE[16] = "U06_S4501_LOSE";
char gOv000_ScriptName_U70_S4501_DRAW[16] = "U70_S4501_DRAW";
char gOv000_ScriptName_U06_S4001_DRAW[16] = "U06_S4001_DRAW";
char gOv000_ScriptName_U02_S0701_LOSE[16] = "U02_S0701_LOSE";
char gOv000_ScriptName_U73_S1101_DRAW[16] = "U73_S1101_DRAW";
char gOv000_ScriptName_U74_S0101_DRAW[16] = "U74_S0101_DRAW";
char gOv000_ScriptName_U09_S0504_BEBTL[16] = "U09_S0504_BEBTL";
char gOv000_ScriptName_U09_S1304_BEBTL[16] = "U09_S1304_BEBTL";
char gOv000_ScriptName_U09_S2403_BEBTL[16] = "U09_S2403_BEBTL";
char gOv000_ScriptName_U09_S4501_BEBTL[16] = "U09_S4501_BEBTL";
char gOv000_ScriptName_U74_S3902_NOBTL[16] = "U74_S3902_NOBTL";
char gOv000_ScriptName_U75_S3401_BEBTL[16] = "U75_S3401_BEBTL";
char gOv000_ScriptName_U12_S4501_BEBTL[16] = "U12_S4501_BEBTL";
char gOv000_ScriptName_U76_S0101_BEBTL[16] = "U76_S0101_BEBTL";
char gOv000_ScriptName_U15_S1704_BEBTL[16] = "U15_S1704_BEBTL";
char gOv000_ScriptName_U79_S0101_BEBTL[16] = "U79_S0101_BEBTL";
char gOv000_ScriptName_U80_S0101_BEBTL[16] = "U80_S0101_BEBTL";
char gOv000_ScriptName_U17_S4501_BEBTL[16] = "U17_S4501_BEBTL";
char gOv000_ScriptName_U19_S4002_BEBTL[16] = "U19_S4002_BEBTL";
char gOv000_ScriptName_U25_S0101_NOBTL[16] = "U25_S0101_NOBTL";
char gOv000_ScriptName_U25_S3107_BEBTL[16] = "U25_S3107_BEBTL";
char gOv000_ScriptName_U87_S0101_BEBTL[16] = "U87_S0101_BEBTL";
char gOv000_ScriptName_U27_S0101_NOBTL[16] = "U27_S0101_NOBTL";
char gOv000_ScriptName_U88_S0101_BEBTL[16] = "U88_S0101_BEBTL";
char gOv000_ScriptName_U27_S2401_BEBTL[16] = "U27_S2401_BEBTL";
char gOv000_ScriptName_U27_S4501_BEBTL[16] = "U27_S4501_BEBTL";
char gOv000_ScriptName_U90_S0101_BEBTL[16] = "U90_S0101_BEBTL";
char gOv000_ScriptName_U28_S0701_NOBTL[16] = "U28_S0701_NOBTL";
char gOv000_ScriptName_U91_S0101_BEBTL[16] = "U91_S0101_BEBTL";
char gOv000_ScriptName_U28_S4501_BEBTL[16] = "U28_S4501_BEBTL";
char gOv000_ScriptName_U92_S0101_BEBTL[16] = "U92_S0101_BEBTL";
char gOv000_ScriptName_U30_S0102_NOBTL[16] = "U30_S0102_NOBTL";
char gOv000_ScriptName_U30_S0103_NOBTL[16] = "U30_S0103_NOBTL";
char gOv000_ScriptName_U31_S0102_NOBTL[16] = "U31_S0102_NOBTL";
char gOv000_ScriptName_U94_S0101_NOBTL[16] = "U94_S0101_NOBTL";
char gOv000_ScriptName_U37_S4002_BEBTL[16] = "U37_S4002_BEBTL";
char gOv000_ScriptName_U94_S1201_NOBTL[16] = "U94_S1201_NOBTL";
char gOv000_ScriptName_U37_S4501_BEBTL[16] = "U37_S4501_BEBTL";
char gOv000_ScriptName_U94_S2502_BEBTL[16] = "U94_S2502_BEBTL";
char gOv000_ScriptName_U38_S4501_BEBTL[16] = "U38_S4501_BEBTL";
char gOv000_ScriptName_U94_S4501_BEBTL[16] = "U94_S4501_BEBTL";
char gOv000_ScriptName_U45_S1101_BEBTL[16] = "U45_S1101_BEBTL";
char gOv000_ScriptName_U47_S0703_BEBTL[16] = "U47_S0703_BEBTL";
char gOv000_ScriptName_U47_S2401_BEBTL[16] = "U47_S2401_BEBTL";
char gOv000_ScriptName_U47_S3401_BEBTL[16] = "U47_S3401_BEBTL";
char gOv000_ScriptName_U48_S2401_BEBTL[16] = "U48_S2401_BEBTL";
char gOv000_ScriptName_U49_S2401_BEBTL[16] = "U49_S2401_BEBTL";
char gOv000_ScriptName_U54_S4501_BEBTL[16] = "U54_S4501_BEBTL";
char gOv000_ScriptName_U55_S4501_BEBTL[16] = "U55_S4501_BEBTL";
char gOv000_ScriptName_U57_S4501_BEBTL[16] = "U57_S4501_BEBTL";
char gOv000_ScriptName_U59_S4501_BEBTL[16] = "U59_S4501_BEBTL";
char gOv000_ScriptName_ACDM_SEIKO_SHIP[16] = "ACDM_SEIKO_SHIP";
char gOv000_ScriptName_U63_S4501_BEBTL[16] = "U63_S4501_BEBTL";
char gOv000_ScriptName_U65_S0407_BEBTL[16] = "U65_S0407_BEBTL";
char gOv000_ScriptName_U65_S0503_BEBTL[16] = "U65_S0503_BEBTL";
char gOv000_ScriptName_U65_S1602_BEBTL[16] = "U65_S1602_BEBTL";
char gOv000_ScriptName_U04_S2503_NOBTL[16] = "U04_S2503_NOBTL";
char gOv000_ScriptName_U65_S2401_BEBTL[16] = "U65_S2401_BEBTL";
char gOv000_ScriptName_U65_S4002_BEBTL[16] = "U65_S4002_BEBTL";
char gOv000_ScriptName_U66_S0101_NOBTL[16] = "U66_S0101_NOBTL";
char gOv000_ScriptName_U66_S0408_BEBTL[16] = "U66_S0408_BEBTL";
char gOv000_ScriptName_U66_S0901_BEBTL[16] = "U66_S0901_BEBTL";
char gOv000_ScriptName_U66_S1602_BEBTL[16] = "U66_S1602_BEBTL";
char gOv000_ScriptName_U66_S4002_BEBTL[16] = "U66_S4002_BEBTL";
char gOv000_ScriptName_U66_S4501_BEBTL[16] = "U66_S4501_BEBTL";
char gOv000_ScriptName_U67_S0301_BEBTL[16] = "U67_S0301_BEBTL";
char gOv000_ScriptName_U67_S0701_BEBTL[16] = "U67_S0701_BEBTL";
char gOv000_ScriptName_U67_S2403_BEBTL[16] = "U67_S2403_BEBTL";
char gOv000_ScriptName_U67_S4002_BEBTL[16] = "U67_S4002_BEBTL";
char gOv000_ScriptName_U68_S0101_NOBTL[16] = "U68_S0101_NOBTL";
char gOv000_ScriptName_U68_S0301_BEBTL[16] = "U68_S0301_BEBTL";
char gOv000_ScriptName_U68_S1801_BEBTL[16] = "U68_S1801_BEBTL";
char gOv000_ScriptName_U68_S2403_BEBTL[16] = "U68_S2403_BEBTL";
char gOv000_ScriptName_U68_S4501_BEBTL[16] = "U68_S4501_BEBTL";
char gOv000_ScriptName_U69_S0101_BEBTL[16] = "U69_S0101_BEBTL";
char gOv000_ScriptName_U69_S0302_BEBTL[16] = "U69_S0302_BEBTL";
char gOv000_ScriptName_U69_S0701_BEBTL[16] = "U69_S0701_BEBTL";
char gOv000_ScriptName_U01_S4501_BEBTL[16] = "U01_S4501_BEBTL";
char gOv000_ScriptName_U69_S2403_BEBTL[16] = "U69_S2403_BEBTL";
char gOv000_ScriptName_U69_S4002_BEBTL[16] = "U69_S4002_BEBTL";
char gOv000_ScriptName_U02_S0701_BEBTL[16] = "U02_S0701_BEBTL";
char gOv000_ScriptName_U69_S4501_BEBTL[16] = "U69_S4501_BEBTL";
char gOv000_ScriptName_U02_S2502_BEBTL[16] = "U02_S2502_BEBTL";
char gOv000_ScriptName_U02_S3902_NOBTL[16] = "U02_S3902_NOBTL";
char gOv000_ScriptName_U02_S4401_BEBTL[16] = "U02_S4401_BEBTL";
char gOv000_ScriptName_U03_S1201_NOBTL[16] = "U03_S1201_NOBTL";
char gOv000_ScriptName_U03_S1601_BEBTL[16] = "U03_S1601_BEBTL";
char gOv000_ScriptName_U70_S0302_BEBTL[16] = "U70_S0302_BEBTL";
char gOv000_ScriptName_U03_S4501_BEBTL[16] = "U03_S4501_BEBTL";
char gOv000_ScriptName_U04_S0701_BEBTL[16] = "U04_S0701_BEBTL";
char gOv000_ScriptName_U04_S3101_BEBTL[16] = "U04_S3101_BEBTL";
char gOv000_ScriptName_U04_S3401_BEBTL[16] = "U04_S3401_BEBTL";
char gOv000_ScriptName_U04_S4001_NOBTL[16] = "U04_S4001_NOBTL";
char gOv000_ScriptName_U04_S4501_BEBTL[16] = "U04_S4501_BEBTL";
char gOv000_ScriptName_U70_S4002_BEBTL[16] = "U70_S4002_BEBTL";
char gOv000_ScriptName_U05_S4001_BEBTL[16] = "U05_S4001_BEBTL";
char gOv000_ScriptName_U05_S4501_BEBTL[16] = "U05_S4501_BEBTL";
char gOv000_ScriptName_U06_S2201_BEBTL[16] = "U06_S2201_BEBTL";
char gOv000_ScriptName_U72_S0101_NOBTL[16] = "U72_S0101_NOBTL";
char gOv000_ScriptName_U06_S4001_BEBTL[16] = "U06_S4001_BEBTL";
char gOv000_ScriptName_U72_S2102_NOBTL[16] = "U72_S2102_NOBTL";
char gOv000_ScriptName_U06_S4501_BEBTL[16] = "U06_S4501_BEBTL";
char gOv000_ScriptName_U08_S0101_NOBTL[16] = "U08_S0101_NOBTL";
char gOv000_ScriptName_U73_S1101_BEBTL[16] = "U73_S1101_BEBTL";
char gOv000_ScriptName_U08_S1304_BEBTL[16] = "U08_S1304_BEBTL";
char gOv000_ScriptName_U08_S3401_BEBTL[16] = "U08_S3401_BEBTL";
char gOv000_ScriptName_U74_S0101_BEBTL[16] = "U74_S0101_BEBTL";
char gOv000_ScriptName_U08_S4501_BEBTL[16] = "U08_S4501_BEBTL";
char gOv000_ScriptName_U74_S0701_BEBTL[16] = "U74_S0701_BEBTL";
char gOv000_ScriptName_U12_S1704_DRAW[16] = "U12_S1704_DRAW";
char gOv000_ScriptName_U74_S4401_LOSE[16] = "U74_S4401_LOSE";
char gOv000_ScriptName_U74_S3302_DRAW[16] = "U74_S3302_DRAW";
char gOv000_ScriptName_ACDM_SEIKO_U[16] = "ACDM_SEIKO_U";
char gOv000_ScriptName_U74_S3302_LOSE[16] = "U74_S3302_LOSE";
char gOv000_ScriptName_U09_S4002_DRAW[16] = "U09_S4002_DRAW";
char gOv000_ScriptName_U47_S4001_WIN[16] = "U47_S4001_WIN";
char gOv000_ScriptName_U13_S0402_WIN[16] = "U13_S0402_WIN";
char gOv000_ScriptName_U74_S2502_LOSE[16] = "U74_S2502_LOSE";
char gOv000_ScriptName_U09_S2403_DRAW[16] = "U09_S2403_DRAW";
char gOv000_ScriptName_U74_S1801_DRAW[16] = "U74_S1801_DRAW";
char gOv000_ScriptName_U05_S4001_WIN[16] = "U05_S4001_WIN";
char gOv000_ScriptName_U09_S0504_DRAW[16] = "U09_S0504_DRAW";
char gOv000_ScriptName_U74_S0701_LOSE[16] = "U74_S0701_LOSE";
char gOv000_ScriptName_U04_S3101_WIN[16] = "U04_S3101_WIN";
char gOv000_ScriptName_U75_S4001_WIN[16] = "U75_S4001_WIN";
char gOv000_ScriptName_U14_S0402_WIN[16] = "U14_S0402_WIN";
char gOv000_ScriptName_U15_S2001_WIN[16] = "U15_S2001_WIN";
char gOv000_ScriptName_U08_S4002_WIN[16] = "U08_S4002_WIN";
char gOv000_ScriptName_U13_S0101_WIN[16] = "U13_S0101_WIN";
char gOv000_ScriptName_U08_S3401_WIN[16] = "U08_S3401_WIN";
char gOv000_ScriptName_U08_S2403_WIN[16] = "U08_S2403_WIN";
char gOv000_ScriptName_U78_S0101_WIN[16] = "U78_S0101_WIN";
char gOv000_ScriptName_U12_S4501_WIN[16] = "U12_S4501_WIN";
char gOv000_ScriptName_U69_S4501_WIN[16] = "U69_S4501_WIN";
char gOv000_ScriptName_U06_S4501_WIN[16] = "U06_S4501_WIN";
char gOv000_ScriptName_U70_S4002_WIN[16] = "U70_S4002_WIN";
char gOv000_ScriptName_U83_S0101_WIN[16] = "U83_S0101_WIN";
char gOv000_ScriptName_U06_S2201_WIN[16] = "U06_S2201_WIN";
char gOv000_ScriptName_U28_S2401_WIN[16] = "U28_S2401_WIN";
char gOv000_ScriptName_U94_S1601_WIN[16] = "U94_S1601_WIN";
char gOv000_ScriptName_U37_S4002_WIN[16] = "U37_S4002_WIN";
char gOv000_ScriptName_U06_S2704_WIN[16] = "U06_S2704_WIN";
char gOv000_ScriptName_U15_S1704_WIN[16] = "U15_S1704_WIN";
char gOv000_ScriptName_U15_S3401_WIN[16] = "U15_S3401_WIN";
char gOv000_ScriptName_U37_S4501_WIN[16] = "U37_S4501_WIN";
char gOv000_ScriptName_U04_S4501_WIN[16] = "U04_S4501_WIN";
char gOv000_ScriptName_U77_S0101_WIN[16] = "U77_S0101_WIN";
char gOv000_ScriptName_U70_S2403_WIN[16] = "U70_S2403_WIN";
char gOv000_ScriptName_U92_S0101_WIN[16] = "U92_S0101_WIN";
char gOv000_ScriptName_U15_S4002_WIN[16] = "U15_S4002_WIN";
char gOv000_ScriptName_U09_S0504_WIN[16] = "U09_S0504_WIN";
char gOv000_ScriptName_U15_S4501_WIN[16] = "U15_S4501_WIN";
char gOv000_ScriptName_U28_S4501_WIN[16] = "U28_S4501_WIN";
char gOv000_ScriptName_U79_S0101_WIN[16] = "U79_S0101_WIN";
char gOv000_ScriptName_U17_S4501_WIN[16] = "U17_S4501_WIN";
char gOv000_ScriptName_U94_S2502_WIN[16] = "U94_S2502_WIN";
char gOv000_ScriptName_U38_S4002_WIN[16] = "U38_S4002_WIN";
char gOv000_ScriptName_U02_S0701_WIN[16] = "U02_S0701_WIN";
char gOv000_ScriptName_U80_S0101_WIN[16] = "U80_S0101_WIN";
char gOv000_ScriptName_U70_S0101_WIN[16] = "U70_S0101_WIN";
char gOv000_ScriptName_U41_S2401_WIN[16] = "U41_S2401_WIN";
char gOv000_ScriptName_U09_S1304_WIN[16] = "U09_S1304_WIN";
char gOv000_ScriptName_U69_S1801_WIN[16] = "U69_S1801_WIN";
char gOv000_ScriptName_U73_S1101_WIN[16] = "U73_S1101_WIN";
char gOv000_ScriptName_U47_S0703_WIN[16] = "U47_S0703_WIN";
char gOv000_ScriptName_U19_S3901_WIN[16] = "U19_S3901_WIN";
char gOv000_ScriptName_U69_S0101_WIN[16] = "U69_S0101_WIN";
char gOv000_ScriptName_U03_S1601_WIN[16] = "U03_S1601_WIN";
char gOv000_ScriptName_U74_S4401_WIN[16] = "U74_S4401_WIN";
char gOv000_ScriptName_U75_S3401_WIN[16] = "U75_S3401_WIN";
char gOv000_ScriptName_U05_S4501_WIN[16] = "U05_S4501_WIN";
char gOv000_ScriptName_U38_S4501_WIN[16] = "U38_S4501_WIN";
char gOv000_ScriptName_U04_S0701_WIN[16] = "U04_S0701_WIN";
char gOv000_ScriptName_U03_S2502_WIN[16] = "U03_S2502_WIN";
char gOv000_ScriptName_U68_S2403_WIN[16] = "U68_S2403_WIN";
char gOv000_ScriptName_U19_S4501_WIN[16] = "U19_S4501_WIN";
char gOv000_ScriptName_U74_S3302_WIN[16] = "U74_S3302_WIN";
char gOv000_ScriptName_U65_S2401_WIN[16] = "U65_S2401_WIN";
char gOv000_ScriptName_U68_S0701_WIN[16] = "U68_S0701_WIN";
char gOv000_ScriptName_U55_S4501_WIN[16] = "U55_S4501_WIN";
char gOv000_ScriptName_U56_S4501_WIN[16] = "U56_S4501_WIN";
char gOv000_ScriptName_U67_S4501_WIN[16] = "U67_S4501_WIN";
char gOv000_ScriptName_U67_S4002_WIN[16] = "U67_S4002_WIN";
char gOv000_ScriptName_U67_S2403_WIN[16] = "U67_S2403_WIN";
char gOv000_ScriptName_U59_S4501_WIN[16] = "U59_S4501_WIN";
char gOv000_ScriptName_U67_S1801_WIN[16] = "U67_S1801_WIN";
char gOv000_ScriptName_U89_S0101_WIN[16] = "U89_S0101_WIN";
char gOv000_ScriptName_U63_S4501_WIN[16] = "U63_S4501_WIN";
char gOv000_ScriptName_U06_S4001_WIN[16] = "U06_S4001_WIN";
char gOv000_ScriptName_U66_S0503_WIN[16] = "U66_S0503_WIN";
char gOv000_ScriptName_U02_S0101_WIN[16] = "U02_S0101_WIN";
char gOv000_ScriptName_U67_S0301_WIN[16] = "U67_S0301_WIN";
char gOv000_ScriptName_U65_S0901_WIN[16] = "U65_S0901_WIN";
char gOv000_ScriptName_U66_S4501_WIN[16] = "U66_S4501_WIN";
char gOv000_ScriptName_SYSMSG_GOHOME[16] = "SYSMSG_GOHOME";
char gOv000_ScriptName_U93_S0101_WIN[16] = "U93_S0101_WIN";
char gOv000_ScriptName_U65_S4501_WIN[16] = "U65_S4501_WIN";
char gOv000_ScriptName_U85_S0101_WIN[16] = "U85_S0101_WIN";
char gOv000_ScriptName_U25_S2401_WIN[16] = "U25_S2401_WIN";
char gOv000_ScriptName_U66_S0901_WIN[16] = "U66_S0901_WIN";
char gOv000_ScriptName_U66_S1602_WIN[16] = "U66_S1602_WIN";
char gOv000_ScriptName_U66_S2401_WIN[16] = "U66_S2401_WIN";
char gOv000_ScriptName_U66_S4002_WIN[16] = "U66_S4002_WIN";
char gOv000_ScriptName_U67_S0701_WIN[16] = "U67_S0701_WIN";
char gOv000_ScriptName_U70_S0302_WIN[16] = "U70_S0302_WIN";
char gOv000_ScriptName_U68_S0301_WIN[16] = "U68_S0301_WIN";
char gOv000_ScriptName_U65_S4002_WIN[16] = "U65_S4002_WIN";
char gOv000_ScriptName_U02_S3302_WIN[16] = "U02_S3302_WIN";
char gOv000_ScriptName_U68_S4002_WIN[16] = "U68_S4002_WIN";
char gOv000_ScriptName_U68_S4501_WIN[16] = "U68_S4501_WIN";
char gOv000_ScriptName_U25_S3107_WIN[16] = "U25_S3107_WIN";
char gOv000_ScriptName_U69_S0302_WIN[16] = "U69_S0302_WIN";
char gOv000_ScriptName_ACDM_SEIKO_SM[16] = "ACDM_SEIKO_SM";
char gOv000_ScriptName_U02_S2502_WIN[16] = "U02_S2502_WIN";
char gOv000_ScriptName_U03_S4501_WIN[16] = "U03_S4501_WIN";
char gOv000_ScriptName_U70_S0701_WIN[16] = "U70_S0701_WIN";
char gOv000_ScriptName_U01_S4501_WIN[16] = "U01_S4501_WIN";
char gOv000_ScriptName_U02_S1801_WIN[16] = "U02_S1801_WIN";
char gOv000_ScriptName_U08_S0504_WIN[16] = "U08_S0504_WIN";
char gOv000_ScriptName_U27_S4501_WIN[16] = "U27_S4501_WIN";
char gOv000_ScriptName_U74_S1801_LOSE[16] = "U74_S1801_LOSE";
char gOv000_ScriptName_U47_S3401_LOSE[16] = "U47_S3401_LOSE";
char gOv000_ScriptName_U09_S4501_DRAW[16] = "U09_S4501_DRAW";
char gOv000_ScriptName_U74_S4401_DRAW[16] = "U74_S4401_DRAW";
char gOv000_ScriptName_U12_S3401_LOSE[16] = "U12_S3401_LOSE";
char gOv000_ScriptName_U12_S3401_DRAW[16] = "U12_S3401_DRAW";
char gOv000_ScriptName_U12_S4002_LOSE[16] = "U12_S4002_LOSE";
char gOv000_ScriptName_U75_S3401_LOSE[16] = "U75_S3401_LOSE";
char gOv000_ScriptName_U75_S4001_LOSE[16] = "U75_S4001_LOSE";
char gOv000_ScriptName_U75_S4001_DRAW[16] = "U75_S4001_DRAW";
char gOv000_ScriptName_U13_S0402_LOSE[16] = "U13_S0402_LOSE";
char gOv000_ScriptName_U13_S0402_DRAW[16] = "U13_S0402_DRAW";
char gOv000_ScriptName_U08_S3401_LOSE[16] = "U08_S3401_LOSE";
char gOv000_ScriptName_U14_S0101_LOSE[16] = "U14_S0101_LOSE";
char gOv000_ScriptName_U14_S0402_LOSE[16] = "U14_S0402_LOSE";
char gOv000_ScriptName_U15_S1704_DRAW[16] = "U15_S1704_DRAW";
char gOv000_ScriptName_U13_S0101_LOSE[16] = "U13_S0101_LOSE";
char gOv000_ScriptName_U15_S3401_LOSE[16] = "U15_S3401_LOSE";
char gOv000_ScriptName_U15_S4002_LOSE[16] = "U15_S4002_LOSE";
char gOv000_ScriptName_U12_S4501_LOSE[16] = "U12_S4501_LOSE";
char gOv000_ScriptName_U05_S3401_DRAW[16] = "U05_S3401_DRAW";
char gOv000_ScriptName_U17_S4501_LOSE[16] = "U17_S4501_LOSE";
char gOv000_ScriptName_U12_S4002_DRAW[16] = "U12_S4002_DRAW";
char gOv000_ScriptName_U19_S3901_DRAW[16] = "U19_S3901_DRAW";
char gOv000_ScriptName_U19_S4002_DRAW[16] = "U19_S4002_DRAW";
char gOv000_ScriptName_U08_S4002_LOSE[16] = "U08_S4002_LOSE";
char gOv000_ScriptName_U19_S4501_DRAW[16] = "U19_S4501_DRAW";
char gOv000_ScriptName_U25_S2102_LOSE[16] = "U25_S2102_LOSE";
char gOv000_ScriptName_U25_S2401_DRAW[16] = "U25_S2401_DRAW";
char gOv000_ScriptName_U37_S4501_LOSE[16] = "U37_S4501_LOSE";
char gOv000_ScriptName_U25_S3107_DRAW[16] = "U25_S3107_DRAW";
char gOv000_ScriptName_U25_S3401_DRAW[16] = "U25_S3401_DRAW";
char gOv000_ScriptName_U37_S4002_LOSE[16] = "U37_S4002_LOSE";
char gOv000_ScriptName_U27_S0701_DRAW[16] = "U27_S0701_DRAW";
char gOv000_ScriptName_U27_S2401_DRAW[16] = "U27_S2401_DRAW";
char gOv000_ScriptName_U27_S4501_LOSE[16] = "U27_S4501_LOSE";
char gOv000_ScriptName_U12_S1704_LOSE[16] = "U12_S1704_LOSE";
char gOv000_ScriptName_U28_S4501_DRAW[16] = "U28_S4501_DRAW";
char gOv000_ScriptName_U08_S0504_LOSE[16] = "U08_S0504_LOSE";
char gOv000_ScriptName_U37_S4002_DRAW[16] = "U37_S4002_DRAW";
char gOv000_ScriptName_U37_S4501_DRAW[16] = "U37_S4501_DRAW";
char gOv000_ScriptName_U94_S1601_DRAW[16] = "U94_S1601_DRAW";
char gOv000_ScriptName_U38_S4002_DRAW[16] = "U38_S4002_DRAW";
char gOv000_ScriptName_U94_S2502_LOSE[16] = "U94_S2502_LOSE";
char gOv000_ScriptName_U08_S4002_DRAW[16] = "U08_S4002_DRAW";
char gOv000_ScriptName_U94_S4501_LOSE[16] = "U94_S4501_LOSE";
char gOv000_ScriptName_U41_S2401_LOSE[16] = "U41_S2401_LOSE";
char gOv000_ScriptName_U28_S2401_LOSE[16] = "U28_S2401_LOSE";
char gOv000_ScriptName_U06_S4501_DRAW[16] = "U06_S4501_DRAW";
char gOv000_ScriptName_U47_S0703_DRAW[16] = "U47_S0703_DRAW";
char gOv000_ScriptName_U47_S2401_LOSE[16] = "U47_S2401_LOSE";
char gOv000_ScriptName_U47_S2401_DRAW[16] = "U47_S2401_DRAW";
char gOv000_ScriptName_U02_S3302_LOSE[16] = "U02_S3302_LOSE";
char gOv000_ScriptName_U47_S4001_LOSE[16] = "U47_S4001_LOSE";
char gOv000_ScriptName_U02_S0101_LOSE[16] = "U02_S0101_LOSE";
char gOv000_ScriptName_U48_S2401_LOSE[16] = "U48_S2401_LOSE";
char gOv000_ScriptName_U49_S2401_DRAW[16] = "U49_S2401_DRAW";
char gOv000_ScriptName_U09_S4002_LOSE[16] = "U09_S4002_LOSE";
char gOv000_ScriptName_U53_S4501_DRAW[16] = "U53_S4501_DRAW";
char gOv000_ScriptName_U54_S4501_DRAW[16] = "U54_S4501_DRAW";
char gOv000_ScriptName_U04_S0701_LOSE[16] = "U04_S0701_LOSE";
char gOv000_ScriptName_U55_S4501_LOSE[16] = "U55_S4501_LOSE";
char gOv000_ScriptName_U56_S4501_LOSE[16] = "U56_S4501_LOSE";
char gOv000_ScriptName_U57_S4501_LOSE[16] = "U57_S4501_LOSE";
char gOv000_ScriptName_ACDM_SEIKO_1ST[16] = "ACDM_SEIKO_1ST";
char gOv000_ScriptName_U62_S4501_LOSE[16] = "U62_S4501_LOSE";
char gOv000_ScriptName_U62_S4501_DRAW[16] = "U62_S4501_DRAW";
char gOv000_ScriptName_U02_S1801_LOSE[16] = "U02_S1801_LOSE";
char gOv000_ScriptName_U63_S4501_LOSE[16] = "U63_S4501_LOSE";
char gOv000_ScriptName_U63_S4501_DRAW[16] = "U63_S4501_DRAW";
char gOv000_ScriptName_U65_S0407_LOSE[16] = "U65_S0407_LOSE";
char gOv000_ScriptName_U65_S0407_DRAW[16] = "U65_S0407_DRAW";
char gOv000_ScriptName_U65_S0901_LOSE[16] = "U65_S0901_LOSE";
char gOv000_ScriptName_U65_S0901_DRAW[16] = "U65_S0901_DRAW";
char gOv000_ScriptName_U65_S1602_LOSE[16] = "U65_S1602_LOSE";
char gOv000_ScriptName_U65_S2401_DRAW[16] = "U65_S2401_DRAW";
char gOv000_ScriptName_U65_S4002_DRAW[16] = "U65_S4002_DRAW";
char gOv000_ScriptName_U65_S4501_DRAW[16] = "U65_S4501_DRAW";
char gOv000_ScriptName_U66_S0901_LOSE[16] = "U66_S0901_LOSE";
char gOv000_ScriptName_U66_S4501_LOSE[16] = "U66_S4501_LOSE";
char gOv000_ScriptName_U67_S0701_DRAW[16] = "U67_S0701_DRAW";
char gOv000_ScriptName_U67_S4002_DRAW[16] = "U67_S4002_DRAW";
char gOv000_ScriptName_U68_S1801_LOSE[16] = "U68_S1801_LOSE";
char gOv000_ScriptName_U68_S4501_LOSE[16] = "U68_S4501_LOSE";
char gOv000_ScriptName_U69_S1801_LOSE[16] = "U69_S1801_LOSE";
char gOv000_ScriptName_U01_S4501_DRAW[16] = "U01_S4501_DRAW";
char gOv000_ScriptName_U02_S2502_DRAW[16] = "U02_S2502_DRAW";
char gOv000_ScriptName_U70_S0302_LOSE[16] = "U70_S0302_LOSE";
char gOv000_ScriptName_U04_S3101_DRAW[16] = "U04_S3101_DRAW";
char gOv000_ScriptName_U15_S4002_DRAW[16] = "U15_S4002_DRAW";
char gOv000_ScriptName_U05_S4501_LOSE[16] = "U05_S4501_LOSE";
char gOv000_ScriptName_U54_S4501_LOSE[16] = "U54_S4501_LOSE";
char gOv000_ScriptName_U08_S2403_DRAW[16] = "U08_S2403_DRAW";
char gOv000_ScriptName_U74_S1801_BEBTL[16] = "U74_S1801_BEBTL";
char gOv000_ScriptName_U74_S2502_BEBTL[16] = "U74_S2502_BEBTL";
char gOv000_ScriptName_U12_S1704_BEBTL[16] = "U12_S1704_BEBTL";
char gOv000_ScriptName_U13_S0402_BEBTL[16] = "U13_S0402_BEBTL";
char gOv000_ScriptName_U15_S3401_BEBTL[16] = "U15_S3401_BEBTL";
char gOv000_ScriptName_U17_S4002_NOBTL[16] = "U17_S4002_NOBTL";
char gOv000_ScriptName_U19_S4501_BEBTL[16] = "U19_S4501_BEBTL";
char gOv000_ScriptName_U86_S0101_BEBTL[16] = "U86_S0101_BEBTL";
char gOv000_ScriptName_U27_S0701_BEBTL[16] = "U27_S0701_BEBTL";
char gOv000_ScriptName_U89_S0101_BEBTL[16] = "U89_S0101_BEBTL";
char gOv000_ScriptName_U28_S0101_NOBTL[16] = "U28_S0101_NOBTL";
char gOv000_ScriptName_U28_S2401_BEBTL[16] = "U28_S2401_BEBTL";
char gOv000_ScriptName_U93_S0101_BEBTL[16] = "U93_S0101_BEBTL";
char gOv000_ScriptName_U31_S0101_NOBTL[16] = "U31_S0101_NOBTL";
char gOv000_ScriptName_U31_S0103_NOBTL[16] = "U31_S0103_NOBTL";
char gOv000_ScriptName_U94_S1601_BEBTL[16] = "U94_S1601_BEBTL";
char gOv000_ScriptName_U38_S4002_BEBTL[16] = "U38_S4002_BEBTL";
char gOv000_ScriptName_U41_S2401_BEBTL[16] = "U41_S2401_BEBTL";
char gOv000_ScriptName_SCR_TEST_BUSTUP[16] = "SCR_TEST_BUSTUP";
char gOv000_ScriptName_U47_S4001_BEBTL[16] = "U47_S4001_BEBTL";
char gOv000_ScriptName_U53_S4501_BEBTL[16] = "U53_S4501_BEBTL";
char gOv000_ScriptName_U56_S4501_BEBTL[16] = "U56_S4501_BEBTL";
char gOv000_ScriptName_U62_S4501_BEBTL[16] = "U62_S4501_BEBTL";
char gOv000_ScriptName_U65_S0101_NOBTL[16] = "U65_S0101_NOBTL";
char gOv000_ScriptName_U65_S0901_BEBTL[16] = "U65_S0901_BEBTL";
char gOv000_ScriptName_SYSMSG_GET_CARD[16] = "SYSMSG_GET_CARD";
char gOv000_ScriptName_U65_S4501_BEBTL[16] = "U65_S4501_BEBTL";
char gOv000_ScriptName_U66_S0503_BEBTL[16] = "U66_S0503_BEBTL";
char gOv000_ScriptName_U66_S2401_BEBTL[16] = "U66_S2401_BEBTL";
char gOv000_ScriptName_U67_S0101_NOBTL[16] = "U67_S0101_NOBTL";
char gOv000_ScriptName_U67_S1801_BEBTL[16] = "U67_S1801_BEBTL";
char gOv000_ScriptName_U67_S4501_BEBTL[16] = "U67_S4501_BEBTL";
char gOv000_ScriptName_U68_S0701_BEBTL[16] = "U68_S0701_BEBTL";
char gOv000_ScriptName_U68_S4002_BEBTL[16] = "U68_S4002_BEBTL";
char gOv000_ScriptName_U06_S2704_BEBTL[16] = "U06_S2704_BEBTL";
char gOv000_ScriptName_U69_S1801_BEBTL[16] = "U69_S1801_BEBTL";
char gOv000_ScriptName_U02_S0101_BEBTL[16] = "U02_S0101_BEBTL";
char gOv000_ScriptName_U02_S1801_BEBTL[16] = "U02_S1801_BEBTL";
char gOv000_ScriptName_U02_S3302_BEBTL[16] = "U02_S3302_BEBTL";
char gOv000_ScriptName_U70_S0101_BEBTL[16] = "U70_S0101_BEBTL";
char gOv000_ScriptName_U03_S2502_BEBTL[16] = "U03_S2502_BEBTL";
char gOv000_ScriptName_U70_S0701_BEBTL[16] = "U70_S0701_BEBTL";
char gOv000_ScriptName_U70_S1801_BEBTL[16] = "U70_S1801_BEBTL";
char gOv000_ScriptName_U70_S2403_BEBTL[16] = "U70_S2403_BEBTL";
char gOv000_ScriptName_U05_S3401_BEBTL[16] = "U05_S3401_BEBTL";
char gOv000_ScriptName_U70_S4501_BEBTL[16] = "U70_S4501_BEBTL";
char gOv000_ScriptName_U72_S1401_NOBTL[16] = "U72_S1401_NOBTL";
char gOv000_ScriptName_U72_S4501_BEBTL[16] = "U72_S4501_BEBTL";
char gOv000_ScriptName_U08_S0504_BEBTL[16] = "U08_S0504_BEBTL";
char gOv000_ScriptName_U08_S2403_BEBTL[16] = "U08_S2403_BEBTL";
char gOv000_ScriptName_U08_S4002_BEBTL[16] = "U08_S4002_BEBTL";
char gOv000_ScriptName_U03_S0101_NOBTL[16] = "U03_S0101_NOBTL";
char gOv000_ScriptName_SYSMSG_SLEEP[16] = "SYSMSG_SLEEP";
char gOv000_ScriptName_ACDM_SHOP_NO[16] = "ACDM_SHOP_NO";
char gOv000_ScriptName_U74_S0701_WIN[16] = "U74_S0701_WIN";
char gOv000_ScriptName_U09_S2403_WIN[16] = "U09_S2403_WIN";
char gOv000_ScriptName_U09_S4002_WIN[16] = "U09_S4002_WIN";
char gOv000_ScriptName_U75_S4501_WIN[16] = "U75_S4501_WIN";
char gOv000_ScriptName_U08_S4501_WIN[16] = "U08_S4501_WIN";
char gOv000_ScriptName_U02_S4401_WIN[16] = "U02_S4401_WIN";
char gOv000_ScriptName_U74_S0101_WIN[16] = "U74_S0101_WIN";
char gOv000_ScriptName_U05_S3401_WIN[16] = "U05_S3401_WIN";
char gOv000_ScriptName_U76_S0101_WIN[16] = "U76_S0101_WIN";
char gOv000_ScriptName_U81_S0101_WIN[16] = "U81_S0101_WIN";
char gOv000_ScriptName_U82_S0101_WIN[16] = "U82_S0101_WIN";
char gOv000_ScriptName_U86_S0101_WIN[16] = "U86_S0101_WIN";
char gOv000_ScriptName_U87_S0101_WIN[16] = "U87_S0101_WIN";
char gOv000_ScriptName_U12_S2403_WIN[16] = "U12_S2403_WIN";
char gOv000_ScriptName_U12_S3401_WIN[16] = "U12_S3401_WIN";
char gOv000_ScriptName_U08_S1304_WIN[16] = "U08_S1304_WIN";
char gOv000_ScriptName_U90_S0101_WIN[16] = "U90_S0101_WIN";
char gOv000_ScriptName_U12_S4002_WIN[16] = "U12_S4002_WIN";
char gOv000_ScriptName_U12_S1704_WIN[16] = "U12_S1704_WIN";
char gOv000_ScriptName_U30_S0101_ASK[16] = "U30_S0101_ASK";
char gOv000_ScriptName_U91_S0101_WIN[16] = "U91_S0101_WIN";
char gOv000_ScriptName_U04_S3401_WIN[16] = "U04_S3401_WIN";
char gOv000_ScriptName_U94_S4501_WIN[16] = "U94_S4501_WIN";
char gOv000_ScriptName_U70_S1801_WIN[16] = "U70_S1801_WIN";
char gOv000_ScriptName_U45_S1101_WIN[16] = "U45_S1101_WIN";
char gOv000_ScriptName_U47_S2401_WIN[16] = "U47_S2401_WIN";
char gOv000_ScriptName_U47_S3401_WIN[16] = "U47_S3401_WIN";
char gOv000_ScriptName_U48_S2401_WIN[16] = "U48_S2401_WIN";
char gOv000_ScriptName_U49_S2401_WIN[16] = "U49_S2401_WIN";
char gOv000_ScriptName_U53_S4501_WIN[16] = "U53_S4501_WIN";
char gOv000_ScriptName_U54_S4501_WIN[16] = "U54_S4501_WIN";
char gOv000_ScriptName_U69_S2403_WIN[16] = "U69_S2403_WIN";
char gOv000_ScriptName_U27_S2401_WIN[16] = "U27_S2401_WIN";
char gOv000_ScriptName_U88_S0101_WIN[16] = "U88_S0101_WIN";
char gOv000_ScriptName_U57_S4501_WIN[16] = "U57_S4501_WIN";
char gOv000_ScriptName_U72_S4501_WIN[16] = "U72_S4501_WIN";
char gOv000_ScriptName_ACDM_SEIKO_OT[16] = "ACDM_SEIKO_OT";
char gOv000_ScriptName_U65_S0407_WIN[16] = "U65_S0407_WIN";
char gOv000_ScriptName_U65_S0503_WIN[16] = "U65_S0503_WIN";
char gOv000_ScriptName_U69_S4002_WIN[16] = "U69_S4002_WIN";
char gOv000_ScriptName_U09_S4501_WIN[16] = "U09_S4501_WIN";
char gOv000_ScriptName_U74_S2502_WIN[16] = "U74_S2502_WIN";
char gOv000_ScriptName_U25_S3401_WIN[16] = "U25_S3401_WIN";
char gOv000_ScriptName_U25_S2102_WIN[16] = "U25_S2102_WIN";
char gOv000_ScriptName_U09_S3401_WIN[16] = "U09_S3401_WIN";
char gOv000_ScriptName_U84_S0101_WIN[16] = "U84_S0101_WIN";
char gOv000_ScriptName_U68_S1801_WIN[16] = "U68_S1801_WIN";
char gOv000_ScriptName_U65_S1602_WIN[16] = "U65_S1602_WIN";
char gOv000_ScriptName_ACDM_TOME_GETOUT[20] = "ACDM_TOME_GETOUT";
char gOv000_ScriptName_U59_S0000_TOROKU[20] = "U59_S0000_TOROKU";
char gOv000_ScriptName_SYSMSG_NOSLEEP_1[20] = "SYSMSG_NOSLEEP_1";
char gOv000_ScriptName_SYSMSG_NOSLEEP_2[20] = "SYSMSG_NOSLEEP_2";
char gOv000_ScriptName_SYSMSG_NOSLEEP_4[20] = "SYSMSG_NOSLEEP_4";
char gOv000_ScriptName_U65_S0000_TOROKU[20] = "U65_S0000_TOROKU";
char gOv000_ScriptName_U01_S0000_TOROKU[20] = "U01_S0000_TOROKU";
char gOv000_ScriptName_U69_S0000_TOROKU[20] = "U69_S0000_TOROKU";
char gOv000_ScriptName_U03_S0000_TOROKU[20] = "U03_S0000_TOROKU";
char gOv000_ScriptName_U04_S0000_TOROKU[20] = "U04_S0000_TOROKU";
char gOv000_ScriptName_U06_S0000_TOROKU[20] = "U06_S0000_TOROKU";
char gOv000_ScriptName_U73_S0000_TOROKU[20] = "U73_S0000_TOROKU";
char gOv000_ScriptName_U08_S0000_PLZCARD[20] = "U08_S0000_PLZCARD";
char gOv000_ScriptName_U09_S0000_FASTINP[20] = "U09_S0000_FASTINP";
char gOv000_ScriptName_U12_S0000_PLZCARD[20] = "U12_S0000_PLZCARD";
char gOv000_ScriptName_U13_S0000_FASTINP[20] = "U13_S0000_FASTINP";
char gOv000_ScriptName_U14_S0000_FASTINP[20] = "U14_S0000_FASTINP";
char gOv000_ScriptName_U75_S0000_PLZCARD[20] = "U75_S0000_PLZCARD";
char gOv000_ScriptName_U15_S0000_PLZCARD[20] = "U15_S0000_PLZCARD";
char gOv000_ScriptName_U17_S0000_PLZCARD[20] = "U17_S0000_PLZCARD";
char gOv000_ScriptName_U25_S0000_PLZCARD[20] = "U25_S0000_PLZCARD";
char gOv000_ScriptName_U27_S0000_FASTINP[20] = "U27_S0000_FASTINP";
char gOv000_ScriptName_U31_S0000_FASTINP[20] = "U31_S0000_FASTINP";
char gOv000_ScriptName_U37_S0000_PLZCARD[20] = "U37_S0000_PLZCARD";
char gOv000_ScriptName_U41_S0000_FASTINP[20] = "U41_S0000_FASTINP";
char gOv000_ScriptName_U41_S0000_PLZCARD[20] = "U41_S0000_PLZCARD";
char gOv000_ScriptName_U45_S0000_PLZCARD[20] = "U45_S0000_PLZCARD";
char gOv000_ScriptName_U47_S0000_FASTINP[20] = "U47_S0000_FASTINP";
char gOv000_ScriptName_U47_S0000_PLZCARD[20] = "U47_S0000_PLZCARD";
char gOv000_ScriptName_ACDM_KABAYAMA_1ST[20] = "ACDM_KABAYAMA_1ST";
char gOv000_ScriptName_U62_S0000_PLZCARD[20] = "U62_S0000_PLZCARD";
char gOv000_ScriptName_ACDM_SEIKO_ARRIVE[20] = "ACDM_SEIKO_ARRIVE";
char gOv000_ScriptName_U65_S0000_PLZCARD[20] = "U65_S0000_PLZCARD";
char gOv000_ScriptName_U66_S0000_PLZCARD[20] = "U66_S0000_PLZCARD";
char gOv000_ScriptName_U68_S0000_FASTINP[20] = "U68_S0000_FASTINP";
char gOv000_ScriptName_U68_S0000_PLZCARD[20] = "U68_S0000_PLZCARD";
char gOv000_ScriptName_U01_S0000_PLZCARD[20] = "U01_S0000_PLZCARD";
char gOv000_ScriptName_U69_S0000_PLZCARD[20] = "U69_S0000_PLZCARD";
char gOv000_ScriptName_U04_S0000_PLZCARD[20] = "U04_S0000_PLZCARD";
char gOv000_ScriptName_U05_S0000_PLZCARD[20] = "U05_S0000_PLZCARD";
char gOv000_ScriptName_U06_S0000_PLZCARD[20] = "U06_S0000_PLZCARD";
char gOv000_ScriptName_U73_S0000_PLZCARD[20] = "U73_S0000_PLZCARD";
char gOv000_ScriptName_U74_S0000_PLZRECIP[20] = "U74_S0000_PLZRECIP";
char gOv000_ScriptName_U12_S0000_PLZRECIP[20] = "U12_S0000_PLZRECIP";
char gOv000_ScriptName_U75_S0000_PLZRECIP[20] = "U75_S0000_PLZRECIP";
char gOv000_ScriptName_U14_S0000_PLZRECIP[20] = "U14_S0000_PLZRECIP";
char gOv000_ScriptName_U25_S0000_PLZRECIP[20] = "U25_S0000_PLZRECIP";
char gOv000_ScriptName_U25_S0000_GETCLOTH[20] = "U25_S0000_GETCLOTH";
char gOv000_ScriptName_U27_S0000_GETCLOTH[20] = "U27_S0000_GETCLOTH";
char gOv000_ScriptName_U28_S0000_PLZRECIP[20] = "U28_S0000_PLZRECIP";
char gOv000_ScriptName_U38_S0000_PLZRECIP[20] = "U38_S0000_PLZRECIP";
char gOv000_ScriptName_U41_S0000_PLZRECIP[20] = "U41_S0000_PLZRECIP";
char gOv000_ScriptName_U94_S0000_GETCLOTH[20] = "U94_S0000_GETCLOTH";
char gOv000_ScriptName_U45_S0000_PLZRECIP[20] = "U45_S0000_PLZRECIP";
char gOv000_ScriptName_ACDM_KABAYAMA_TUTO[20] = "ACDM_KABAYAMA_TUTO";
char gOv000_ScriptName_ACDM_KABAYAMA_TUME[20] = "ACDM_KABAYAMA_TUME";
char gOv000_ScriptName_ACDM_TOME_PRE_CARD[20] = "ACDM_TOME_PRE_CARD";
char gOv000_ScriptName_ACDM_TOME_PRE_LIST[20] = "ACDM_TOME_PRE_LIST";
char gOv000_ScriptName_U59_S0000_PLZRECIP[20] = "U59_S0000_PLZRECIP";
char gOv000_ScriptName_U62_S0000_PLZRECIP[20] = "U62_S0000_PLZRECIP";
char gOv000_ScriptName_U63_S0000_GETCLOTH[20] = "U63_S0000_GETCLOTH";
char gOv000_ScriptName_SYSMSG_STR_MYSTERY[20] = "SYSMSG_STR_MYSTERY";
char gOv000_ScriptName_SYSMSG_GOTO_TEST_0[20] = "SYSMSG_GOTO_TEST_0";
char gOv000_ScriptName_SYSMSG_GOTO_TEST_1[20] = "SYSMSG_GOTO_TEST_1";
char gOv000_ScriptName_U67_S0000_PLZRECIP[20] = "U67_S0000_PLZRECIP";
char gOv000_ScriptName_U68_S0000_PLZRECIP[20] = "U68_S0000_PLZRECIP";
char gOv000_ScriptName_U02_S0000_PLZRECIP[20] = "U02_S0000_PLZRECIP";
char gOv000_ScriptName_U03_S0000_PLZRECIP[20] = "U03_S0000_PLZRECIP";
char gOv000_ScriptName_U04_S0000_PLZRECIP[20] = "U04_S0000_PLZRECIP";
char gOv000_ScriptName_U05_S0000_PLZRECIP[20] = "U05_S0000_PLZRECIP";
char gOv000_ScriptName_U75_S0000_GETBCLOTH[20] = "U75_S0000_GETBCLOTH";
char gOv000_ScriptName_U75_S0000_GETNCLOTH[20] = "U75_S0000_GETNCLOTH";
char gOv000_ScriptName_U49_S0000_GETSPDUEL[20] = "U49_S0000_GETSPDUEL";
char gOv000_ScriptName_U53_S0000_GETSPDUEL[20] = "U53_S0000_GETSPDUEL";
char gOv000_ScriptName_ACDM_SEIKO_PRE_LIST[20] = "ACDM_SEIKO_PRE_LIST";
char gOv000_ScriptName_ACDM_SEIKO_NEW_PACK[20] = "ACDM_SEIKO_NEW_PACK";
char gOv000_ScriptName_SYSMSG_STR_NO_ENTER[20] = "SYSMSG_STR_NO_ENTER";
char gOv000_ScriptName_U05_S0000_GETBCLOTH[20] = "U05_S0000_GETBCLOTH";
char gOv000_ScriptName_U08_S0000_TOROKU[20] = "U08_S0000_TOROKU";
char gOv000_ScriptName_U09_S0000_TOROKU[20] = "U09_S0000_TOROKU";
char gOv000_ScriptName_U12_S0000_TOROKU[20] = "U12_S0000_TOROKU";
char gOv000_ScriptName_U13_S0000_TOROKU[20] = "U13_S0000_TOROKU";
char gOv000_ScriptName_U76_S0000_REGIST[20] = "U76_S0000_REGIST";
char gOv000_ScriptName_U77_S0000_REGIST[20] = "U77_S0000_REGIST";
char gOv000_ScriptName_U15_S0000_TOROKU[20] = "U15_S0000_TOROKU";
char gOv000_ScriptName_U79_S0000_REGIST[20] = "U79_S0000_REGIST";
char gOv000_ScriptName_U81_S0000_REGIST[20] = "U81_S0000_REGIST";
char gOv000_ScriptName_U82_S0000_REGIST[20] = "U82_S0000_REGIST";
char gOv000_ScriptName_U83_S0000_REGIST[20] = "U83_S0000_REGIST";
char gOv000_ScriptName_U84_S0000_REGIST[20] = "U84_S0000_REGIST";
char gOv000_ScriptName_U25_S0000_TOROKU[20] = "U25_S0000_TOROKU";
char gOv000_ScriptName_U87_S0000_REGIST[20] = "U87_S0000_REGIST";
char gOv000_ScriptName_U89_S0000_REGIST[20] = "U89_S0000_REGIST";
char gOv000_ScriptName_U27_S0000_TOROKU[20] = "U27_S0000_TOROKU";
char gOv000_ScriptName_U28_S0000_TOROKU[20] = "U28_S0000_TOROKU";
char gOv000_ScriptName_U92_S0000_REGIST[20] = "U92_S0000_REGIST";
char gOv000_ScriptName_U37_S0000_TOROKU[20] = "U37_S0000_TOROKU";
char gOv000_ScriptName_U38_S0000_TOROKU[20] = "U38_S0000_TOROKU";
char gOv000_ScriptName_U45_S0000_TOROKU[20] = "U45_S0000_TOROKU";
char gOv000_ScriptName_SYSMSG_NO_GO_OUT[20] = "SYSMSG_NO_GO_OUT";
char gOv000_ScriptName_ACDM_KABAYAMA_U2[20] = "ACDM_KABAYAMA_U2";
char gOv000_ScriptName_ACDM_KABAYAMA_U3[20] = "ACDM_KABAYAMA_U3";
char gOv000_ScriptName_ACDM_TOME_ARRIVE[20] = "ACDM_TOME_ARRIVE";
char gOv000_ScriptName_U62_S0000_TOROKU[20] = "U62_S0000_TOROKU";
char gOv000_ScriptName_SYSMSG_NOSLEEP_3[20] = "SYSMSG_NOSLEEP_3";
char gOv000_ScriptName_U66_S0000_TOROKU[20] = "U66_S0000_TOROKU";
char gOv000_ScriptName_U02_S0000_TOROKU[20] = "U02_S0000_TOROKU";
char gOv000_ScriptName_U05_S0000_TOROKU[20] = "U05_S0000_TOROKU";
char gOv000_ScriptName_U08_S0000_FASTINP[20] = "U08_S0000_FASTINP";
char gOv000_ScriptName_U09_S0000_PLZCARD[20] = "U09_S0000_PLZCARD";
char gOv000_ScriptName_U13_S0000_PLZCARD[20] = "U13_S0000_PLZCARD";
char gOv000_ScriptName_U14_S0000_PLZCARD[20] = "U14_S0000_PLZCARD";
char gOv000_ScriptName_U19_S0000_PLZCARD[20] = "U19_S0000_PLZCARD";
char gOv000_ScriptName_U27_S0000_PLZCARD[20] = "U27_S0000_PLZCARD";
char gOv000_ScriptName_U38_S0000_PLZCARD[20] = "U38_S0000_PLZCARD";
char gOv000_ScriptName_U94_S0000_PLZCARD[20] = "U94_S0000_PLZCARD";
char gOv000_ScriptName_ACDM_REFERENCE_NO[20] = "ACDM_REFERENCE_NO";
char gOv000_ScriptName_U49_S0000_FASTINP[20] = "U49_S0000_FASTINP";
char gOv000_ScriptName_ACDM_SEIKO_GETOUT[20] = "ACDM_SEIKO_GETOUT";
char gOv000_ScriptName_U67_S0000_FASTINP[20] = "U67_S0000_FASTINP";
char gOv000_ScriptName_U69_S0000_FASTINP[20] = "U69_S0000_FASTINP";
char gOv000_ScriptName_U70_S0000_FASTINP[20] = "U70_S0000_FASTINP";
char gOv000_ScriptName_U70_S0000_PLZCARD[20] = "U70_S0000_PLZCARD";
char gOv000_ScriptName_U08_S0000_PLZRECIP[20] = "U08_S0000_PLZRECIP";
char gOv000_ScriptName_U13_S0000_PLZRECIP[20] = "U13_S0000_PLZRECIP";
char gOv000_ScriptName_U15_S0000_PLZRECIP[20] = "U15_S0000_PLZRECIP";
char gOv000_ScriptName_U27_S0000_PLZRECIP[20] = "U27_S0000_PLZRECIP";
char gOv000_ScriptName_U28_S0000_GETCLOTH[20] = "U28_S0000_GETCLOTH";
char gOv000_ScriptName_U94_S0000_PLZRECIP[20] = "U94_S0000_PLZRECIP";
char gOv000_ScriptName_U47_S0000_PLZCARD2[20] = "U47_S0000_PLZCARD2";
char gOv000_ScriptName_U54_S0000_PLZRECIP[20] = "U54_S0000_PLZRECIP";
char gOv000_ScriptName_U57_S0000_GETCLOTH[20] = "U57_S0000_GETCLOTH";
char gOv000_ScriptName_U62_S0000_GETCLOTH[20] = "U62_S0000_GETCLOTH";
char gOv000_ScriptName_SYSMSG_NOSLEEP_YET[20] = "SYSMSG_NOSLEEP_YET";
char gOv000_ScriptName_U66_S0000_PLZRECIP[20] = "U66_S0000_PLZRECIP";
char gOv000_ScriptName_U01_S0000_PLZRECIP[20] = "U01_S0000_PLZRECIP";
char gOv000_ScriptName_U03_S0000_GETCLOTH[20] = "U03_S0000_GETCLOTH";
char gOv000_ScriptName_U70_S0000_PLZRECIP[20] = "U70_S0000_PLZRECIP";
char gOv000_ScriptName_U41_S0000_GETSPDUEL[20] = "U41_S0000_GETSPDUEL";
char gOv000_ScriptName_U54_S0000_GETSPDUEL[20] = "U54_S0000_GETSPDUEL";
char gOv000_ScriptName_ACDM_SEIKO_PRE_CARD[20] = "ACDM_SEIKO_PRE_CARD";
char gOv000_ScriptName_U05_S0000_GETNCLOTH[20] = "U05_S0000_GETNCLOTH";
char gOv000_ScriptName_U74_S0000_TOROKU[20] = "U74_S0000_TOROKU";
char gOv000_ScriptName_U75_S0000_TOROKU[20] = "U75_S0000_TOROKU";
char gOv000_ScriptName_U78_S0000_REGIST[20] = "U78_S0000_REGIST";
char gOv000_ScriptName_U80_S0000_REGIST[20] = "U80_S0000_REGIST";
char gOv000_ScriptName_U19_S0000_TOROKU[20] = "U19_S0000_TOROKU";
char gOv000_ScriptName_U85_S0000_REGIST[20] = "U85_S0000_REGIST";
char gOv000_ScriptName_U88_S0000_REGIST[20] = "U88_S0000_REGIST";
char gOv000_ScriptName_U90_S0000_REGIST[20] = "U90_S0000_REGIST";
char gOv000_ScriptName_U93_S0000_REGIST[20] = "U93_S0000_REGIST";
char gOv000_ScriptName_U94_S0000_TOROKU[20] = "U94_S0000_TOROKU";
char gOv000_ScriptName_ACDM_KABAYAMA_U1[20] = "ACDM_KABAYAMA_U1";
char gOv000_ScriptName_U54_S0000_TOROKU[20] = "U54_S0000_TOROKU";
char gOv000_ScriptName_SYSMSG_STR_WEIRD[20] = "SYSMSG_STR_WEIRD";
char gOv000_ScriptName_U67_S0000_TOROKU[20] = "U67_S0000_TOROKU";
char gOv000_ScriptName_U70_S0000_TOROKU[20] = "U70_S0000_TOROKU";
char gOv000_ScriptName_U12_S0000_FASTINP[20] = "U12_S0000_FASTINP";
char gOv000_ScriptName_U15_S0000_FASTINP[20] = "U15_S0000_FASTINP";
char gOv000_ScriptName_U28_S0000_FASTINP[20] = "U28_S0000_FASTINP";
char gOv000_ScriptName_SCR_JUMPFES_JUDAI[20] = "SCR_JUMPFES_JUDAI";
char gOv000_ScriptName_U54_S0000_PLZCARD[20] = "U54_S0000_PLZCARD";
char gOv000_ScriptName_U67_S0000_PLZCARD[20] = "U67_S0000_PLZCARD";
char gOv000_ScriptName_U02_S0000_PLZCARD[20] = "U02_S0000_PLZCARD";
char gOv000_ScriptName_U09_S0000_PLZRECIP[20] = "U09_S0000_PLZRECIP";
char gOv000_ScriptName_U17_S0000_PLZRECIP[20] = "U17_S0000_PLZRECIP";
char gOv000_ScriptName_U37_S0000_PLZRECIP[20] = "U37_S0000_PLZRECIP";
char gOv000_ScriptName_ACDM_REFERENCE_RET[20] = "ACDM_REFERENCE_RET";
char gOv000_ScriptName_ACDM_TOME_NEW_PACK[20] = "ACDM_TOME_NEW_PACK";
char gOv000_ScriptName_SYSMSG_GOTO_SCHOOL[20] = "SYSMSG_GOTO_SCHOOL";
char gOv000_ScriptName_U69_S0000_PLZRECIP[20] = "U69_S0000_PLZRECIP";
char gOv000_ScriptName_U06_S0000_PLZRECIP[20] = "U06_S0000_PLZRECIP";
char gOv000_ScriptName_U56_S0000_GETSPDUEL[20] = "U56_S0000_GETSPDUEL";
char gOv000_ScriptName_U72_S0000_GETSPDUEL[20] = "U72_S0000_GETSPDUEL";
char gOv000_ScriptName_U14_S0000_TOROKU[20] = "U14_S0000_TOROKU";
char gOv000_ScriptName_U17_S0000_TOROKU[20] = "U17_S0000_TOROKU";
char gOv000_ScriptName_U86_S0000_REGIST[20] = "U86_S0000_REGIST";
char gOv000_ScriptName_U91_S0000_REGIST[20] = "U91_S0000_REGIST";
char gOv000_ScriptName_U41_S0000_TOROKU[20] = "U41_S0000_TOROKU";
char gOv000_ScriptName_ACDM_KABAYAMA_NO[20] = "ACDM_KABAYAMA_NO";
char gOv000_ScriptName_U68_S0000_TOROKU[20] = "U68_S0000_TOROKU";
char gOv000_ScriptName_U74_S0000_PLZCARD[20] = "U74_S0000_PLZCARD";
char gOv000_ScriptName_U28_S0000_PLZCARD[20] = "U28_S0000_PLZCARD";
char gOv000_ScriptName_U59_S0000_PLZCARD[20] = "U59_S0000_PLZCARD";
char gOv000_ScriptName_U03_S0000_PLZCARD[20] = "U03_S0000_PLZCARD";
char gOv000_ScriptName_U19_S0000_PLZRECIP[20] = "U19_S0000_PLZRECIP";
char gOv000_ScriptName_U49_S0000_GETCLOTH[20] = "U49_S0000_GETCLOTH";
char gOv000_ScriptName_U65_S0000_PLZRECIP[20] = "U65_S0000_PLZRECIP";
char gOv000_ScriptName_U73_S0000_PLZRECIP[20] = "U73_S0000_PLZRECIP";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_3[24] = "ACDM_KABAYAMA_CL_TU_3";
char gOv000_ScriptName_SYSMSG_ACDM_NO_EVENT[24] = "SYSMSG_ACDM_NO_EVENT";
char gOv000_ScriptName_ACDM_KABAYAMA_FINISH[24] = "ACDM_KABAYAMA_FINISH";
char gOv000_ScriptName_SYSMSG_GOTO_TEST_R_0[24] = "SYSMSG_GOTO_TEST_R_0";
char gOv000_ScriptName_SYSMSG_GOTO_TEST_R_1[24] = "SYSMSG_GOTO_TEST_R_1";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_2[24] = "ACDM_KABAYAMA_CL_TT_2";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_3[24] = "ACDM_KABAYAMA_CL_TT_3";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_2[24] = "ACDM_KABAYAMA_CL_TU_2";
char gOv000_ScriptName_SYSMSG_ACDM_SHOP_SEIKO[24] = "SYSMSG_ACDM_SHOP_SEIKO";
char gOv000_ScriptName_SYSMSG_STR_NO_PERSON[24] = "SYSMSG_STR_NO_PERSON";
char gOv000_ScriptName_SYSMSG_ACDM_SHOP_TOME[24] = "SYSMSG_ACDM_SHOP_TOME";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_1[24] = "ACDM_KABAYAMA_CL_TU_1";
char gOv000_ScriptName_SYSMSG_GOTO_SCHOOL_R_0[24] = "SYSMSG_GOTO_SCHOOL_R_0";
char gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_1[24] = "ACDM_KABAYAMA_CL_TT_1";
char gOv000_ScriptName_SYSMSG_GOTO_SCHOOL_R_1[24] = "SYSMSG_GOTO_SCHOOL_R_1";

/* Only suffix has a known reader. In files, an empty string ends each list of names
 * and nulls fill the remaining slots. Two rows precede chapters 1 to 44, then duelists 1 to 94. */
StoryScriptNames gOv000_ScriptNames = {
    {
        gOv000_ScriptName_NOBTL, gOv000_ScriptName_BEBTL, gOv000_ScriptName_WIN,
        gOv000_ScriptName_LOSE, gOv000_ScriptName_DRAW, gOv000_ScriptName_FASTINP,
        gOv000_ScriptName_GETCLOTH, gOv000_ScriptName_GETSPDUEL, gOv000_ScriptName_TOROKU,
        gOv000_ScriptName_PLZRECIP, gOv000_ScriptName_PLZCARD, gOv000_ScriptName_PLZCARD2,
        gOv000_ScriptName_GETBCLOTH, gOv000_ScriptName_GETNCLOTH, gOv000_ScriptName_REGIST,
    },
    {
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_SCR_JUMPFES_JUDAI, gOv000_ScriptName_SCR_TEST_0,
            gOv000_ScriptName_SCR_TEST_BUSTUP, gOv000_ScriptName_SYSMSG_SAVE,
            gOv000_ScriptName_SYSMSG_SLEEP, gOv000_ScriptName_SYSMSG_NO_GO_OUT,
            gOv000_ScriptName_SYSMSG_ACDM_SHOP_TOME, gOv000_ScriptName_SYSMSG_ACDM_SHOP_SEIKO,
            gOv000_ScriptName_ACDM_REFERENCE, gOv000_ScriptName_ACDM_REFERENCE_NO,
            gOv000_ScriptName_ACDM_REFERENCE_RET, gOv000_ScriptName_SYSMSG_ACDM_NO_EVENT,
            gOv000_ScriptName_ACDM_KABAYAMA_1ST, gOv000_ScriptName_ACDM_KABAYAMA_U1,
            gOv000_ScriptName_ACDM_KABAYAMA_U2, gOv000_ScriptName_ACDM_KABAYAMA_U3,
            gOv000_ScriptName_ACDM_KABAYAMA_TUTO, gOv000_ScriptName_ACDM_KABAYAMA_TUME,
            gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_1, gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_2,
            gOv000_ScriptName_ACDM_KABAYAMA_CL_TT_3, gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_1,
            gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_2, gOv000_ScriptName_ACDM_KABAYAMA_CL_TU_3,
            gOv000_ScriptName_ACDM_KABAYAMA_NO, gOv000_ScriptName_ACDM_KABAYAMA_FINISH,
            gOv000_ScriptName_ACDM_TOME_U, gOv000_ScriptName_ACDM_TOME_PRE_CARD,
            gOv000_ScriptName_ACDM_TOME_PRE_LIST, gOv000_ScriptName_ACDM_TOME_NEW_PACK,
            gOv000_ScriptName_ACDM_TOME_ARRIVE, gOv000_ScriptName_ACDM_TOME_GETOUT,
            gOv000_ScriptName_ACDM_SEIKO_1ST, gOv000_ScriptName_ACDM_SEIKO_U,
            gOv000_ScriptName_ACDM_SEIKO_OT, gOv000_ScriptName_ACDM_SEIKO_SM,
            gOv000_ScriptName_ACDM_SEIKO_SHIP, gOv000_ScriptName_ACDM_SEIKO_PRE_LIST,
            gOv000_ScriptName_ACDM_SEIKO_NEW_PACK, gOv000_ScriptName_ACDM_SEIKO_PRE_CARD,
            gOv000_ScriptName_ACDM_SEIKO_ARRIVE, gOv000_ScriptName_ACDM_SEIKO_GETOUT,
            gOv000_ScriptName_ACDM_SHOP_NO, gOv000_ScriptName_SYSMSG_STR_NO_PERSON,
            gOv000_ScriptName_SYSMSG_STR_NO_ENTER, gOv000_ScriptName_SYSMSG_STR_WEIRD,
            gOv000_ScriptName_SYSMSG_STR_MYSTERY, gOv000_ScriptName_SYSMSG_GET_CARD,
            gOv000_ScriptName_SYSMSG_NOSLEEP_1, gOv000_ScriptName_SYSMSG_NOSLEEP_2,
            gOv000_ScriptName_SYSMSG_NOSLEEP_3, gOv000_ScriptName_SYSMSG_NOSLEEP_4,
            gOv000_ScriptName_SYSMSG_NOSLEEP_YET, gOv000_ScriptName_SYSMSG_GOTO_SCHOOL,
            gOv000_ScriptName_SYSMSG_GOTO_SCHOOL_R_0, gOv000_ScriptName_SYSMSG_GOTO_SCHOOL_R_1,
            gOv000_ScriptName_SYSMSG_GOTO_TEST_0, gOv000_ScriptName_SYSMSG_GOTO_TEST_1,
            gOv000_ScriptName_SYSMSG_GOTO_TEST_R_0, gOv000_ScriptName_SYSMSG_GOTO_TEST_R_1,
            gOv000_ScriptName_SYSMSG_GOHOME, gOv000_ScriptName_Empty,
        },
        /* Chapters */
        {
            gOv000_ScriptName_CH01_1_0, gOv000_ScriptName_CH01_1_1, gOv000_ScriptName_CH01_2_0,
            gOv000_ScriptName_CH01_3_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH02_1_0, gOv000_ScriptName_CH02_2_0, gOv000_ScriptName_CH02_3_0,
            gOv000_ScriptName_CH02_4_0, gOv000_ScriptName_CH02_5_0, gOv000_ScriptName_CH02_6_0,
            gOv000_ScriptName_CH02_7_0, gOv000_ScriptName_CH02_8_0, gOv000_ScriptName_CH02_9_0,
            gOv000_ScriptName_CH02_10_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH03_1_0, gOv000_ScriptName_CH03_1_1, gOv000_ScriptName_CH03_2_0,
            gOv000_ScriptName_CH03_3_0, gOv000_ScriptName_CH03_3_1, gOv000_ScriptName_CH03_3_2,
            gOv000_ScriptName_CH03_4_0, gOv000_ScriptName_CH03_5_0, gOv000_ScriptName_CH03_6_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH04_1_0, gOv000_ScriptName_CH04_2_0, gOv000_ScriptName_CH04_3_0,
            gOv000_ScriptName_CH04_4_0, gOv000_ScriptName_CH04_5_0, gOv000_ScriptName_CH04_6_0,
            gOv000_ScriptName_CH04_7_0, gOv000_ScriptName_CH04_7_1, gOv000_ScriptName_CH04_7_2,
            gOv000_ScriptName_CH04_7_3, gOv000_ScriptName_CH04_8_0, gOv000_ScriptName_CH04_9_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH05_1_0, gOv000_ScriptName_CH05_2_0, gOv000_ScriptName_CH05_2_1,
            gOv000_ScriptName_CH05_2_2, gOv000_ScriptName_CH05_2_3, gOv000_ScriptName_CH05_2_4,
            gOv000_ScriptName_CH05_3_0, gOv000_ScriptName_CH05_4_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH06_1_0, gOv000_ScriptName_CH06_2_0, gOv000_ScriptName_CH06_2_1,
            gOv000_ScriptName_CH06_2_2, gOv000_ScriptName_CH06_2_3, gOv000_ScriptName_CH06_2_4,
            gOv000_ScriptName_CH06_2_5, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH07_1_0, gOv000_ScriptName_CH07_2_0, gOv000_ScriptName_CH07_3_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH08_1_0, gOv000_ScriptName_CH08_2_0, gOv000_ScriptName_CH08_3_0,
            gOv000_ScriptName_CH08_3_1, gOv000_ScriptName_CH08_3_2, gOv000_ScriptName_CH08_3_3,
            gOv000_ScriptName_CH08_3_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH09_1_0, gOv000_ScriptName_CH09_1_1, gOv000_ScriptName_CH09_1_2,
            gOv000_ScriptName_CH09_1_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH10_1_0, gOv000_ScriptName_CH10_2_0, gOv000_ScriptName_CH10_3_0,
            gOv000_ScriptName_CH10_4_0, gOv000_ScriptName_CH10_5_0, gOv000_ScriptName_CH10_6_0,
            gOv000_ScriptName_CH10_6_1, gOv000_ScriptName_CH10_6_2, gOv000_ScriptName_CH10_6_3,
            gOv000_ScriptName_CH10_6_4, gOv000_ScriptName_CH10_7_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH11_1_0, gOv000_ScriptName_CH11_1_1, gOv000_ScriptName_CH11_1_2,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH12_1_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH13_1_0, gOv000_ScriptName_CH13_2_0, gOv000_ScriptName_CH13_3_0,
            gOv000_ScriptName_CH13_4_0, gOv000_ScriptName_CH13_5_0, gOv000_ScriptName_CH13_5_1,
            gOv000_ScriptName_CH13_5_2, gOv000_ScriptName_CH13_5_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH14_1_0, gOv000_ScriptName_CH14_2_0, gOv000_ScriptName_CH14_3_0,
            gOv000_ScriptName_CH14_3_1, gOv000_ScriptName_CH14_4_0, gOv000_ScriptName_CH14_5_0,
            gOv000_ScriptName_CH14_5_1, gOv000_ScriptName_CH14_5_2, gOv000_ScriptName_CH14_5_3,
            gOv000_ScriptName_CH14_5_4, gOv000_ScriptName_CH14_6_0, gOv000_ScriptName_CH14_6_1,
            gOv000_ScriptName_CH14_6_2, gOv000_ScriptName_CH14_6_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH15_1_0, gOv000_ScriptName_CH15_1_1, gOv000_ScriptName_CH15_1_2,
            gOv000_ScriptName_CH15_1_3, gOv000_ScriptName_CH15_2_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH16_1_0, gOv000_ScriptName_CH16_1_1, gOv000_ScriptName_CH16_1_2,
            gOv000_ScriptName_CH16_1_3, gOv000_ScriptName_CH16_1_4, gOv000_ScriptName_CH16_2_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH17_1_0, gOv000_ScriptName_CH17_2_0, gOv000_ScriptName_CH17_3_0,
            gOv000_ScriptName_CH17_3_1, gOv000_ScriptName_CH17_3_2, gOv000_ScriptName_CH17_3_3,
            gOv000_ScriptName_CH17_4_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH18_1_0, gOv000_ScriptName_CH18_1_1, gOv000_ScriptName_CH18_1_2,
            gOv000_ScriptName_CH18_1_3, gOv000_ScriptName_CH18_1_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH19_1_0, gOv000_ScriptName_CH19_2_0, gOv000_ScriptName_CH19_3_0,
            gOv000_ScriptName_CH19_3_1, gOv000_ScriptName_CH19_3_2, gOv000_ScriptName_CH19_3_3,
            gOv000_ScriptName_CH19_3_4, gOv000_ScriptName_CH19_3_5, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH20_1_0, gOv000_ScriptName_CH20_1_1, gOv000_ScriptName_CH20_1_5,
            gOv000_ScriptName_CH20_1_2, gOv000_ScriptName_CH20_1_3, gOv000_ScriptName_CH20_1_4,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH21_1_0, gOv000_ScriptName_CH21_2_0, gOv000_ScriptName_CH21_2_1,
            gOv000_ScriptName_CH21_2_2, gOv000_ScriptName_CH21_2_3, gOv000_ScriptName_CH21_2_4,
            gOv000_ScriptName_CH21_3_0, gOv000_ScriptName_CH21_3_1, gOv000_ScriptName_CH21_3_2,
            gOv000_ScriptName_CH21_3_3, gOv000_ScriptName_CH21_3_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH22_1_0, gOv000_ScriptName_CH22_1_1, gOv000_ScriptName_CH22_1_2,
            gOv000_ScriptName_CH22_1_3, gOv000_ScriptName_CH22_1_4, gOv000_ScriptName_CH22_2_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH23_1_0, gOv000_ScriptName_CH23_2_0, gOv000_ScriptName_CH23_3_0,
            gOv000_ScriptName_CH23_4_0, gOv000_ScriptName_CH23_5_0, gOv000_ScriptName_CH23_5_1,
            gOv000_ScriptName_CH23_5_2, gOv000_ScriptName_CH23_5_3, gOv000_ScriptName_CH23_5_4,
            gOv000_ScriptName_CH23_6_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH24_1_0, gOv000_ScriptName_CH24_2_0, gOv000_ScriptName_CH24_3_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH25_1_0, gOv000_ScriptName_CH25_1_1, gOv000_ScriptName_CH25_1_2,
            gOv000_ScriptName_CH25_1_3, gOv000_ScriptName_CH25_2_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH26_1_0, gOv000_ScriptName_CH26_2_0, gOv000_ScriptName_CH26_3_0,
            gOv000_ScriptName_CH26_4_0, gOv000_ScriptName_CH26_4_1, gOv000_ScriptName_CH26_4_2,
            gOv000_ScriptName_CH26_4_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH27_1_0, gOv000_ScriptName_CH27_2_0, gOv000_ScriptName_CH27_3_0,
            gOv000_ScriptName_CH27_4_0, gOv000_ScriptName_CH27_4_1, gOv000_ScriptName_CH27_4_2,
            gOv000_ScriptName_CH27_4_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH28_1_0, gOv000_ScriptName_CH28_2_0, gOv000_ScriptName_CH28_3_0,
            gOv000_ScriptName_CH28_4_0, gOv000_ScriptName_CH28_5_0, gOv000_ScriptName_CH28_6_0,
            gOv000_ScriptName_CH28_7_0, gOv000_ScriptName_CH28_8_0, gOv000_ScriptName_CH28_8_1,
            gOv000_ScriptName_CH28_8_2, gOv000_ScriptName_CH28_8_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH29_1_0, gOv000_ScriptName_CH29_2_0, gOv000_ScriptName_CH29_3_0,
            gOv000_ScriptName_CH29_4_0, gOv000_ScriptName_CH29_5_0, gOv000_ScriptName_CH29_5_1,
            gOv000_ScriptName_CH29_5_2, gOv000_ScriptName_CH29_5_3, gOv000_ScriptName_CH29_6_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH30_1_0, gOv000_ScriptName_CH30_2_0, gOv000_ScriptName_CH30_3_0,
            gOv000_ScriptName_CH30_4_0, gOv000_ScriptName_CH30_4_1, gOv000_ScriptName_CH30_4_2,
            gOv000_ScriptName_CH30_4_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH31_1_0, gOv000_ScriptName_CH31_2_0, gOv000_ScriptName_CH31_3_0,
            gOv000_ScriptName_CH31_4_0, gOv000_ScriptName_CH31_5_0, gOv000_ScriptName_CH31_6_0,
            gOv000_ScriptName_CH31_6_1, gOv000_ScriptName_CH31_6_2, gOv000_ScriptName_CH31_6_3,
            gOv000_ScriptName_CH31_6_4, gOv000_ScriptName_CH31_6_5, gOv000_ScriptName_CH31_6_6,
            gOv000_ScriptName_CH31_7_0, gOv000_ScriptName_CH31_7_1, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH32_1_0, gOv000_ScriptName_CH32_2_0, gOv000_ScriptName_CH32_2_1,
            gOv000_ScriptName_CH32_2_2, gOv000_ScriptName_CH32_2_3, gOv000_ScriptName_CH32_2_4,
            gOv000_ScriptName_CH32_3_0, gOv000_ScriptName_CH32_3_1, gOv000_ScriptName_CH32_3_2,
            gOv000_ScriptName_CH32_3_3, gOv000_ScriptName_CH32_3_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH33_1_0, gOv000_ScriptName_CH33_2_0, gOv000_ScriptName_CH33_2_1,
            gOv000_ScriptName_CH33_2_2, gOv000_ScriptName_CH33_2_3, gOv000_ScriptName_CH33_2_4,
            gOv000_ScriptName_CH33_2_5, gOv000_ScriptName_CH33_3_0, gOv000_ScriptName_CH33_3_1,
            gOv000_ScriptName_CH33_3_2, gOv000_ScriptName_CH33_3_3, gOv000_ScriptName_CH33_3_4,
            gOv000_ScriptName_CH33_4_0, gOv000_ScriptName_CH33_4_1, gOv000_ScriptName_CH33_4_2,
            gOv000_ScriptName_CH33_4_3, gOv000_ScriptName_CH33_4_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH34_1_0, gOv000_ScriptName_CH34_1_1, gOv000_ScriptName_CH34_2_0,
            gOv000_ScriptName_CH34_3_0, gOv000_ScriptName_CH34_3_1, gOv000_ScriptName_CH34_3_2,
            gOv000_ScriptName_CH34_3_3, gOv000_ScriptName_CH34_3_4, gOv000_ScriptName_CH34_4_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH35_1_0, gOv000_ScriptName_CH35_2_0, gOv000_ScriptName_CH35_3_0,
            gOv000_ScriptName_CH35_3_1, gOv000_ScriptName_CH35_3_2, gOv000_ScriptName_CH35_3_3,
            gOv000_ScriptName_CH35_3_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH36_1_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH37_1_0, gOv000_ScriptName_CH37_1_1, gOv000_ScriptName_CH37_1_2,
            gOv000_ScriptName_CH37_1_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH38_1_0, gOv000_ScriptName_CH38_1_1, gOv000_ScriptName_CH38_1_2,
            gOv000_ScriptName_CH38_1_3, gOv000_ScriptName_CH38_1_4, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH39_1_0, gOv000_ScriptName_CH39_2_0, gOv000_ScriptName_CH39_3_0,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH40_1_0, gOv000_ScriptName_CH40_2_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH41_1_0, gOv000_ScriptName_CH41_2_0, gOv000_ScriptName_CH41_3_0,
            gOv000_ScriptName_CH41_4_0, gOv000_ScriptName_CH41_5_0, gOv000_ScriptName_CH41_6_0,
            gOv000_ScriptName_CH41_7_0, gOv000_ScriptName_CH41_7_1, gOv000_ScriptName_CH41_7_2,
            gOv000_ScriptName_CH41_7_3, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH42_1_0, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH43_1_0, gOv000_ScriptName_CH43_2_0, gOv000_ScriptName_CH43_3_0,
            gOv000_ScriptName_CH43_3_1, gOv000_ScriptName_CH43_3_2, gOv000_ScriptName_CH43_3_3,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_CH44_1_0, gOv000_ScriptName_CH44_1_1, gOv000_ScriptName_CH44_1_2,
            gOv000_ScriptName_CH44_1_3, gOv000_ScriptName_CH44_1_4, gOv000_ScriptName_CH44_1_5,
            gOv000_ScriptName_CH44_2_0, gOv000_ScriptName_CH44_3_0, gOv000_ScriptName_CH44_3_1,
            gOv000_ScriptName_CH44_3_2, gOv000_ScriptName_CH44_3_3, gOv000_ScriptName_CH44_3_4,
            gOv000_ScriptName_CH44_4_0, gOv000_ScriptName_Empty,
        },
        /* Duelists */
        {
            gOv000_ScriptName_U01_S4501_BEBTL, gOv000_ScriptName_U01_S4501_WIN,
            gOv000_ScriptName_U01_S4501_LOSE, gOv000_ScriptName_U01_S4501_DRAW,
            gOv000_ScriptName_U01_S0000_TOROKU, gOv000_ScriptName_U01_S0000_PLZRECIP,
            gOv000_ScriptName_U01_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U02_S0101_BEBTL, gOv000_ScriptName_U02_S0101_WIN,
            gOv000_ScriptName_U02_S0101_LOSE, gOv000_ScriptName_U02_S0101_DRAW,
            gOv000_ScriptName_U02_S0701_BEBTL, gOv000_ScriptName_U02_S0701_WIN,
            gOv000_ScriptName_U02_S0701_LOSE, gOv000_ScriptName_U02_S0701_DRAW,
            gOv000_ScriptName_U02_S1801_BEBTL, gOv000_ScriptName_U02_S1801_WIN,
            gOv000_ScriptName_U02_S1801_LOSE, gOv000_ScriptName_U02_S1801_DRAW,
            gOv000_ScriptName_U02_S2502_BEBTL, gOv000_ScriptName_U02_S2502_WIN,
            gOv000_ScriptName_U02_S2502_LOSE, gOv000_ScriptName_U02_S2502_DRAW,
            gOv000_ScriptName_U02_S3302_BEBTL, gOv000_ScriptName_U02_S3302_WIN,
            gOv000_ScriptName_U02_S3302_LOSE, gOv000_ScriptName_U02_S3302_DRAW,
            gOv000_ScriptName_U02_S3902_NOBTL, gOv000_ScriptName_U02_S4401_BEBTL,
            gOv000_ScriptName_U02_S4401_WIN, gOv000_ScriptName_U02_S4401_LOSE,
            gOv000_ScriptName_U02_S4401_DRAW, gOv000_ScriptName_U02_S0000_TOROKU,
            gOv000_ScriptName_U02_S0000_PLZRECIP, gOv000_ScriptName_U02_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U03_S0101_NOBTL, gOv000_ScriptName_U03_S1201_NOBTL,
            gOv000_ScriptName_U03_S1601_BEBTL, gOv000_ScriptName_U03_S1601_WIN,
            gOv000_ScriptName_U03_S1601_LOSE, gOv000_ScriptName_U03_S1601_DRAW,
            gOv000_ScriptName_U03_S2502_BEBTL, gOv000_ScriptName_U03_S2502_WIN,
            gOv000_ScriptName_U03_S2502_LOSE, gOv000_ScriptName_U03_S2502_DRAW,
            gOv000_ScriptName_U03_S4501_BEBTL, gOv000_ScriptName_U03_S4501_WIN,
            gOv000_ScriptName_U03_S4501_LOSE, gOv000_ScriptName_U03_S4501_DRAW,
            gOv000_ScriptName_U03_S0000_TOROKU, gOv000_ScriptName_U03_S0000_PLZRECIP,
            gOv000_ScriptName_U03_S0000_PLZCARD, gOv000_ScriptName_U03_S0000_GETCLOTH,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U04_S0701_BEBTL, gOv000_ScriptName_U04_S0701_WIN,
            gOv000_ScriptName_U04_S0701_LOSE, gOv000_ScriptName_U04_S0701_DRAW,
            gOv000_ScriptName_U04_S2503_NOBTL, gOv000_ScriptName_U04_S3101_BEBTL,
            gOv000_ScriptName_U04_S3101_WIN, gOv000_ScriptName_U04_S3101_LOSE,
            gOv000_ScriptName_U04_S3101_DRAW, gOv000_ScriptName_U04_S3401_BEBTL,
            gOv000_ScriptName_U04_S3401_WIN, gOv000_ScriptName_U04_S3401_LOSE,
            gOv000_ScriptName_U04_S3401_DRAW, gOv000_ScriptName_U04_S4001_NOBTL,
            gOv000_ScriptName_U04_S4501_BEBTL, gOv000_ScriptName_U04_S4501_WIN,
            gOv000_ScriptName_U04_S4501_LOSE, gOv000_ScriptName_U04_S4501_DRAW,
            gOv000_ScriptName_U04_S0000_TOROKU, gOv000_ScriptName_U04_S0000_PLZRECIP,
            gOv000_ScriptName_U04_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U05_S3401_BEBTL, gOv000_ScriptName_U05_S3401_WIN,
            gOv000_ScriptName_U05_S3401_LOSE, gOv000_ScriptName_U05_S3401_DRAW,
            gOv000_ScriptName_U05_S4001_BEBTL, gOv000_ScriptName_U05_S4001_WIN,
            gOv000_ScriptName_U05_S4001_LOSE, gOv000_ScriptName_U05_S4001_DRAW,
            gOv000_ScriptName_U05_S4501_BEBTL, gOv000_ScriptName_U05_S4501_WIN,
            gOv000_ScriptName_U05_S4501_LOSE, gOv000_ScriptName_U05_S4501_DRAW,
            gOv000_ScriptName_U05_S0000_TOROKU, gOv000_ScriptName_U05_S0000_PLZRECIP,
            gOv000_ScriptName_U05_S0000_PLZCARD, gOv000_ScriptName_U05_S0000_GETBCLOTH,
            gOv000_ScriptName_U05_S0000_GETNCLOTH, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U06_S2201_BEBTL, gOv000_ScriptName_U06_S2201_WIN,
            gOv000_ScriptName_U06_S2201_LOSE, gOv000_ScriptName_U06_S2201_DRAW,
            gOv000_ScriptName_U06_S2704_BEBTL, gOv000_ScriptName_U06_S2704_WIN,
            gOv000_ScriptName_U06_S2704_LOSE, gOv000_ScriptName_U06_S2704_DRAW,
            gOv000_ScriptName_U06_S4001_BEBTL, gOv000_ScriptName_U06_S4001_WIN,
            gOv000_ScriptName_U06_S4001_LOSE, gOv000_ScriptName_U06_S4001_DRAW,
            gOv000_ScriptName_U06_S4501_BEBTL, gOv000_ScriptName_U06_S4501_WIN,
            gOv000_ScriptName_U06_S4501_LOSE, gOv000_ScriptName_U06_S4501_DRAW,
            gOv000_ScriptName_U06_S0000_TOROKU, gOv000_ScriptName_U06_S0000_PLZRECIP,
            gOv000_ScriptName_U06_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U08_S0101_NOBTL, gOv000_ScriptName_U08_S0504_BEBTL,
            gOv000_ScriptName_U08_S0504_WIN, gOv000_ScriptName_U08_S0504_LOSE,
            gOv000_ScriptName_U08_S0504_DRAW, gOv000_ScriptName_U08_S1304_BEBTL,
            gOv000_ScriptName_U08_S1304_WIN, gOv000_ScriptName_U08_S1304_LOSE,
            gOv000_ScriptName_U08_S1304_DRAW, gOv000_ScriptName_U08_S2403_BEBTL,
            gOv000_ScriptName_U08_S2403_WIN, gOv000_ScriptName_U08_S2403_LOSE,
            gOv000_ScriptName_U08_S2403_DRAW, gOv000_ScriptName_U08_S3401_BEBTL,
            gOv000_ScriptName_U08_S3401_WIN, gOv000_ScriptName_U08_S3401_LOSE,
            gOv000_ScriptName_U08_S3401_DRAW, gOv000_ScriptName_U08_S4002_BEBTL,
            gOv000_ScriptName_U08_S4002_WIN, gOv000_ScriptName_U08_S4002_LOSE,
            gOv000_ScriptName_U08_S4002_DRAW, gOv000_ScriptName_U08_S4501_BEBTL,
            gOv000_ScriptName_U08_S4501_WIN, gOv000_ScriptName_U08_S4501_LOSE,
            gOv000_ScriptName_U08_S4501_DRAW, gOv000_ScriptName_U08_S0000_FASTINP,
            gOv000_ScriptName_U08_S0000_TOROKU, gOv000_ScriptName_U08_S0000_PLZRECIP,
            gOv000_ScriptName_U08_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U09_S0000_FASTINP, gOv000_ScriptName_U09_S0101_NOBTL,
            gOv000_ScriptName_U09_S0504_BEBTL, gOv000_ScriptName_U09_S0504_WIN,
            gOv000_ScriptName_U09_S0504_LOSE, gOv000_ScriptName_U09_S0504_DRAW,
            gOv000_ScriptName_U09_S1304_BEBTL, gOv000_ScriptName_U09_S1304_WIN,
            gOv000_ScriptName_U09_S1304_LOSE, gOv000_ScriptName_U09_S1304_DRAW,
            gOv000_ScriptName_U09_S2403_BEBTL, gOv000_ScriptName_U09_S2403_WIN,
            gOv000_ScriptName_U09_S2403_LOSE, gOv000_ScriptName_U09_S2403_DRAW,
            gOv000_ScriptName_U09_S3401_BEBTL, gOv000_ScriptName_U09_S3401_WIN,
            gOv000_ScriptName_U09_S3401_LOSE, gOv000_ScriptName_U09_S3401_DRAW,
            gOv000_ScriptName_U09_S4002_BEBTL, gOv000_ScriptName_U09_S4002_WIN,
            gOv000_ScriptName_U09_S4002_LOSE, gOv000_ScriptName_U09_S4002_DRAW,
            gOv000_ScriptName_U09_S4501_BEBTL, gOv000_ScriptName_U09_S4501_WIN,
            gOv000_ScriptName_U09_S4501_LOSE, gOv000_ScriptName_U09_S4501_DRAW,
            gOv000_ScriptName_U09_S0000_TOROKU, gOv000_ScriptName_U09_S0000_PLZRECIP,
            gOv000_ScriptName_U09_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U12_S0000_FASTINP, gOv000_ScriptName_U12_S1201_NOBTL,
            gOv000_ScriptName_U12_S1704_BEBTL, gOv000_ScriptName_U12_S1704_WIN,
            gOv000_ScriptName_U12_S1704_LOSE, gOv000_ScriptName_U12_S1704_DRAW,
            gOv000_ScriptName_U12_S2403_BEBTL, gOv000_ScriptName_U12_S2403_WIN,
            gOv000_ScriptName_U12_S2403_LOSE, gOv000_ScriptName_U12_S2403_DRAW,
            gOv000_ScriptName_U12_S3401_BEBTL, gOv000_ScriptName_U12_S3401_WIN,
            gOv000_ScriptName_U12_S3401_LOSE, gOv000_ScriptName_U12_S3401_DRAW,
            gOv000_ScriptName_U12_S4002_BEBTL, gOv000_ScriptName_U12_S4002_WIN,
            gOv000_ScriptName_U12_S4002_LOSE, gOv000_ScriptName_U12_S4002_DRAW,
            gOv000_ScriptName_U12_S4501_BEBTL, gOv000_ScriptName_U12_S4501_WIN,
            gOv000_ScriptName_U12_S4501_LOSE, gOv000_ScriptName_U12_S4501_DRAW,
            gOv000_ScriptName_U12_S0000_TOROKU, gOv000_ScriptName_U12_S0000_PLZRECIP,
            gOv000_ScriptName_U12_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U13_S0000_FASTINP, gOv000_ScriptName_U13_S0101_BEBTL,
            gOv000_ScriptName_U13_S0101_WIN, gOv000_ScriptName_U13_S0101_LOSE,
            gOv000_ScriptName_U13_S0101_DRAW, gOv000_ScriptName_U13_S0402_BEBTL,
            gOv000_ScriptName_U13_S0402_WIN, gOv000_ScriptName_U13_S0402_LOSE,
            gOv000_ScriptName_U13_S0402_DRAW, gOv000_ScriptName_U13_S0000_TOROKU,
            gOv000_ScriptName_U13_S0000_PLZRECIP, gOv000_ScriptName_U13_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U14_S0000_FASTINP, gOv000_ScriptName_U14_S0101_BEBTL,
            gOv000_ScriptName_U14_S0101_WIN, gOv000_ScriptName_U14_S0101_LOSE,
            gOv000_ScriptName_U14_S0101_DRAW, gOv000_ScriptName_U14_S0402_BEBTL,
            gOv000_ScriptName_U14_S0402_WIN, gOv000_ScriptName_U14_S0402_LOSE,
            gOv000_ScriptName_U14_S0402_DRAW, gOv000_ScriptName_U14_S0000_TOROKU,
            gOv000_ScriptName_U14_S0000_PLZRECIP, gOv000_ScriptName_U14_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U15_S0000_FASTINP, gOv000_ScriptName_U15_S1704_BEBTL,
            gOv000_ScriptName_U15_S1704_WIN, gOv000_ScriptName_U15_S1704_LOSE,
            gOv000_ScriptName_U15_S1704_DRAW, gOv000_ScriptName_U15_S2001_BEBTL,
            gOv000_ScriptName_U15_S2001_WIN, gOv000_ScriptName_U15_S2001_LOSE,
            gOv000_ScriptName_U15_S2001_DRAW, gOv000_ScriptName_U15_S3401_BEBTL,
            gOv000_ScriptName_U15_S3401_WIN, gOv000_ScriptName_U15_S3401_LOSE,
            gOv000_ScriptName_U15_S3401_DRAW, gOv000_ScriptName_U15_S4002_BEBTL,
            gOv000_ScriptName_U15_S4002_WIN, gOv000_ScriptName_U15_S4002_LOSE,
            gOv000_ScriptName_U15_S4002_DRAW, gOv000_ScriptName_U15_S4501_BEBTL,
            gOv000_ScriptName_U15_S4501_WIN, gOv000_ScriptName_U15_S4501_LOSE,
            gOv000_ScriptName_U15_S4501_DRAW, gOv000_ScriptName_U15_S0000_TOROKU,
            gOv000_ScriptName_U15_S0000_PLZRECIP, gOv000_ScriptName_U15_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U17_S4002_NOBTL, gOv000_ScriptName_U17_S4105_NOBTL,
            gOv000_ScriptName_U17_S4501_BEBTL, gOv000_ScriptName_U17_S4501_WIN,
            gOv000_ScriptName_U17_S4501_LOSE, gOv000_ScriptName_U17_S4501_DRAW,
            gOv000_ScriptName_U17_S0000_TOROKU, gOv000_ScriptName_U17_S0000_PLZRECIP,
            gOv000_ScriptName_U17_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U19_S3901_BEBTL, gOv000_ScriptName_U19_S3901_WIN,
            gOv000_ScriptName_U19_S3901_LOSE, gOv000_ScriptName_U19_S3901_DRAW,
            gOv000_ScriptName_U19_S4002_BEBTL, gOv000_ScriptName_U19_S4002_WIN,
            gOv000_ScriptName_U19_S4002_LOSE, gOv000_ScriptName_U19_S4002_DRAW,
            gOv000_ScriptName_U19_S4501_BEBTL, gOv000_ScriptName_U19_S4501_WIN,
            gOv000_ScriptName_U19_S4501_LOSE, gOv000_ScriptName_U19_S4501_DRAW,
            gOv000_ScriptName_U19_S0000_TOROKU, gOv000_ScriptName_U19_S0000_PLZRECIP,
            gOv000_ScriptName_U19_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U25_S0101_NOBTL, gOv000_ScriptName_U25_S2102_BEBTL,
            gOv000_ScriptName_U25_S2102_WIN, gOv000_ScriptName_U25_S2102_LOSE,
            gOv000_ScriptName_U25_S2102_DRAW, gOv000_ScriptName_U25_S2401_BEBTL,
            gOv000_ScriptName_U25_S2401_WIN, gOv000_ScriptName_U25_S2401_LOSE,
            gOv000_ScriptName_U25_S2401_DRAW, gOv000_ScriptName_U25_S3107_BEBTL,
            gOv000_ScriptName_U25_S3107_WIN, gOv000_ScriptName_U25_S3107_LOSE,
            gOv000_ScriptName_U25_S3107_DRAW, gOv000_ScriptName_U25_S3401_BEBTL,
            gOv000_ScriptName_U25_S3401_WIN, gOv000_ScriptName_U25_S3401_LOSE,
            gOv000_ScriptName_U25_S3401_DRAW, gOv000_ScriptName_U25_S0000_TOROKU,
            gOv000_ScriptName_U25_S0000_PLZRECIP, gOv000_ScriptName_U25_S0000_PLZCARD,
            gOv000_ScriptName_U25_S0000_GETCLOTH, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U27_S0000_FASTINP, gOv000_ScriptName_U27_S0101_NOBTL,
            gOv000_ScriptName_U27_S0701_BEBTL, gOv000_ScriptName_U27_S0701_WIN,
            gOv000_ScriptName_U27_S0701_LOSE, gOv000_ScriptName_U27_S0701_DRAW,
            gOv000_ScriptName_U27_S2401_BEBTL, gOv000_ScriptName_U27_S2401_WIN,
            gOv000_ScriptName_U27_S2401_LOSE, gOv000_ScriptName_U27_S2401_DRAW,
            gOv000_ScriptName_U27_S4501_BEBTL, gOv000_ScriptName_U27_S4501_WIN,
            gOv000_ScriptName_U27_S4501_LOSE, gOv000_ScriptName_U27_S4501_DRAW,
            gOv000_ScriptName_U27_S0000_TOROKU, gOv000_ScriptName_U27_S0000_PLZRECIP,
            gOv000_ScriptName_U27_S0000_PLZCARD, gOv000_ScriptName_U27_S0000_GETCLOTH,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U28_S0000_FASTINP, gOv000_ScriptName_U28_S0101_NOBTL,
            gOv000_ScriptName_U28_S0701_NOBTL, gOv000_ScriptName_U28_S2401_BEBTL,
            gOv000_ScriptName_U28_S2401_WIN, gOv000_ScriptName_U28_S2401_LOSE,
            gOv000_ScriptName_U28_S2401_DRAW, gOv000_ScriptName_U28_S4501_BEBTL,
            gOv000_ScriptName_U28_S4501_WIN, gOv000_ScriptName_U28_S4501_LOSE,
            gOv000_ScriptName_U28_S4501_DRAW, gOv000_ScriptName_U28_S0000_TOROKU,
            gOv000_ScriptName_U28_S0000_PLZRECIP, gOv000_ScriptName_U28_S0000_PLZCARD,
            gOv000_ScriptName_U28_S0000_GETCLOTH, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U30_S0101_ASK, gOv000_ScriptName_U30_S0102_NOBTL,
            gOv000_ScriptName_U30_S0103_NOBTL, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U31_S0000_FASTINP, gOv000_ScriptName_U31_S0101_NOBTL,
            gOv000_ScriptName_U31_S0102_NOBTL, gOv000_ScriptName_U31_S0103_NOBTL,
            gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U37_S4002_BEBTL, gOv000_ScriptName_U37_S4002_WIN,
            gOv000_ScriptName_U37_S4002_LOSE, gOv000_ScriptName_U37_S4002_DRAW,
            gOv000_ScriptName_U37_S4501_BEBTL, gOv000_ScriptName_U37_S4501_WIN,
            gOv000_ScriptName_U37_S4501_LOSE, gOv000_ScriptName_U37_S4501_DRAW,
            gOv000_ScriptName_U37_S0000_TOROKU, gOv000_ScriptName_U37_S0000_PLZRECIP,
            gOv000_ScriptName_U37_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U38_S4002_BEBTL, gOv000_ScriptName_U38_S4002_WIN,
            gOv000_ScriptName_U38_S4002_LOSE, gOv000_ScriptName_U38_S4002_DRAW,
            gOv000_ScriptName_U38_S4501_BEBTL, gOv000_ScriptName_U38_S4501_WIN,
            gOv000_ScriptName_U38_S4501_LOSE, gOv000_ScriptName_U38_S4501_DRAW,
            gOv000_ScriptName_U38_S0000_TOROKU, gOv000_ScriptName_U38_S0000_PLZRECIP,
            gOv000_ScriptName_U38_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U41_S0000_FASTINP, gOv000_ScriptName_U41_S2401_BEBTL,
            gOv000_ScriptName_U41_S2401_WIN, gOv000_ScriptName_U41_S2401_LOSE,
            gOv000_ScriptName_U41_S2401_DRAW, gOv000_ScriptName_U41_S0000_TOROKU,
            gOv000_ScriptName_U41_S0000_PLZRECIP, gOv000_ScriptName_U41_S0000_PLZCARD,
            gOv000_ScriptName_U41_S0000_GETSPDUEL, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U45_S1101_BEBTL, gOv000_ScriptName_U45_S1101_WIN,
            gOv000_ScriptName_U45_S1101_LOSE, gOv000_ScriptName_U45_S1101_DRAW,
            gOv000_ScriptName_U45_S0000_TOROKU, gOv000_ScriptName_U45_S0000_PLZRECIP,
            gOv000_ScriptName_U45_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U47_S0000_FASTINP, gOv000_ScriptName_U47_S0703_BEBTL,
            gOv000_ScriptName_U47_S0703_WIN, gOv000_ScriptName_U47_S0703_LOSE,
            gOv000_ScriptName_U47_S0703_DRAW, gOv000_ScriptName_U47_S2401_BEBTL,
            gOv000_ScriptName_U47_S2401_WIN, gOv000_ScriptName_U47_S2401_LOSE,
            gOv000_ScriptName_U47_S2401_DRAW, gOv000_ScriptName_U47_S3401_BEBTL,
            gOv000_ScriptName_U47_S3401_WIN, gOv000_ScriptName_U47_S3401_LOSE,
            gOv000_ScriptName_U47_S3401_DRAW, gOv000_ScriptName_U47_S4001_BEBTL,
            gOv000_ScriptName_U47_S4001_WIN, gOv000_ScriptName_U47_S4001_LOSE,
            gOv000_ScriptName_U47_S4001_DRAW, gOv000_ScriptName_U47_S0000_PLZCARD,
            gOv000_ScriptName_U47_S0000_PLZCARD2, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U48_S2401_BEBTL, gOv000_ScriptName_U48_S2401_WIN,
            gOv000_ScriptName_U48_S2401_LOSE, gOv000_ScriptName_U48_S2401_DRAW,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U49_S0000_FASTINP, gOv000_ScriptName_U49_S2401_BEBTL,
            gOv000_ScriptName_U49_S2401_WIN, gOv000_ScriptName_U49_S2401_LOSE,
            gOv000_ScriptName_U49_S2401_DRAW, gOv000_ScriptName_U49_S0000_GETCLOTH,
            gOv000_ScriptName_U49_S0000_GETSPDUEL, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U53_S4501_BEBTL, gOv000_ScriptName_U53_S4501_WIN,
            gOv000_ScriptName_U53_S4501_LOSE, gOv000_ScriptName_U53_S4501_DRAW,
            gOv000_ScriptName_U53_S0000_GETSPDUEL, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U54_S4501_BEBTL, gOv000_ScriptName_U54_S4501_WIN,
            gOv000_ScriptName_U54_S4501_LOSE, gOv000_ScriptName_U54_S4501_DRAW,
            gOv000_ScriptName_U54_S0000_TOROKU, gOv000_ScriptName_U54_S0000_PLZRECIP,
            gOv000_ScriptName_U54_S0000_PLZCARD, gOv000_ScriptName_U54_S0000_GETSPDUEL,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U55_S4501_BEBTL, gOv000_ScriptName_U55_S4501_WIN,
            gOv000_ScriptName_U55_S4501_LOSE, gOv000_ScriptName_U55_S4501_DRAW,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U56_S4501_BEBTL, gOv000_ScriptName_U56_S4501_WIN,
            gOv000_ScriptName_U56_S4501_LOSE, gOv000_ScriptName_U56_S4501_DRAW,
            gOv000_ScriptName_U56_S0000_GETSPDUEL, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U57_S4501_BEBTL, gOv000_ScriptName_U57_S4501_WIN,
            gOv000_ScriptName_U57_S4501_LOSE, gOv000_ScriptName_U57_S4501_DRAW,
            gOv000_ScriptName_U57_S0000_GETCLOTH, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U59_S4501_BEBTL, gOv000_ScriptName_U59_S4501_WIN,
            gOv000_ScriptName_U59_S4501_LOSE, gOv000_ScriptName_U59_S4501_DRAW,
            gOv000_ScriptName_U59_S0000_TOROKU, gOv000_ScriptName_U59_S0000_PLZRECIP,
            gOv000_ScriptName_U59_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U62_S4501_BEBTL, gOv000_ScriptName_U62_S4501_WIN,
            gOv000_ScriptName_U62_S4501_LOSE, gOv000_ScriptName_U62_S4501_DRAW,
            gOv000_ScriptName_U62_S0000_TOROKU, gOv000_ScriptName_U62_S0000_PLZRECIP,
            gOv000_ScriptName_U62_S0000_PLZCARD, gOv000_ScriptName_U62_S0000_GETCLOTH,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U63_S4501_BEBTL, gOv000_ScriptName_U63_S4501_WIN,
            gOv000_ScriptName_U63_S4501_LOSE, gOv000_ScriptName_U63_S4501_DRAW,
            gOv000_ScriptName_U63_S0000_GETCLOTH, gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U65_S0101_NOBTL, gOv000_ScriptName_U65_S0407_BEBTL,
            gOv000_ScriptName_U65_S0407_WIN, gOv000_ScriptName_U65_S0407_LOSE,
            gOv000_ScriptName_U65_S0407_DRAW, gOv000_ScriptName_U65_S0503_BEBTL,
            gOv000_ScriptName_U65_S0503_WIN, gOv000_ScriptName_U65_S0503_LOSE,
            gOv000_ScriptName_U65_S0503_DRAW, gOv000_ScriptName_U65_S0901_BEBTL,
            gOv000_ScriptName_U65_S0901_WIN, gOv000_ScriptName_U65_S0901_LOSE,
            gOv000_ScriptName_U65_S0901_DRAW, gOv000_ScriptName_U65_S1602_BEBTL,
            gOv000_ScriptName_U65_S1602_WIN, gOv000_ScriptName_U65_S1602_LOSE,
            gOv000_ScriptName_U65_S1602_DRAW, gOv000_ScriptName_U65_S2401_BEBTL,
            gOv000_ScriptName_U65_S2401_WIN, gOv000_ScriptName_U65_S2401_LOSE,
            gOv000_ScriptName_U65_S2401_DRAW, gOv000_ScriptName_U65_S4002_BEBTL,
            gOv000_ScriptName_U65_S4002_WIN, gOv000_ScriptName_U65_S4002_LOSE,
            gOv000_ScriptName_U65_S4002_DRAW, gOv000_ScriptName_U65_S4501_BEBTL,
            gOv000_ScriptName_U65_S4501_WIN, gOv000_ScriptName_U65_S4501_LOSE,
            gOv000_ScriptName_U65_S4501_DRAW, gOv000_ScriptName_U65_S0000_TOROKU,
            gOv000_ScriptName_U65_S0000_PLZRECIP, gOv000_ScriptName_U65_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U66_S0101_NOBTL, gOv000_ScriptName_U66_S0408_BEBTL,
            gOv000_ScriptName_U66_S0408_WIN, gOv000_ScriptName_U66_S0408_LOSE,
            gOv000_ScriptName_U66_S0408_DRAW, gOv000_ScriptName_U66_S0503_BEBTL,
            gOv000_ScriptName_U66_S0503_WIN, gOv000_ScriptName_U66_S0503_LOSE,
            gOv000_ScriptName_U66_S0503_DRAW, gOv000_ScriptName_U66_S0901_BEBTL,
            gOv000_ScriptName_U66_S0901_WIN, gOv000_ScriptName_U66_S0901_LOSE,
            gOv000_ScriptName_U66_S0901_DRAW, gOv000_ScriptName_U66_S1602_BEBTL,
            gOv000_ScriptName_U66_S1602_WIN, gOv000_ScriptName_U66_S1602_LOSE,
            gOv000_ScriptName_U66_S1602_DRAW, gOv000_ScriptName_U66_S2401_BEBTL,
            gOv000_ScriptName_U66_S2401_WIN, gOv000_ScriptName_U66_S2401_LOSE,
            gOv000_ScriptName_U66_S2401_DRAW, gOv000_ScriptName_U66_S4002_BEBTL,
            gOv000_ScriptName_U66_S4002_WIN, gOv000_ScriptName_U66_S4002_LOSE,
            gOv000_ScriptName_U66_S4002_DRAW, gOv000_ScriptName_U66_S4501_BEBTL,
            gOv000_ScriptName_U66_S4501_WIN, gOv000_ScriptName_U66_S4501_LOSE,
            gOv000_ScriptName_U66_S4501_DRAW, gOv000_ScriptName_U66_S0000_TOROKU,
            gOv000_ScriptName_U66_S0000_PLZRECIP, gOv000_ScriptName_U66_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U67_S0000_FASTINP, gOv000_ScriptName_U67_S0101_NOBTL,
            gOv000_ScriptName_U67_S0301_BEBTL, gOv000_ScriptName_U67_S0301_WIN,
            gOv000_ScriptName_U67_S0301_LOSE, gOv000_ScriptName_U67_S0301_DRAW,
            gOv000_ScriptName_U67_S0701_BEBTL, gOv000_ScriptName_U67_S0701_WIN,
            gOv000_ScriptName_U67_S0701_LOSE, gOv000_ScriptName_U67_S0701_DRAW,
            gOv000_ScriptName_U67_S1801_BEBTL, gOv000_ScriptName_U67_S1801_WIN,
            gOv000_ScriptName_U67_S1801_LOSE, gOv000_ScriptName_U67_S1801_DRAW,
            gOv000_ScriptName_U67_S2403_BEBTL, gOv000_ScriptName_U67_S2403_WIN,
            gOv000_ScriptName_U67_S2403_LOSE, gOv000_ScriptName_U67_S2403_DRAW,
            gOv000_ScriptName_U67_S4002_BEBTL, gOv000_ScriptName_U67_S4002_WIN,
            gOv000_ScriptName_U67_S4002_LOSE, gOv000_ScriptName_U67_S4002_DRAW,
            gOv000_ScriptName_U67_S4501_BEBTL, gOv000_ScriptName_U67_S4501_WIN,
            gOv000_ScriptName_U67_S4501_LOSE, gOv000_ScriptName_U67_S4501_DRAW,
            gOv000_ScriptName_U67_S0000_TOROKU, gOv000_ScriptName_U67_S0000_PLZRECIP,
            gOv000_ScriptName_U67_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U68_S0000_FASTINP, gOv000_ScriptName_U68_S0101_NOBTL,
            gOv000_ScriptName_U68_S0301_BEBTL, gOv000_ScriptName_U68_S0301_WIN,
            gOv000_ScriptName_U68_S0301_LOSE, gOv000_ScriptName_U68_S0301_DRAW,
            gOv000_ScriptName_U68_S0701_BEBTL, gOv000_ScriptName_U68_S0701_WIN,
            gOv000_ScriptName_U68_S0701_LOSE, gOv000_ScriptName_U68_S0701_DRAW,
            gOv000_ScriptName_U68_S1801_BEBTL, gOv000_ScriptName_U68_S1801_WIN,
            gOv000_ScriptName_U68_S1801_LOSE, gOv000_ScriptName_U68_S1801_DRAW,
            gOv000_ScriptName_U68_S2403_BEBTL, gOv000_ScriptName_U68_S2403_WIN,
            gOv000_ScriptName_U68_S2403_LOSE, gOv000_ScriptName_U68_S2403_DRAW,
            gOv000_ScriptName_U68_S4002_BEBTL, gOv000_ScriptName_U68_S4002_WIN,
            gOv000_ScriptName_U68_S4002_LOSE, gOv000_ScriptName_U68_S4002_DRAW,
            gOv000_ScriptName_U68_S4501_BEBTL, gOv000_ScriptName_U68_S4501_WIN,
            gOv000_ScriptName_U68_S4501_LOSE, gOv000_ScriptName_U68_S4501_DRAW,
            gOv000_ScriptName_U68_S0000_TOROKU, gOv000_ScriptName_U68_S0000_PLZRECIP,
            gOv000_ScriptName_U68_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U69_S0000_FASTINP, gOv000_ScriptName_U69_S0101_BEBTL,
            gOv000_ScriptName_U69_S0101_WIN, gOv000_ScriptName_U69_S0101_LOSE,
            gOv000_ScriptName_U69_S0101_DRAW, gOv000_ScriptName_U69_S0302_BEBTL,
            gOv000_ScriptName_U69_S0302_WIN, gOv000_ScriptName_U69_S0302_LOSE,
            gOv000_ScriptName_U69_S0302_DRAW, gOv000_ScriptName_U69_S0701_BEBTL,
            gOv000_ScriptName_U69_S0701_WIN, gOv000_ScriptName_U69_S0701_LOSE,
            gOv000_ScriptName_U69_S0701_DRAW, gOv000_ScriptName_U69_S1801_BEBTL,
            gOv000_ScriptName_U69_S1801_WIN, gOv000_ScriptName_U69_S1801_LOSE,
            gOv000_ScriptName_U69_S1801_DRAW, gOv000_ScriptName_U69_S2403_BEBTL,
            gOv000_ScriptName_U69_S2403_WIN, gOv000_ScriptName_U69_S2403_LOSE,
            gOv000_ScriptName_U69_S2403_DRAW, gOv000_ScriptName_U69_S4002_BEBTL,
            gOv000_ScriptName_U69_S4002_WIN, gOv000_ScriptName_U69_S4002_LOSE,
            gOv000_ScriptName_U69_S4002_DRAW, gOv000_ScriptName_U69_S4501_BEBTL,
            gOv000_ScriptName_U69_S4501_WIN, gOv000_ScriptName_U69_S4501_LOSE,
            gOv000_ScriptName_U69_S4501_DRAW, gOv000_ScriptName_U69_S0000_TOROKU,
            gOv000_ScriptName_U69_S0000_PLZRECIP, gOv000_ScriptName_U69_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U70_S0000_FASTINP, gOv000_ScriptName_U70_S0101_BEBTL,
            gOv000_ScriptName_U70_S0101_WIN, gOv000_ScriptName_U70_S0101_LOSE,
            gOv000_ScriptName_U70_S0101_DRAW, gOv000_ScriptName_U70_S0302_BEBTL,
            gOv000_ScriptName_U70_S0302_WIN, gOv000_ScriptName_U70_S0302_LOSE,
            gOv000_ScriptName_U70_S0302_DRAW, gOv000_ScriptName_U70_S0701_BEBTL,
            gOv000_ScriptName_U70_S0701_WIN, gOv000_ScriptName_U70_S0701_LOSE,
            gOv000_ScriptName_U70_S0701_DRAW, gOv000_ScriptName_U70_S1801_BEBTL,
            gOv000_ScriptName_U70_S1801_WIN, gOv000_ScriptName_U70_S1801_LOSE,
            gOv000_ScriptName_U70_S1801_DRAW, gOv000_ScriptName_U70_S2403_BEBTL,
            gOv000_ScriptName_U70_S2403_WIN, gOv000_ScriptName_U70_S2403_LOSE,
            gOv000_ScriptName_U70_S2403_DRAW, gOv000_ScriptName_U70_S4002_BEBTL,
            gOv000_ScriptName_U70_S4002_WIN, gOv000_ScriptName_U70_S4002_LOSE,
            gOv000_ScriptName_U70_S4002_DRAW, gOv000_ScriptName_U70_S4501_BEBTL,
            gOv000_ScriptName_U70_S4501_WIN, gOv000_ScriptName_U70_S4501_LOSE,
            gOv000_ScriptName_U70_S4501_DRAW, gOv000_ScriptName_U70_S0000_TOROKU,
            gOv000_ScriptName_U70_S0000_PLZRECIP, gOv000_ScriptName_U70_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        { gOv000_ScriptName_Empty },
        {
            gOv000_ScriptName_U72_S0101_NOBTL, gOv000_ScriptName_U72_S1401_NOBTL,
            gOv000_ScriptName_U72_S2102_NOBTL, gOv000_ScriptName_U72_S4501_BEBTL,
            gOv000_ScriptName_U72_S4501_WIN, gOv000_ScriptName_U72_S4501_LOSE,
            gOv000_ScriptName_U72_S4501_DRAW, gOv000_ScriptName_U72_S0000_GETSPDUEL,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U73_S1101_BEBTL, gOv000_ScriptName_U73_S1101_WIN,
            gOv000_ScriptName_U73_S1101_LOSE, gOv000_ScriptName_U73_S1101_DRAW,
            gOv000_ScriptName_U73_S0000_TOROKU, gOv000_ScriptName_U73_S0000_PLZRECIP,
            gOv000_ScriptName_U73_S0000_PLZCARD, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U74_S0101_BEBTL, gOv000_ScriptName_U74_S0101_WIN,
            gOv000_ScriptName_U74_S0101_LOSE, gOv000_ScriptName_U74_S0101_DRAW,
            gOv000_ScriptName_U74_S0701_BEBTL, gOv000_ScriptName_U74_S0701_WIN,
            gOv000_ScriptName_U74_S0701_LOSE, gOv000_ScriptName_U74_S0701_DRAW,
            gOv000_ScriptName_U74_S1801_BEBTL, gOv000_ScriptName_U74_S1801_WIN,
            gOv000_ScriptName_U74_S1801_LOSE, gOv000_ScriptName_U74_S1801_DRAW,
            gOv000_ScriptName_U74_S2502_BEBTL, gOv000_ScriptName_U74_S2502_WIN,
            gOv000_ScriptName_U74_S2502_LOSE, gOv000_ScriptName_U74_S2502_DRAW,
            gOv000_ScriptName_U74_S3302_BEBTL, gOv000_ScriptName_U74_S3302_WIN,
            gOv000_ScriptName_U74_S3302_LOSE, gOv000_ScriptName_U74_S3302_DRAW,
            gOv000_ScriptName_U74_S3902_NOBTL, gOv000_ScriptName_U74_S4401_BEBTL,
            gOv000_ScriptName_U74_S4401_WIN, gOv000_ScriptName_U74_S4401_LOSE,
            gOv000_ScriptName_U74_S4401_DRAW, gOv000_ScriptName_U74_S0000_TOROKU,
            gOv000_ScriptName_U74_S0000_PLZRECIP, gOv000_ScriptName_U74_S0000_PLZCARD,
            gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U75_S3401_BEBTL, gOv000_ScriptName_U75_S3401_WIN,
            gOv000_ScriptName_U75_S3401_LOSE, gOv000_ScriptName_U75_S3401_DRAW,
            gOv000_ScriptName_U75_S4001_BEBTL, gOv000_ScriptName_U75_S4001_WIN,
            gOv000_ScriptName_U75_S4001_LOSE, gOv000_ScriptName_U75_S4001_DRAW,
            gOv000_ScriptName_U75_S4501_BEBTL, gOv000_ScriptName_U75_S4501_WIN,
            gOv000_ScriptName_U75_S4501_LOSE, gOv000_ScriptName_U75_S4501_DRAW,
            gOv000_ScriptName_U75_S0000_TOROKU, gOv000_ScriptName_U75_S0000_PLZRECIP,
            gOv000_ScriptName_U75_S0000_PLZCARD, gOv000_ScriptName_U75_S0000_GETBCLOTH,
            gOv000_ScriptName_U75_S0000_GETNCLOTH, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U76_S0101_BEBTL, gOv000_ScriptName_U76_S0101_WIN,
            gOv000_ScriptName_U76_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U77_S0101_BEBTL, gOv000_ScriptName_U77_S0101_WIN,
            gOv000_ScriptName_U77_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U78_S0101_BEBTL, gOv000_ScriptName_U78_S0101_WIN,
            gOv000_ScriptName_U78_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U79_S0101_BEBTL, gOv000_ScriptName_U79_S0101_WIN,
            gOv000_ScriptName_U79_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U80_S0101_BEBTL, gOv000_ScriptName_U80_S0101_WIN,
            gOv000_ScriptName_U80_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U81_S0101_BEBTL, gOv000_ScriptName_U81_S0101_WIN,
            gOv000_ScriptName_U81_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U82_S0101_BEBTL, gOv000_ScriptName_U82_S0101_WIN,
            gOv000_ScriptName_U82_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U83_S0101_BEBTL, gOv000_ScriptName_U83_S0101_WIN,
            gOv000_ScriptName_U83_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U84_S0101_BEBTL, gOv000_ScriptName_U84_S0101_WIN,
            gOv000_ScriptName_U84_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U85_S0101_BEBTL, gOv000_ScriptName_U85_S0101_WIN,
            gOv000_ScriptName_U85_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U86_S0101_BEBTL, gOv000_ScriptName_U86_S0101_WIN,
            gOv000_ScriptName_U86_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U87_S0101_BEBTL, gOv000_ScriptName_U87_S0101_WIN,
            gOv000_ScriptName_U87_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U88_S0101_BEBTL, gOv000_ScriptName_U88_S0101_WIN,
            gOv000_ScriptName_U88_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U89_S0101_BEBTL, gOv000_ScriptName_U89_S0101_WIN,
            gOv000_ScriptName_U89_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U90_S0101_BEBTL, gOv000_ScriptName_U90_S0101_WIN,
            gOv000_ScriptName_U90_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U91_S0101_BEBTL, gOv000_ScriptName_U91_S0101_WIN,
            gOv000_ScriptName_U91_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U92_S0101_BEBTL, gOv000_ScriptName_U92_S0101_WIN,
            gOv000_ScriptName_U92_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U93_S0101_BEBTL, gOv000_ScriptName_U93_S0101_WIN,
            gOv000_ScriptName_U93_S0000_REGIST, gOv000_ScriptName_Empty,
        },
        {
            gOv000_ScriptName_U94_S0101_NOBTL, gOv000_ScriptName_U94_S1201_NOBTL,
            gOv000_ScriptName_U94_S1601_BEBTL, gOv000_ScriptName_U94_S1601_WIN,
            gOv000_ScriptName_U94_S1601_LOSE, gOv000_ScriptName_U94_S1601_DRAW,
            gOv000_ScriptName_U94_S2502_BEBTL, gOv000_ScriptName_U94_S2502_WIN,
            gOv000_ScriptName_U94_S2502_LOSE, gOv000_ScriptName_U94_S2502_DRAW,
            gOv000_ScriptName_U94_S4501_BEBTL, gOv000_ScriptName_U94_S4501_WIN,
            gOv000_ScriptName_U94_S4501_LOSE, gOv000_ScriptName_U94_S4501_DRAW,
            gOv000_ScriptName_U94_S0000_TOROKU, gOv000_ScriptName_U94_S0000_PLZRECIP,
            gOv000_ScriptName_U94_S0000_PLZCARD, gOv000_ScriptName_U94_S0000_GETCLOTH,
            gOv000_ScriptName_Empty,
        },
    }
};
