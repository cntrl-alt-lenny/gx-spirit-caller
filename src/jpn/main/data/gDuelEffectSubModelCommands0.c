#include "../../game/script_commands.h"

extern ScriptMeshData gDuelEffectSubMeshes[];
extern u32 gDuelEffectSubMeshUpdateCommands[];

u32 gDuelEffectSubModelCommands0[10] = {
    SC_SET(32, 0),
    SC_SET(34, 46),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SET_MESH(OPERAND_NUMBER, 0, gDuelEffectSubMeshes),
    SC_CALL(gDuelEffectSubMeshUpdateCommands),
    SC_JUMP(gDuelEffectSubModelCommands0),
};
