#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020c757c[];

u32 gStaffRollPairGamePairMark0Commands[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 0, data_020c6f90.entry),
    SC_JUMP(data_020c757c),
};
