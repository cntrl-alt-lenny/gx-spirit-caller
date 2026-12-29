#include "../../game/script_commands.h"

extern u32 data_020fe2a4[];

u32 gPopupSpriteRetry[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fe2a4),
};
