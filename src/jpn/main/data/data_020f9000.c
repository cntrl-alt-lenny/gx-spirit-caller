#include "../../game/script_commands.h"

extern u32 data_020f9814[];
extern ScriptSpriteData data_020fabc0[];

u32 data_020f9000[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 4, data_020fabc0),
    SC_CALL(data_020f9814),
    SC_UNLOAD_SPRITE,
    SC_JUMP(data_020f9000),
};

u32 data_020f9028[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 3, data_020fabc0),
    SC_CALL(data_020f9814),
    SC_UNLOAD_SPRITE,
    SC_JUMP(data_020f9028),
};
