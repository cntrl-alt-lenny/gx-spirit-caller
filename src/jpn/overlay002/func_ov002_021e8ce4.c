#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short field:5; unsigned short rest:10; unsigned short pad:6; unsigned short tag:9; unsigned short rest2:1; } Card;

extern int func_ov002_021c1e10(Card *, int, int);
extern int func_ov002_021c1fa4(Card *, int, int, int);
extern int func_ov002_021c1d64(Card *, int, int);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021c8390(int, int);
extern int func_ov002_021c83c8(int, int);
extern int func_0202b89c(int);
extern int func_0202e274(int);
/* This original caller also supplies the unused card id in r0. */
extern int func_0202e28c(int unused0);
int func_ov002_021e8ce4(Card *self, int player, int idx) {
    int id;
    id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (idx >= 5) return 0;
    if (id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1fa4(self, player, idx, 0) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    switch (self->id) {
    case 0x119a: return func_ov002_021c8860(player, idx) == 1;
    case 0x14c5: {
        int side = self->side;
        int slot = self->field;
        int tag = self->tag;
        Ov002Slot *s = &data_ov002_022cf08c.players[side & 1].slots[slot];
        int value;
        if (tag != s->card.index * 2 + s->card.player) value = func_0202b89c(data_ov002_022cf08c.records[tag].id);
        else value = func_ov002_021c8390(side, slot);
        return func_ov002_021c83c8(player, idx) <= value;
    }
    case 0x1b63: return func_0202e274(id);
    case 0x1b64: return func_0202e28c(id);
    }
    return 1;
}
