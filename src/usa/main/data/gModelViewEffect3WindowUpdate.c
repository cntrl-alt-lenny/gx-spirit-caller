#include "../../game/script_commands.h"

extern u32 gModelViewEffect3FullWindow[];

u32 gModelViewEffect3WindowUpdate[26] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 0x2, 0, gModelViewEffect3FullWindow),
    SC_SET(35, 0),
    SC_SET(36, 0),
    SC_SET(38, 255),
    SC_SET(39, 191),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 6, 0, 0, gModelViewEffect3WindowUpdate[13]),
    SC_COPY(35, 6),
    SC_JUMP(gModelViewEffect3WindowUpdate[17]),

    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 38, 6),
    SC_JUMP(gModelViewEffect3WindowUpdate[17]),

    SC_MOVE_WINDOW_START(OPERAND_VALUE, SC_BLOCK, 0, 35, 36, 0),
    SC_MOVE_WINDOW_END(OPERAND_VALUE, SC_BLOCK, 0, 38, 39, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gModelViewEffect3WindowUpdate),
};
