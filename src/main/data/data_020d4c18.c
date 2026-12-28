#include "game/script_commands.h"

extern unsigned char data_020d4cac[];
extern int data_020d4d54;
extern u32 data_020d4f5c[];
extern ScriptModelData data_020dcfc0[];

u32 data_020d4c18[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4c18[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d4c34 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 136),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4c18[17]),
    SC_CALL(data_020d4f5c),
    SC_SET(42, 6),

    /* data_020d4c5c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020d4c18[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4c18[29]),
    SC_SET(46, 55),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, data_020dcfc0, -1, 5),
    SC_JUMP(data_020d4cac),

    /* data_020d4c8c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4d54),
    SC_SET(46, 47),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
    SC_JUMP(data_020d4cac),
};
