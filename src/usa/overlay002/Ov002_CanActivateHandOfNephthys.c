#include "../game/ov002_chain.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* The player may Special Summon and tribute this monster. */
int Ov002_CanActivateHandOfNephthys(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanTribute(effect->player, effect->player, effect->slot) != 0;
}
