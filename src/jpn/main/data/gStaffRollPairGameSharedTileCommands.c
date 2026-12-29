#include "../../game/staff_roll_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gStaffRollPairGameSharedTileCommands[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_LOAD_SHARED(OPERAND_NUMBER, 2, gEffectModelData, 5, -1),
    SC_CALL(gStaffRollPairGameTileCommands),
    SC_UNLOAD_MODEL,
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -2),
    SC_JUMP(gStaffRollPairGameSharedTileCommands),
};
