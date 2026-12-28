#include "game/script_commands.h"

extern int data_020d5c68;

u32 data_020d5b5c[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020d5b5c[15]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, data_020d5b5c[25]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, data_020d5b5c[42]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 3, 0, data_020d5b5c[53]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 4, 0, data_020d5b5c[60]),

    /* data_020d5b98 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, data_020d5c68),
    SC_SET(48, 1),
    SC_JUMP(data_020d5c68),

    /* data_020d5bc0 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, data_020d5b5c[35]),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, -1),
    SC_SET(48, 1),

    /* data_020d5be8 */
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_CALCULATE(OPERAND_VALUE, SC_SUBTRACT, 45, 24),
    SC_JUMP(data_020d5c68),

    /* data_020d5c04 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, data_020d5c68),
    SC_SET(48, 1),
    SC_JUMP(data_020d5c68),

    /* data_020d5c30 */
    SC_SET(41, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 512, 0, data_020d5c68),
    SC_SET(41, 1),
    SC_JUMP(data_020d5c68),

    /* data_020d5c4c */
    SC_SET(44, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1024, 0, data_020d5c68),
    SC_SET(44, 1),
    SC_JUMP(data_020d5c68),
};
