#include "game/ov002_command_ids.h"
#include "game/types.h"

extern int Ov002_FindSlotEffectIndexByValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Clears the key and the value of the first matching effect. The node stays in the chain. */
void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value) {
    int node = Ov002_FindSlotEffectIndexByValue(player, slot, effectId, value);

    if (node == 0) {
        return;
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_EFFECT_NODE),
            (u16)((u8)slot | ((u8)node << 8)), 0, 0);
}
