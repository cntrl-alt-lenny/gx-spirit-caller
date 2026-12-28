#include "game/script_commands.h"

extern unsigned char data_020d0dbc[];

u32 data_020d0d00[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020d0d00[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, data_020d0d00[19]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, data_020d0d00[36]),

    /* data_020d0d24 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, data_020d0dbc),
    SC_SET(48, 1),
    SC_JUMP(data_020d0dbc),

    /* data_020d0d4c */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, data_020d0d00[29]),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, -1),
    SC_SET(48, 1),

    /* data_020d0d74 */
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_CALCULATE(OPERAND_VALUE, SC_SUBTRACT, 45, 24),
    SC_JUMP(data_020d0dbc),

    /* data_020d0d90 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, data_020d0dbc),
    SC_SET(48, 1),
    SC_JUMP(data_020d0dbc),
};
