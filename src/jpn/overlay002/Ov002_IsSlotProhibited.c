#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_IsSlotProhibited(int player, int slot) {
    int i, j;
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov002_IsUnaffectedBySpell(player, slot, player != i) == 0) {
            Ov002Player *p = &gOv002_Duel.players[i & 1];
            for (j = 5; j < 10; j++) {
                if (p->slots[j].card.id == PROHIBITION) {
                    u32 f = p->slots[j].flags;
                    u32 w = p->slots[j].active;
                    if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
                        if (Ov002_SlotMatchesCardName(player, slot, p->slots[j].counter)) {
                            Ov002CardWord *c = &gOv002_Duel.players[player & 1].slots[slot].card;
                            if (Ov002_SlotHasEffectValue(i, j, PROHIBITION,
                                                         c->player + c->index * 2) == 0) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
