#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { Ov002CardWord card; char pad[16]; } Row;

extern Row gOv002_SavedBattleSlots[];
extern int gOv002_Battle[];
static inline u32 location(u8 player, u8 zone, u16 j)
{
    u16 pos = player | (zone << 8);
    return pos | ((u32)j << 16);
}

u32 Ov002_FindCard(u32 copy) {
    Ov002CardWord *card;
    int p, j;
    u32 a,b;
    for (p=0; p<2; p++) {
        for (j=0; j<=FIELD_SLOT; j++) {
            card=&data_ov002_022cf08c.players[p&1].slots[j].card;
            if (card->id && copy == card->index*2+card->player) {
                return location(p, j, 0);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf08c.players[p&1].graveCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].grave[j];
            if (copy==card->index*2+card->player) {
                return location(p, GRAVE, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].removedCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].removed[j];
            if (copy==card->index*2+card->player) {
                return location(p, REMOVED, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].deckCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].deck[j];
            if (copy==card->index*2+card->player) {
                return location(p, DECK, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].extraCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].extra[j];
            if (copy==card->index*2+card->player) {
                return location(p, EXTRA_DECK, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf08c.players[p&1].handCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].hand[j];
            if (copy==card->index*2+card->player) {
                return location(p, HAND, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        card=&gOv002_SavedBattleSlots[p].card;
        if (copy==card->index*2+card->player) {
            a=p==0?gOv002_Battle[0]:gOv002_Battle[1];
            b=p==0?gOv002_Battle[7]:gOv002_Battle[8];
            return location(a, b, 0xffff);
        }
    }
    return 0x1000;
}
