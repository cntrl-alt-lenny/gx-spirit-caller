#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshFadeAndOrientCommands[];

u32 gDuelEffectsMainModel18Commands[] = {
    SC_SET(32, 0),
    SC_SET(34, 18),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gDuelEffectsMeshes.entries, 0x34200, 0x0),
    SC_CALL(gDuelEffectsMainMeshFadeAndOrientCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModel18Commands),
};
