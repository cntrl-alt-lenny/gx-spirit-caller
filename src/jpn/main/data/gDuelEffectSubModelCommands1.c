#include "../../game/script_commands.h"

extern ScriptMeshData gDuelEffectSubMeshes[];
extern u32 gDuelEffectSubMeshUpdateCommands[];

#define DUEL_QUAD(start, n) { \
        SC_SET(32, 0), \
        SC_SET(34, 46 + (n)), \
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1), \
        SC_SET_MESH_AT(OPERAND_NUMBER, 0, gDuelEffectSubMeshes, 4096 * (n), 0), \
        SC_CALL(gDuelEffectSubMeshUpdateCommands), \
        SC_JUMP(start), \
}

/* Define streams 8 to 1 backwards and 9 last to place them in order from 1 to 9 here. */
u32 gDuelEffectSubModelCommands8[12] = DUEL_QUAD(gDuelEffectSubModelCommands8, 8);
u32 gDuelEffectSubModelCommands7[12] = DUEL_QUAD(gDuelEffectSubModelCommands7, 7);
u32 gDuelEffectSubModelCommands6[12] = DUEL_QUAD(gDuelEffectSubModelCommands6, 6);
u32 gDuelEffectSubModelCommands5[12] = DUEL_QUAD(gDuelEffectSubModelCommands5, 5);
u32 gDuelEffectSubModelCommands4[12] = DUEL_QUAD(gDuelEffectSubModelCommands4, 4);
u32 gDuelEffectSubModelCommands3[12] = DUEL_QUAD(gDuelEffectSubModelCommands3, 3);
u32 gDuelEffectSubModelCommands2[12] = DUEL_QUAD(gDuelEffectSubModelCommands2, 2);
u32 gDuelEffectSubModelCommands1[12] = DUEL_QUAD(gDuelEffectSubModelCommands1, 1);
u32 gDuelEffectSubStat9ModelCommands[12] = DUEL_QUAD(gDuelEffectSubStat9ModelCommands, 9);
