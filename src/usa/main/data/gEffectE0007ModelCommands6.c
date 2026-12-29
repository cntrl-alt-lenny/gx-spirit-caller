#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

u32 gEffectE0007ModelCommands6[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 18, gEffectModelData),
    SC_SET_POSITION(OPERAND_NUMBER, 0, 148, 224),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 25),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_STOP,
};
