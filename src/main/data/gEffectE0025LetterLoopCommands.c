#include "game/script_commands.h"

extern int gEffectE0025LetterUnloadCommands;
extern u32 gEffectE0025OscillationCommands[];
extern u32 gEffectE0025EntryOffsetCommands[];

u32 gEffectE0025LetterLoopCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025LetterLoopCommands[10]),
    SC_CALL(gEffectE0025OscillationCommands),
    SC_CALL(gEffectE0025EntryOffsetCommands),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d1a2c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE0025LetterUnloadCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 180, 0, gEffectE0025LetterLoopCommands[24]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 240, 0, gEffectE0025LetterLoopCommands[24]),
    SC_JUMP(gEffectE0025LetterLoopCommands),

    /* data_020d1a64 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 120, 0),
    SC_JUMP(gEffectE0025LetterLoopCommands),
};
