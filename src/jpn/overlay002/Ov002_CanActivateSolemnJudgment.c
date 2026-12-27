#include "../game/ov002_duel.h"

struct F2498_H {
    u16 b0 : 1;
    u16 f1 : 5;
    u16 f6 : 6;
    u16 f12 : 2;
    u16 rest : 2;
};

struct F2498_W {
    unsigned int lo : 9;
    unsigned int player : 1;
    unsigned int idx : 4;
    unsigned int rest : 18;
};

struct F2498_Self {
    u16 f0;
    struct F2498_H h;
    char pad[16];
    struct F2498_W w;
};

extern int Card_IsMonster(int id);
extern int IsValue12D3Or147E(int card);

int Ov002_CanActivateSolemnJudgment(struct F2498_Self *self, struct F2498_Self *p) {
    unsigned int k;
    if (p != 0) {
        if (Card_IsMonster(p->f0) != 0) return 0;
        if (p->h.f1 > 10) return 0;
        if (p->h.f12 != 0) return 0;
        return IsValue12D3Or147E(p->f0) == 0;
    }
    k = self->h.f6;
    if (k != 0x1f && k != 0x20 && k != 0x21) goto end;
    if (data_ov002_022cf08c.players[self->w.player & 1].slots[self->w.idx].card.id != 0) return 1;
end:
    return 0;
}
