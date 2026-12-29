#include "../../game/script_assets.h"
#pragma pool_strings on

/* For these equal-sized paths mwcc emits the first digit, then the other nine in reverse. */
char data_020d5080[] = "/duel3d/suji_0.5tx";
static char digit9[] = "/duel3d/suji_9.5tx";
static char digit8[] = "/duel3d/suji_8.5tx";
static char digit7[] = "/duel3d/suji_7.5tx";
static char digit6[] = "/duel3d/suji_6.5tx";
static char digit5[] = "/duel3d/suji_5.5tx";
static char digit4[] = "/duel3d/suji_4.5tx";
static char digit3[] = "/duel3d/suji_3.5tx";
static char digit2[] = "/duel3d/suji_2.5tx";
static char digit1[] = "/duel3d/suji_1.5tx";
static char kake[] = "/duel3d/suji_kake.5tx";

__declspec(align(16)) const char *gEffectE1138DigitTexturePaths[] = {
    data_020d5080, digit1, digit2, digit3, digit4, digit5, digit6, digit7, digit8, digit9, kake, 0,
};
