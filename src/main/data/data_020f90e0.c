#include "game/script_commands.h"

extern u32 data_020f98f4[];
extern ScriptSpriteData data_020faca0[];

u32 data_020f90e0[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 4, data_020faca0),
    SC_CALL(data_020f98f4),
    SC_UNLOAD_SPRITE,
    SC_JUMP(data_020f90e0),
};

u32 data_020f9108[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 3, data_020faca0),
    SC_CALL(data_020f98f4),
    SC_UNLOAD_SPRITE,
    SC_JUMP(data_020f9108),
};
