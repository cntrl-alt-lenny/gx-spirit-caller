#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
int Ov002_ResolveFullSalvo(Ov002Effect *self) {
    unsigned int idx;
    Ov002CardWord *row;
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.count = 0;
    case 0x7f:
        idx = self->player;
        if (gOv002_Duel.players[idx & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(idx, gOv002_Duel.players[idx & 1].hand, 0);
            row = gOv002_Duel.players[self->player & 1].hand;
            if (Ov002_GoesToGrave(row->index * 2 + row->player) != 0) {
                gOv002_Chain.count++;
            }
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_DealEffectDamage(self, 1 - self->player,gOv002_Chain.count * 200);
        return 0;
    }
    return 0;
}
