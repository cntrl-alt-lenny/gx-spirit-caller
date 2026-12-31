#include "game/ov002_ai_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_GetSlotCardId(int player, int slot) {
    int id;
    id = gOv002_Duel.players[player & 1].slots[slot].card.id;
    if (slot <= 4) {
        if (id == 0x1a74) {
            id = Ov002_GetSlotEffectValue(player, slot, id);
            if (id == -1 || Ov002_IsCardProhibited(id, -1) != 0) {
                return 0x1a74;
            }
        }
        switch (id) {
        case ELEMENTAL_HERO_NEO_BUBBLEMAN: {
            unsigned f = gOv002_Duel.players[player & 1].slots[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = gOv002_Duel.players[player & 1].slots[slot].active;
            int r = h & ~a;
            if (r & ~b) {
                if (Ov002_IsCardProhibited(ELEMENTAL_HERO_BUBBLEMAN, -1) == 0) {
                    return ELEMENTAL_HERO_BUBBLEMAN;
                }
            }
            break;
        }
        case PROTO_CYBER_DRAGON: {
            unsigned f = gOv002_Duel.players[player & 1].slots[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = gOv002_Duel.players[player & 1].slots[slot].active;
            int r = h & ~a;
            if (r & ~b) {
                if (Ov002_IsCardProhibited(CYBER_DRAGON, -1) == 0) {
                    return CYBER_DRAGON;
                }
            }
            break;
        }
        }
    }
    return id;
}
