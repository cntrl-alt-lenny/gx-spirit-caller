#include "game/ov002_battle.h"
#include "game/ov002_saved_slots.h"
#include "game/ov002_areas.h"
#include "game/ov002_duel.h"
#include "game/ov002_card_search.h"

static inline u32 location(u8 player, u8 zone, u16 j)
{
    u16 pos = player | (zone << 8);
    return pos | ((u32)j << 16);
}

/* Where a copy is: player in bits 0-7, area 8-15, index from 16 on. A card saved by the battle has
 * index 0xffff. Returns 0x1000 when the copy is nowhere. */
u32 Ov002_FindCard(u32 copy) {
    Ov002CardWord *card;
    int p, j;
    u32 a,b;
    for (p=0; p<2; p++) {
        for (j=0; j<=FIELD_SLOT; j++) {
            card=&gOv002_Duel.players[p&1].slots[j].card;
            if (card->id && copy == card->index*2+card->player) {
                return location(p, j, 0);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<gOv002_Duel.players[p&1].graveCount; j++) {
            card=&gOv002_Duel.players[p&1].grave[j];
            if (copy==card->index*2+card->player) {
                return location(p, GRAVE, j);
            }
        }
        for (j=0; j<gOv002_Duel.players[p&1].removedCount; j++) {
            card=&gOv002_Duel.players[p&1].removed[j];
            if (copy==card->index*2+card->player) {
                return location(p, REMOVED, j);
            }
        }
        for (j=0; j<gOv002_Duel.players[p&1].deckCount; j++) {
            card=&gOv002_Duel.players[p&1].deck[j];
            if (copy==card->index*2+card->player) {
                return location(p, DECK, j);
            }
        }
        for (j=0; j<gOv002_Duel.players[p&1].extraCount; j++) {
            card=&gOv002_Duel.players[p&1].extra[j];
            if (copy==card->index*2+card->player) {
                return location(p, EXTRA_DECK, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<gOv002_Duel.players[p&1].handCount; j++) {
            card=&gOv002_Duel.players[p&1].hand[j];
            if (copy==card->index*2+card->player) {
                return location(p, HAND, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        card=&gOv002_SavedBattleSlots[p].card;
        if (copy==card->index*2+card->player) {
            a=p==0?gOv002_Battle.player:gOv002_Battle.other;
            b=p==0?gOv002_Battle.slot:gOv002_Battle.otherSlot;
            return location(a, b, 0xffff);
        }
    }
    return 0x1000;
}
