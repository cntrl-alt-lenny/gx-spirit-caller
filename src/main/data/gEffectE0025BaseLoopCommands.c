#include "game/script_commands.h"

extern int gEffectE0025BaseUnloadCommands;
extern u32 gEffectE0025OscillationCommands[];
extern u32 gEffectE0025EntryOffsetCommands[];

u32 gEffectE0025BaseLoopCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025BaseLoopCommands[10]),
    SC_CALL(gEffectE0025OscillationCommands),
    SC_CALL(gEffectE0025EntryOffsetCommands),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d165c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE0025BaseUnloadCommands),
    SC_JUMP(gEffectE0025BaseLoopCommands),
};
