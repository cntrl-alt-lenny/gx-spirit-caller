#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGamePictureFileCommands[];

u32 gStaffRollPairGameModelCommands19[] = {
    SC_SET_MESH(OPERAND_NUMBER, 5, gStaffRollPairGameMeshes.entries),
    SC_JUMP(gStaffRollPairGamePictureFileCommands),
};
