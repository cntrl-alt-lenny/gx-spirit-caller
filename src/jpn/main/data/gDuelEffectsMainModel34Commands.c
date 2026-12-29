#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshFadeAndOrientCommands[];

u32 gDuelEffectsMainModel34Commands[] = {
    SC_SET(32, 0),
    SC_SET(34, 34),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 2, gDuelEffectsMeshes.entries, 0x35200, 0x0),
    SC_CALL(gDuelEffectsMainMeshFadeAndOrientCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModel34Commands),
};
