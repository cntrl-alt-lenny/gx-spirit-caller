#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsNegationException12D3Or147E(int card);

int Ov002_CanActivateRoyalOppression(Ov002Effect *a, Ov002Effect *b) {
    if (b) {
        if (!Card_IsNegationException12D3Or147E(b->id) && Ov002_IsSpecialSummonEffect(b)) {
            if (gOv002_Duel.players[(a->player ^ a->swapPlayer) & 1].lifePoints > 800) {
                return 2;
            }
        }
    } else {
        switch (a->event) {
        case 31:
        case 32:
            return 0;
        case 33: {
            unsigned int owner = a->eventPlayer;

            unsigned int slot = a->eventSlot;
            if (gOv002_Duel.players[owner & 1].slots[slot].card.id) {
                if (gOv002_Duel.players[(a->player ^ a->swapPlayer) & 1].lifePoints > 800) {
                    return 2;
                }
            }
            return 0;
        }
    }
    }
    return a->category != 3;
}
