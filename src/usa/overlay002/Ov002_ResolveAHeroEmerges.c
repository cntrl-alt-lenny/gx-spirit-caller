#include "../game/ov002_duel.h"

struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
extern char data_ov002_022ce1a8[];

extern int Card_IsMonster(int x);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_DiscardHandCard(void *arg0, int arg1, int arg2);
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveAHeroEmerges(struct Self *self) {
    int slot;
    int card;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(self->side)) return 0;
        if (!Ov002_CanSpecialSummon(self->side)) return 0;
        if (!data_ov002_022cf08c.players[self->side & 1].handCount) return 0;
        func_ov002_0226aea4(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        slot = data_ov002_022cf08c.replyValues[0];
        card = data_ov002_022cf08c.players[self->side & 1].hand[slot].id;
        if (Card_IsMonster(card) && func_ov002_021ca360(self->side, card)) {
            func_ov002_0227acc8(self->side, &data_ov002_022cf08c.players[self->side & 1].hand[slot], 1, 0);
        } else {
            Ov002_DiscardHandCard((void *)self->side, slot, 0);
        }
        return 0;
    }
    return 0;
}
