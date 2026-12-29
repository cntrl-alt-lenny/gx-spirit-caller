#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshUpdateCommands[];

u32 gDuelEffectsMainModel50Commands[] = {
    SC_SET(32, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 5, gDuelEffectsMeshes.entries, 0x35e00, 0x20),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 1, 0, 0),
    SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 3),
    SC_CALL(gDuelEffectsMainMeshUpdateCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModel50Commands),
};
