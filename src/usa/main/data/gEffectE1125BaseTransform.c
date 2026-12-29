#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1125BaseTransform[17] = {
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 38, 39, 40),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 44, 300),
    SC_COPY(50, 35),
    SC_COPY(51, 36),
    SC_COPY(52, 37),
    SC_SET(49, 0),
};

/* Execution falls through to this loop. */
u32 gEffectE1125BaseLoop[18] = {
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
