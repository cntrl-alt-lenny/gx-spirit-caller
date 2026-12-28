#include "game/script_commands.h"

extern ScriptBackgroundData data_020fa8e0[];

u32 data_020fbadc[19] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fbadc[7]),
    SC_CALL(data_020fbadc[11]),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fbadc),
    SC_RETURN,

    SC_UNLOAD_BACKGROUND,
    SC_SET(44, 26),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_BACKGROUND(OPERAND_VALUE, 44, data_020fa8e0),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
