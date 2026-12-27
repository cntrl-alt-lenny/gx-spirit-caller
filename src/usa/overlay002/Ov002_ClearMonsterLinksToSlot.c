#include "../game/ov002_battle.h"

extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);

/* Remove every monster's links to the given slot. */
void Ov002_ClearMonsterLinksToSlot(int sourcePlayer, int sourceSlot) {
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
            Ov002_QueueRemoveSlotEffectByPair(player, slot, source, 1);
        }
    }
}
