#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* A face-up Viser Des changing sides lets go of the monster it is linked to. from and to are
 * player | slot << 8. */
void Ov002_UnlinkViserDesOnControlChange(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int newPlayer = to & 0xff;
    int equipped;
    if (player == newPlayer) {
        return;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return;
    }
    if (Ov002_GetSlotCardId(player, slot) != VISER_DES) {
        return;
    }
    equipped = Ov002_GetEquippedSlot(player, slot);
    if (equipped == 0xffff) {
        return;
    }
    Ov002_QueueRemoveSlotLinkBySource(equipped & 0xff, ((u16)equipped >> 8) & 0xff,
            (u16)((u8)player | ((u8)slot << 8)), 1);
}
