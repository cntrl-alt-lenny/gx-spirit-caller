#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGamePictureFileCommands[];

u32 gStaffRollPairGameModelCommands17[] = {
    SC_SET_MESH(OPERAND_NUMBER, 3, gStaffRollPairGameMeshes.entries),
    SC_JUMP(gStaffRollPairGamePictureFileCommands),
};
