#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gStaffRollPairGamePairMark1Commands[] = {
    SC_LOAD_SHARED(OPERAND_NUMBER, 0, gStaffRollPairGamePairMarkModel.entry, 3, 3),
    SC_JUMP(gStaffRollPairGamePairMarkSetupCommands),
};
