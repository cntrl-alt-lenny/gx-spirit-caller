#include "../../game/script_commands.h"

extern ScriptModelData gDuelModelData[];

u32 gMonsterViewModel3Commands[8] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 5, gDuelModelData),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_STOP,
    0, 0, 0, 0, /* Unexplained trailing words. */
};
