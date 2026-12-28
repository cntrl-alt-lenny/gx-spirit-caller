#include "game/script_commands.h"

extern int data_020e4340;
extern u32 data_020e4344[];
extern u32 data_020e434c[];
extern u32 data_020e436c[];
extern u32 data_020e43c4[];
extern u32 data_020e4484[];
extern unsigned char data_020e4504[];

u32 data_020e42a0[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 1, 0, data_020e4340),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 256, 0, data_020e42a0[12]),
    SC_CALL(data_020e4344),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -257),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 256),

    /* data_020e42d0 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 512, 0, data_020e42a0[19]),
    SC_CALL(data_020e434c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -513),

    /* data_020e42ec */
    SC_CALL(data_020e436c),
    SC_CALL(data_020e4484),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 6, 0, data_020e42a0[32]),
    SC_CALL(data_020e43c4),
    SC_CALL(data_020e4504),
    SC_JUMP(data_020e42a0[36]),

    /* data_020e4320 */
    SC_CALL(data_020e4504),
    SC_JUMP(data_020e42a0[36]),

    /* data_020e4330 */
    SC_SET(32, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020e42a0),
};
