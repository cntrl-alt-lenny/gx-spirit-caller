#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern unsigned char data_020c749c[];

u32 gStaffRollPairGamePairMark1Commands[] = {
    SC_LOAD_SHARED(OPERAND_NUMBER, 0, data_020c6eb0.entry, 3, 3),
    SC_JUMP(data_020c749c),
};
