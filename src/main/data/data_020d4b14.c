#include "game/script_commands.h"

extern int data_020d4b5c;
extern u32 data_020d4fc8[];
extern u32 data_020d5078[];

u32 data_020d4b14[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4b14[10]),
    SC_CALL(data_020d4fc8),
    SC_CALL(data_020d5078),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d4b3c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, data_020d4b5c),
    SC_JUMP(data_020d4b14),
};
