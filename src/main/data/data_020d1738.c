#include "game/script_commands.h"

extern unsigned char data_020d17cc[];
extern int data_020d1874;
extern u32 data_020d1a7c[];
extern ScriptModelData data_020dcfc0[];

u32 data_020d1738[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1738[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d1754 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 136),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1738[17]),
    SC_CALL(data_020d1a7c),
    SC_SET(42, 6),

    /* data_020d177c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020d1738[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1738[29]),
    SC_SET(46, 55),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, data_020dcfc0, -1, 5),
    SC_JUMP(data_020d17cc),

    /* data_020d17ac */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1874),
    SC_SET(46, 47),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
    SC_JUMP(data_020d17cc),
};
