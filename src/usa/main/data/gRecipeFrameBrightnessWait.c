#include "../../game/script_commands.h"

extern u32 gRecipeFrameBrightnessLoop[];
extern unsigned char gRecipeFrameFadeOut[];

u32 gRecipeFrameBrightnessWait[15] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x21),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x1, 0, gRecipeFrameFadeOut),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 0, 0xffdf),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 10, 0, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 10, 0, 0, 0),
    SC_JUMP(gRecipeFrameBrightnessLoop),
};
