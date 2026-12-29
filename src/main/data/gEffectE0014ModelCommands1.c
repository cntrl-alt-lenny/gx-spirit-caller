#include "game/script_commands.h"

extern unsigned char gEffectE0014Model1RevealCommands[];
extern u32 gEffectE0014ValueSelectCommands[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE0014ModelCommands1[] = {
    SC_SET(48, 0),
    SC_CALL(gEffectE0014ValueSelectCommands),
    SC_SET(46, 30),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE0014ModelCommands1[8]),
    SC_SET(46, 32),

    /* data_020d057c */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE0014Model1RevealCommands),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 75),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
