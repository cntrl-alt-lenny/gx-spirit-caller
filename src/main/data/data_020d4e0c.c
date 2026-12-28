#include "game/script_commands.h"

extern unsigned char data_020d4ea4[];
extern u32 data_020d4f5c[];
extern ScriptModelData data_020dcfc0[];

u32 data_020d4e0c[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4e0c[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d4e28 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 140),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4e0c[17]),
    SC_CALL(data_020d4f5c),
    SC_SET(42, 6),

    /* data_020d4e50 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020d4e0c[31]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d4e0c[31]),
    SC_SET(46, 132),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, data_020dcfc0, -1, 10),
    SC_JUMP(data_020d4ea4),

    /* data_020d4e88 */
    SC_SET(46, 127),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
    SC_JUMP(data_020d4ea4),
};
