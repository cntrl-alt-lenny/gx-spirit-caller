#include "../../game/script_tables.h"
#include "../../game/script_commands.h"

u32 gDuelEffectSubDetailWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectSubDetailUpdateLoop),
};
