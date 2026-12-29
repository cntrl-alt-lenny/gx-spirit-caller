#include "../../game/script_commands.h"

extern ScriptModelData gDuelModelData[];

u32 gStaffRollPairGameModel0Commands[] = {
    SC_ID_RANGES(OPERAND_NUMBER, 56, 0, 8),
    SC_LOAD_MODEL(OPERAND_NUMBER, 5, gDuelModelData),
    SC_STOP,
};
