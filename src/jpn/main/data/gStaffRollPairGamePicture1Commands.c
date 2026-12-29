#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGamePictureFileCommands[];

u32 gStaffRollPairGamePicture1Commands[] = {
    SC_SET_MESH(OPERAND_NUMBER, 2, gStaffRollPairGameMeshes.entries),
    SC_JUMP(gStaffRollPairGamePictureFileCommands),
};
