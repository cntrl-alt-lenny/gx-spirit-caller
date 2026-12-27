#include "../game/ov002_duel.h"

struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int a);
extern int Ov002_DealEffectDamage(struct arg *card, int side, int amount);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveDestructionOfDestiny(struct arg *p) {
    int i;
    int n;
    func_ov002_021e2a4c();
    Ov002_SendDeckTopToGrave(p->b0, 3, 0);
    n = 0;
    for (i = 0; i < (data_ov002_022cf08c.players[p->b0 & 1].deckCount >= 3 ? 3 : data_ov002_022cf08c.players[p->b0 & 1].deckCount); i++) {
        if (Card_IsMonster(data_ov002_022cf08c.players[p->b0 & 1].deck[i].id) == 0) {
            Ov002CardWord *e = &data_ov002_022cf08c.players[p->b0 & 1].deck[i];
            if (Ov002_GoesToGrave(e->index * 2 + e->player) != 0) n++;
        }
    }
    Ov002_DealEffectDamage(p, p->b0, n * 1000);
    func_ov002_021e2b6c();
    return 0;
}
