#include "game/script_commands.h"

extern int data_020c77a0;
extern u32 data_020c77a4[];
extern u32 data_020c77b4[];
extern unsigned char data_020c77e0[];
extern u32 data_020c7830[];

u32 data_020c7730[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 8, 0, data_020c7730[9]),
    SC_CALL(data_020c7830),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -9),
    SC_JUMP(data_020c77a0),

    /* data_020c7754 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, data_020c7730[16]),
    SC_CALL(data_020c77a4),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -17),

    /* data_020c7770 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 128, 0, data_020c7730[23]),
    SC_CALL(data_020c77b4),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -129),

    /* data_020c778c */
    SC_CALL(data_020c77e0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020c7730),
};
