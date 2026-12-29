#include "game/script_commands.h"

extern u32 data_020fb7a8[];

u32 gRecipeFrameSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fb7a8),
};
