#include "game/ov002_command_ids.h"

#include "ov002_core.h"
extern int Ov002_FindSlotEffectIndexByValue(int side, int slot, int effectId, int value);

/* Clear the first matching effect key and value. The node stays in the chain. */
void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int arg2, int arg3) {
    int r = Ov002_FindSlotEffectIndexByValue(arg0, arg1, arg2, arg3);
    if (r == 0) return;
    Ov002_QueueCommand((u16)((arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_EFFECT_NODE),
                               (u16)((u8)arg1 | ((u8)r << 8)), 0, 0);
}
