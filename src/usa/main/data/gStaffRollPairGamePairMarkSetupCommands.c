#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gStaffRollPairGamePairMarkSetupCommands[6] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
};
