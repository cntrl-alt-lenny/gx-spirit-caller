#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CountInGrave(int side, u32 id);

int Ov002_CanActivateGoodGoblinHousekeeping(Ov002Effect *effect) {
    u32 inGrave;
    u32 deckCount;

    inGrave = Ov002_CountInGrave(effect->player, effect->id);
    deckCount = DUEL.players[effect->player & 1].deckCount;
    return deckCount >= inGrave + 1;
}
