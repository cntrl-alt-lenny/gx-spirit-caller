#include "game/card_ids.h"
#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Removes the slot's card from play. If it leaves, the lasting effects with the keys below are
 * moved to its player, tagged with the card's copy number. Returns 0 if it did not leave. */
int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *effect, int player, int slot, int flags) {
    u32 mask = 1 << (slot + (player << 4));
    if (mask & Ov002_MoveSlotsByEffect(effect, mask, REMOVED, flags)) {
        u16 next = DUEL.players[player & 1].slots[slot].chain;
        while (next != 0) {
            Ov002Node *node = &DUEL.nodes[next];
            u32 kind = node->kind;
            next = node->next;
            if (kind < 6) {
                switch (node->effectId) {
                case HORUS_THE_BLACK_FLAME_DRAGON_LV4: case 0x17d5:
                case SILENT_SWORDSMAN_LV5: case 0x1822:
                case 0x185e: case 0x18af: case 0x1a1f: case 0x1a20:
                case 0x1a21: case 0x1ad7: case 0x1ad8:
                    {
                        Ov002Slot *entry = &DUEL.players[player & 1].slots[slot];
                        Ov002_AddPlayerEffect(player, node->effectId,
                                (u16)((kind & 15) | ((unsigned char)(node->parameter & 15) << 4)),
                                (u16)(entry->card.index * 2 + entry->card.player));
                    }
                    break;
                }
            }
        }
        return 1;
    }
    return 0;
}
