#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0025LetterTransformCommands[16] = {
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 38, 39, 40),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 44, 300),
    SC_SET(49, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
};

/* Execution falls through to this loop. */
u32 gEffectE0025LetterLoopCommands[28] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025LetterLoopCommands[10]),
    SC_CALL(gEffectE0025OscillationCommands),
    SC_CALL(gEffectE0025EntryOffsetCommands),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d194c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE0025LetterUnloadCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 180, 0, gEffectE0025LetterLoopCommands[24]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 240, 0, gEffectE0025LetterLoopCommands[24]),
    SC_JUMP(gEffectE0025LetterLoopCommands),

    /* data_020d1984 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 120, 0),
    SC_JUMP(gEffectE0025LetterLoopCommands),
};
