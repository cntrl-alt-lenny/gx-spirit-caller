#include "../game/ov002_duel.h"

typedef struct { u32 index:9; u32 side:1; u32 pad:7; u32 active:1; u32 rest:14; } Packed;
typedef struct {
    u16 pad0;
    u16 side:1; u16 pad1:5; u16 kind:6; u16 pad2:4;
    unsigned char pad3[0x10];
    Packed card;
} Self;

extern char data_ov002_022ce1a8[];
extern Packed data_ov002_022ce7a4[];

extern unsigned int func_0202b854(int id);
extern int func_0202ea74(int id);
int func_ov002_0220ca60(Self *self) {
    unsigned int i; int id;
    char *p;
    Packed *card; int best = 0;
    if (self->kind != 0x1b) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].deckCount == 0) return 0;
    p = data_ov002_022ce1a8;
    i = 0;
    if (*(u32 *)(data_ov002_022ce1a8 + 0x5d4) > i) {
    card = data_ov002_022ce7a4;
    do {
        if ((unsigned char)p[0x5dc] == 0x1b) {
            id = data_ov002_022cf08c.records[card->index].id;
            if (card->side == self->side && card->active && func_0202ea74(id) && best <= (int)func_0202b854(id)) {
                best = func_0202b854(id);
            }
        }
        i++; p++; card++;
    } while (i < *(u32 *)(data_ov002_022ce1a8 + 0x5d4));
    }
    if (best != 0) {
        if (best == (int)func_0202b854(data_ov002_022cf08c.records[self->card.index].id)) return 1;
    }
    return 0;
}
