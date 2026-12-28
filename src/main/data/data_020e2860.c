#include "game/script_commands.h"

extern u32 data_020e2430[];
extern unsigned char data_020e2844[];

u32 data_020e2860[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020e2860[11]),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_SUBTRACT, 49, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 49, 0, 0, data_020e2860),
    SC_JUMP(data_020e2844),

    /* data_020e288c */
    SC_CALL(data_020e2430),
    SC_JUMP(data_020e2844),
};
