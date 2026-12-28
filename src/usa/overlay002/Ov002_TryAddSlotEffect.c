#include "game/ov002_command_ids.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Return zero if the slot check blocks the effect. */
int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value) {
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) return 0;
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ADD_SLOT_EFFECT),
                        (u16)((u8)slot | ((u8)kindAndParameter << 8)), keyOrSource, value);
    return 1;
}
