#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshFadeAndOrientCommands[];

u32 gDuelEffectsMainModelCommands47[] = {
    SC_SET(32, 0),
    SC_SET(34, 65),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 14, gDuelEffectsMeshes.entries, 0x16000, 0x1500),
    SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, -1),
    SC_CALL(gDuelEffectsMainMeshFadeAndOrientCommands),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModelCommands47),
};
