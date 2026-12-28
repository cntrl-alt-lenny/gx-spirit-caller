#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 data_020c77e0[];

u32 gStaffRollPairGameModelCommands19[] = {
    SC_SET_MESH(OPERAND_NUMBER, 5, data_020c6d00.entries),
    SC_JUMP(data_020c77e0),
};
