#include "../../game/script_tables.h"
#include "../../game/script_commands.h"

u32 gPackPageListSpriteRetry[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gPackPageListSpriteUpdate),
};
