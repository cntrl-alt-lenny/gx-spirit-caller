#include "../../game/script_commands.h"

extern int gEffectE1125LetterUnload;
extern u32 gEffectE1125Motion[];
extern u32 gEffectE1125InitialOffset[];

u32 gEffectE1125LetterLoop[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125LetterLoop[10]),
    SC_CALL(gEffectE1125Motion),
    SC_CALL(gEffectE1125InitialOffset),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d4e2c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE1125LetterUnload),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 180, 0, gEffectE1125LetterLoop[24]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 240, 0, gEffectE1125LetterLoop[24]),
    SC_JUMP(gEffectE1125LetterLoop),

    /* data_020d4e64 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 120, 0),
    SC_JUMP(gEffectE1125LetterLoop),
};
