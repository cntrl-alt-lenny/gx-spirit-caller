#include "../../game/staff_roll_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gStaffRollPairGameModelCommands20[] = {
    SC_SET_MESH(OPERAND_NUMBER, 6, gStaffRollPairGameMeshes.entries),
    SC_JUMP(gStaffRollPairGamePictureFileCommands),
};
