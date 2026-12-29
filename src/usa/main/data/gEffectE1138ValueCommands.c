#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"

u32 gEffectE1138ValueCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE1138ValueCommands[15]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, gEffectE1138ValueCommands[25]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, gEffectE1138ValueCommands[42]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 3, 0, gEffectE1138ValueCommands[53]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 4, 0, gEffectE1138ValueCommands[60]),

    /* data_020d5ab8 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, gEffectE1138ValueReturn),
    SC_SET(48, 1),
    SC_JUMP(gEffectE1138ValueReturn),

    /* data_020d5ae0 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, gEffectE1138ValueCommands[35]),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, -1),
    SC_SET(48, 1),

    /* data_020d5b08 */
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_CALCULATE(OPERAND_VALUE, SC_SUBTRACT, 45, 24),
    SC_JUMP(gEffectE1138ValueReturn),

    /* data_020d5b24 */
    SC_SET(48, 0),
    SC_COPY(24, 45),
    SC_COPY(45, 47),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 24, 256, 0, gEffectE1138ValueReturn),
    SC_SET(48, 1),
    SC_JUMP(gEffectE1138ValueReturn),

    /* data_020d5b50 */
    SC_SET(41, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 512, 0, gEffectE1138ValueReturn),
    SC_SET(41, 1),
    SC_JUMP(gEffectE1138ValueReturn),

    /* data_020d5b6c */
    SC_SET(44, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1024, 0, gEffectE1138ValueReturn),
    SC_SET(44, 1),
    SC_JUMP(gEffectE1138ValueReturn),
};
