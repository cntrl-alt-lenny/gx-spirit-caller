#include "game/script_commands.h"

extern unsigned char gEffectE0014ValueReturnCommands[];

u32 gEffectE0014ValueSelectCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE0014ValueSelectCommands[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, gEffectE0014ValueSelectCommands[19]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, gEffectE0014ValueSelectCommands[36]),

    /* data_020d0d24 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, gEffectE0014ValueReturnCommands),
    SC_SET(48, 1),
    SC_JUMP(gEffectE0014ValueReturnCommands),

    /* data_020d0d4c */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, gEffectE0014ValueSelectCommands[29]),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, -1),
    SC_SET(48, 1),

    /* data_020d0d74 */
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_CALCULATE(OPERAND_VALUE, SC_SUBTRACT, 45, 24),
    SC_JUMP(gEffectE0014ValueReturnCommands),

    /* data_020d0d90 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, gEffectE0014ValueReturnCommands),
    SC_SET(48, 1),
    SC_JUMP(gEffectE0014ValueReturnCommands),
};
