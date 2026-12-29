#include "../../game/script_commands.h"

extern unsigned char gRecipeFrameFadeOut[];
extern u32 gRecipeFrameBrightnessPulse[];
extern u32 gRecipeFrameFadeIn[];

u32 gRecipeFrameBrightnessScript[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, gRecipeFrameFadeIn),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
};

u32 gRecipeFrameBrightnessLoop[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x1, 0, gRecipeFrameFadeOut),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, gRecipeFrameBrightnessPulse),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gRecipeFrameBrightnessLoop),
};
