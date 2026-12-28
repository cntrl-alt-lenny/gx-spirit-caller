#include "game/script_assets.h"
#include "game/script_commands.h"

extern u32 data_020c78c0[];

u32 gStaffRollPairGameModelCommands17[] = {
    SC_SET_MESH(OPERAND_NUMBER, 3, data_020c6de0.entries),
    SC_JUMP(data_020c78c0),
};
