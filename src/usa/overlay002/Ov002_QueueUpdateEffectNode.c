#include "game/ov002_command_ids.h"

#include "ov002_core.h"

void Ov002_QueueUpdateEffectNode(int player, int slot, int node, u16 kind, u16 value) {
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_EFFECT_NODE),
            (u16)((u8)slot | ((u8)node << 8)), kind, value);
}
