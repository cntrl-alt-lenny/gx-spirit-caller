#include "game/script_commands.h"

extern u32 data_020e6170[];

u32 gDuelEffectSubDetailWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020e6170),
};
