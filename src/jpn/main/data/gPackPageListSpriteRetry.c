#include "../../game/script_commands.h"

extern u32 data_020fdedc[];

u32 gPackPageListSpriteRetry[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fdedc),
};
