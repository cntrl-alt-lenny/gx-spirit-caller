#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveMillOpponentDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int r = 1;

    switch (effect->id) {
    case NEEDLE_WORM:
        r = 5;
        break;
    case 0x1744:
        r = 2;
        break;
    case 0x19d0:
        r = Ov002_CountInGraveByExactId(effect->player, effect->id);
        break;
    }
    Ov002_SendDeckTopToGrave(1 - effect->player, r, 1);
    return 0;
}
