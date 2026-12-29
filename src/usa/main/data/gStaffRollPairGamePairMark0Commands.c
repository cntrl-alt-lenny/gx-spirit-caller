#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern unsigned char gStaffRollPairGamePairMarkSetupCommands[];

u32 gStaffRollPairGamePairMark0Commands[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 0, gStaffRollPairGamePairMarkModel.entry),
    SC_JUMP(gStaffRollPairGamePairMarkSetupCommands),
};
