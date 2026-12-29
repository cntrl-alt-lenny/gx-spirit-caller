#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainBillboardMeshCommands[];

u32 gDuelEffectsMainModelCommands14[] = {
    SC_SET(32, 0),
    SC_SET(34, 14),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x33e00, 0x0),
    SC_CALL(gDuelEffectsMainBillboardMeshCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModelCommands14),
};
