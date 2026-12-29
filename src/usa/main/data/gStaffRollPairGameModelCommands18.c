#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGamePictureFileCommands[];

u32 gStaffRollPairGameModelCommands18[] = {
    SC_SET_MESH(OPERAND_NUMBER, 4, gStaffRollPairGameMeshes.entries),
    SC_JUMP(gStaffRollPairGamePictureFileCommands),
};
