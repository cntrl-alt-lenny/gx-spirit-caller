#include "game/script_commands.h"

extern ScriptSpriteData data_020faca0[];
extern int data_020fe380;

u32 data_020fe258[15] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE_AT(OPERAND_NUMBER, 3, data_020faca0, 0, 32),
    SC_SPRITE_FRAME(OPERAND_NUMBER, 1),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, -11, 30),
    SC_CALL(data_020fe380),
    SC_UNLOAD_SPRITE,
    SC_JUMP(data_020fe258),
};
