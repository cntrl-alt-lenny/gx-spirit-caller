#include "game/script_commands.h"

extern int gEffectE0025HeadUnloadCommands;
extern u32 gEffectE0025OscillationCommands[];
extern u32 gEffectE0025EntryOffsetCommands[];

u32 gEffectE0025HeadLoopCommands[] = {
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

    /* data_020d1860 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 180, 0),
    SC_JUMP(gEffectE0025HeadLoopCommands),
};
