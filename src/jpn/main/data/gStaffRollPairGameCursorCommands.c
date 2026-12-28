#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 data_020c7650[];

u32 gStaffRollPairGameCursorCommands[] = {
    SC_SET_MESH(OPERAND_NUMBER, 0, data_020c6d00.entries),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 400, 400, 400),
    SC_JUMP(data_020c7650),
};
