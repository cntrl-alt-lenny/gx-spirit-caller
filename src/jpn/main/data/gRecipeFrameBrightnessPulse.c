#include "../../game/script_commands.h"

extern u32 gRecipeFrameBrightnessWait[];

u32 gRecipeFrameBrightnessPulse[10] = {
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 0, 0xffef),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 10, 0, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 10, 0, 0, 0),
    SC_JUMP(gRecipeFrameBrightnessWait),
};

u32 gRecipeFrameFadeIn[10] = {
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 0, 0xffef),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 10, 0, 0, 0),
    SC_JUMP(gRecipeFrameBrightnessWait),
};
