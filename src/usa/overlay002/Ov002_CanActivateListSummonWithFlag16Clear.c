#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateListSummonWithFlag16Clear(Ov002Effect *effect, Ov002Effect *previous) {
    u32 flags = SLOT(effect->player, PLAYER_EFFECTS).flags;

    if ((flags >> 16) & 1) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
