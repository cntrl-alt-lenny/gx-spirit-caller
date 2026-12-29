#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateGoodGoblinHousekeeping(Ov002Effect *effect) {
    u32 inGrave;
    u32 deckCount;

    inGrave = Ov002_CountInGraveByExactId(effect->player, effect->id);
    deckCount = DUEL.players[effect->player & 1].deckCount;
    return deckCount >= inGrave + 1;
}
