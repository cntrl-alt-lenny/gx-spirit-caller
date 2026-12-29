#include "../game/ov002_battle.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

/* Queue removal of links from the given source slot to monster slots on both sides. */
void Ov002_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot) {
    u8 playerByte;
    u8 slotByte;
    u16 source;
    int player;
    int slot;

    playerByte = (u8)sourcePlayer;
    slotByte = (u8)sourceSlot;
    source = (u16)(playerByte | (slotByte << 8));
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            Ov002_QueueRemoveSlotLinkBySource(player, slot, source, 1);
        }
    }
}
