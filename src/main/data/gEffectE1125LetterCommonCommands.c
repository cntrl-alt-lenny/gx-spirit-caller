#include "game/script_commands.h"

extern unsigned char gEffectE1125LetterTransform[];
extern u32 gEffectE1125IndexOffset[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE1125LetterCommonCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125LetterCommonCommands[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d4e28 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 140),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125LetterCommonCommands[17]),
    SC_CALL(gEffectE1125IndexOffset),
    SC_SET(42, 6),

    /* data_020d4e50 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE1125LetterCommonCommands[31]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125LetterCommonCommands[31]),
    SC_SET(46, 132),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, -1, 10),
    SC_JUMP(gEffectE1125LetterTransform),

    /* data_020d4e88 */
    SC_SET(46, 127),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_JUMP(gEffectE1125LetterTransform),
};
