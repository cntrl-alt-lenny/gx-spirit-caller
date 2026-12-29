#include "../../game/script_commands.h"

extern unsigned char gDuelEffectsMainUnloadState2[];

u32 gDuelEffectsMainModel61To64_State2[] = {
    SC_CALL(gDuelEffectsMainUnloadState2),
    SC_RETURN,
};
