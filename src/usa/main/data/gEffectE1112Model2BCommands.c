#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

u32 gEffectE1112Model2BCommands[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 122, gEffectModelData),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 1),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 15, 16),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 20, 0, 0),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_UNLOAD_MODEL,
    SC_STOP,
    0, 0,
};
