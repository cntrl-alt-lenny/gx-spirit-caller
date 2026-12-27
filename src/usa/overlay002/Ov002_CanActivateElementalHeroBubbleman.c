#include "../game/ov002_duel.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountFieldCardsIncludingBattle(int player);

typedef struct {
    unsigned short h0;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short rest : 10;
    unsigned short pad : 6;
    unsigned short val : 9;
    unsigned short rest2 : 1;
} Arg;

int Ov002_CanActivateElementalHeroBubbleman(Arg *p) {
    unsigned int side = p->side;
    if (data_ov002_022cf08c.players[side & 1].deckCount < 2) return 0;
    if (data_ov002_022cf08c.phase != 0) {
        if (Ov002_CountActiveCardsOf(1 - side, 0x178b, -1) != 0) return 0;
    }
    {
        unsigned int s2 = p->side;
        Ov002Slot *s;
        int r;
        if (data_ov002_022cf08c.players[s2 & 1].handCount != 0) return 0;
        s = &data_ov002_022cf08c.players[s2 & 1].slots[p->idx];
        r = Ov002_CountFieldCardsIncludingBattle(s2);
        return r == (s->card.player + (s->card.index << 1) == p->val);
    }
}
