#include "game/script_commands.h"

extern ScriptBackgroundData data_020fa8e0[];

u32 data_020fdecc[17] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fdecc[7]),
    SC_CALL(data_020fdecc[11]),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fdecc),
    SC_RETURN,

    SC_UNLOAD_BACKGROUND,
    SC_SET(44, 29),
    SC_BACKGROUND(OPERAND_VALUE, 44, data_020fa8e0),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
