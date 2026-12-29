#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainModelVisibilityCommands[];
extern u32 gDuelEffectsMainModel54_WaitState2[];

u32 gDuelEffectsMainModel54_State2[] = {
    SC_CALL(gDuelEffectsMainModelVisibilityCommands),
    SC_JUMP(gDuelEffectsMainModel54_WaitState2),
};
