#include "../../game/script_tables.h"
#include "../../game/script_commands.h"

u32 gRecipeListAnimatedSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gRecipeListAnimatedSpriteUpdate),
};
