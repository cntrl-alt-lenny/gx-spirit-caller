#include "../game/ov002_chain.h"
#include "../game/ov002_request.h"

int Ov002_ResolveElementalHeroAquaNeos(Ov002Effect *effect) {
    int other;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        other = 1 - effect->player;
        if (DUEL.players[other & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandIndexOrRemoval(other, 0);
        return 0x7f;
    case 0x7f:
        other = 1 - effect->player;
        Ov002_DestroyHandCard(other, DUEL.replyValues[0],
                &DUEL.players[other & 1].hand[DUEL.replyValues[0]], 1);
        return 0;
    }
    return 0;
}
