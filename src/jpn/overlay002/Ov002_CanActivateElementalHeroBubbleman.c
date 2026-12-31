#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateElementalHeroBubbleman(Ov002Effect *p) {
    unsigned int side = p->player;
    if (gOv002_Duel.players[side & 1].deckCount < 2) {
        return 0;
    }
    if (gOv002_Duel.phase != 0) {
        if (Ov002_CountActiveCardsOf(1 - side, PROTECTOR_OF_THE_SANCTUARY, -1) != 0) {
            return 0;
        }
    }
    {
        unsigned int s2 = p->player;
        Ov002Slot *s;
        int r;
        if (gOv002_Duel.players[s2 & 1].handCount != 0) {
            return 0;
        }
        s = &gOv002_Duel.players[s2 & 1].slots[p->slot];
        r = Ov002_CountFieldCardsIncludingBattle(s2);
        return r == (s->card.player + (s->card.index << 1) == p->copy);
    }
}
