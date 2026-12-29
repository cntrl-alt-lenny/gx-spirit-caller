#include "game/script_commands.h"

extern unsigned char gEffectE1125HeadTransform[];
extern int gEffectE1125HeadStop;
extern u32 gEffectE1125IndexOffset[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE1125HeadCommonCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125HeadCommonCommands[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d4c34 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 136),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125HeadCommonCommands[17]),
    SC_CALL(gEffectE1125IndexOffset),
    SC_SET(42, 6),

    /* data_020d4c5c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE1125HeadCommonCommands[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125HeadCommonCommands[29]),
    SC_SET(46, 55),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, -1, 5),
    SC_JUMP(gEffectE1125HeadTransform),

    /* data_020d4c8c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125HeadStop),
    SC_SET(46, 47),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_JUMP(gEffectE1125HeadTransform),
};
