#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gShopInfoBackgroundEffect0Commands[] = {
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 1),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, -16, -16, 0),
    SC_STOP,
};
