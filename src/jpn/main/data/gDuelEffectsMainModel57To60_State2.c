#include "../../game/script_commands.h"

extern unsigned char gDuelEffectsMainUnloadState2[];

u32 gDuelEffectsMainModel57To60_State2[] = {
    SC_CALL(gDuelEffectsMainUnloadState2),
    SC_RETURN,
};
