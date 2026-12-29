#include "game/script_commands.h"

extern u32 data_020fdfbc[];

u32 gPackPageListSpriteRetry[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fdfbc),
};
