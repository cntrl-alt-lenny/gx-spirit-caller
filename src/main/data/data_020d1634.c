#include "game/script_commands.h"

extern int data_020d167c;
extern u32 data_020d1ae8[];
extern u32 data_020d1b98[];

u32 data_020d1634[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1634[10]),
    SC_CALL(data_020d1ae8),
    SC_CALL(data_020d1b98),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d165c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, data_020d167c),
    SC_JUMP(data_020d1634),
};
