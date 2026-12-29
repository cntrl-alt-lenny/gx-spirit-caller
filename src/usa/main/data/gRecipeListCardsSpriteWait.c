#include "../../game/script_commands.h"

extern u32 data_020fc504[];

u32 gRecipeListCardsSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fc504),
};
