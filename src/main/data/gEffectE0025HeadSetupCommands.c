#include "game/script_commands.h"

extern unsigned char gEffectE0025HeadTransformCommands[];
extern int gEffectE0025HeadStopCommands;
extern u32 gEffectE0025GroupLayoutCommands[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE0025HeadSetupCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025HeadSetupCommands[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d1754 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 136),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025HeadSetupCommands[17]),
    SC_CALL(gEffectE0025GroupLayoutCommands),
    SC_SET(42, 6),

    /* data_020d177c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE0025HeadSetupCommands[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025HeadSetupCommands[29]),
    SC_SET(46, 55),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, -1, 5),
    SC_JUMP(gEffectE0025HeadTransformCommands),

    /* data_020d17ac */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025HeadStopCommands),
    SC_SET(46, 47),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_JUMP(gEffectE0025HeadTransformCommands),
};
