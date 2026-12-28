#include "game/script_commands.h"

extern int data_020ceacc;
extern u32 data_020cead0[];
extern unsigned char data_020ceaf0[];

u32 data_020ce9e8[] = {
    SC_COPY(51, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 2),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
    SC_SET(48, 0),

    /* data_020cea04 */
    SC_CALL(data_020ce9e8[42]),
    SC_CALL(data_020cead0),
    SC_CALL(data_020ceaf0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020ce9e8[21]),
    SC_JUMP(data_020ce9e8[7]),

    /* data_020cea3c */
    SC_COPY(51, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, -2),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
    SC_SET(48, 0),

    /* data_020cea58 */
    SC_CALL(data_020ce9e8[42]),
    SC_CALL(data_020cead0),
    SC_CALL(data_020ceaf0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020ce9e8),
    SC_JUMP(data_020ce9e8[28]),

    /* data_020cea90 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ce9e8[51]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 1, 0, data_020ceacc),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,

    /* data_020ceab4 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 2, 0, data_020ceacc),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
