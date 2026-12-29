#include "../../game/script_commands.h"

extern int gEffectE1125BaseUnload;
extern u32 gEffectE1125Motion[];
extern u32 gEffectE1125InitialOffset[];

u32 gEffectE1125BaseLoop[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125BaseLoop[10]),
    SC_CALL(gEffectE1125Motion),
    SC_CALL(gEffectE1125InitialOffset),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d4a5c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE1125BaseUnload),
    SC_JUMP(gEffectE1125BaseLoop),
};
