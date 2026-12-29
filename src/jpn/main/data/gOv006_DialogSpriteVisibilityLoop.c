#include "../../game/script_commands.h"

extern int gOv006_DialogSpriteReset;

u32 gOv006_DialogSpriteVisibilityLoop[8] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gOv006_DialogSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gOv006_DialogSpriteVisibilityLoop),
};
