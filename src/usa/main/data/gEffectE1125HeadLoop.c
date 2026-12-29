#include "../../game/script_commands.h"

extern int gEffectE1125HeadUnload;
extern u32 gEffectE1125Motion[];
extern u32 gEffectE1125InitialOffset[];

u32 gEffectE1125HeadLoop[] = {
    SC_CALL(gEffectE1125Motion),
    SC_CALL(gEffectE1125InitialOffset),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE1125HeadUnload),
    SC_COPY(24, 44),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 24, -120),
    SC_JUMP_IF(OPERAND_VALUE, SC_EQ, 49, 24, 0, gEffectE1125HeadLoop[21]),
    SC_JUMP(gEffectE1125HeadLoop),

    /* data_020d4c60 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 180, 0),
    SC_JUMP(gEffectE1125HeadLoop),
};
