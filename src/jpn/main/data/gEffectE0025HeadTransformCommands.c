#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0025HeadTransformCommands[16] = {
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 38, 39, 40),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 44, 300),
    SC_SET(49, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
};

/* Execution falls through to this loop. */
u32 gEffectE0025HeadLoopCommands[25] = {
    SC_CALL(gEffectE0025OscillationCommands),
    SC_CALL(gEffectE0025EntryOffsetCommands),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE0025HeadUnloadCommands),
    SC_COPY(24, 44),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 24, -120),
    SC_JUMP_IF(OPERAND_VALUE, SC_EQ, 49, 24, 0, gEffectE0025HeadLoopCommands[21]),
    SC_JUMP(gEffectE0025HeadLoopCommands),

    /* data_020d1780 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 180, 0),
    SC_JUMP(gEffectE0025HeadLoopCommands),
};
