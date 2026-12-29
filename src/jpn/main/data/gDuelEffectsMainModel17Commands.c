#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshFadeAndOrientCommands[];

u32 gDuelEffectsMainModel17Commands[] = {
    SC_SET(32, 0),
    SC_SET(34, 17),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gDuelEffectsMeshes.entries, 0x34100, 0x0),
    SC_CALL(gDuelEffectsMainMeshFadeAndOrientCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModel17Commands),
};
