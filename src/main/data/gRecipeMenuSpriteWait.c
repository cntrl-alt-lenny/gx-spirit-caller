#include "game/script_commands.h"

extern u32 data_020fbfec[];

u32 gRecipeMenuSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fbfec),
};
