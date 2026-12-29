#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGameUpdateLoopCommands[];

u32 gStaffRollPairGameCursorCommands[] = {
    SC_SET_MESH(OPERAND_NUMBER, 0, gStaffRollPairGameMeshes.entries),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 400, 400, 400),
    SC_JUMP(gStaffRollPairGameUpdateLoopCommands),
};
