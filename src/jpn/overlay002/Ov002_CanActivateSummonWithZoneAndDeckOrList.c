#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf09c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, int);

int Ov002_CanActivateSummonWithZoneAndDeckOrList(Ov002Effect *effect, int context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    u16 locationFlags = effect->locationFlags;
    int sourcePlayer = (int)(((unsigned int)(locationFlags << 31)) >> 31) & 1;
    int playerOffset = sourcePlayer * (int)sizeof(Ov002Player);
    int count = *(int *)((char *)data_ov002_022cf09c + playerOffset);

    if (count != 0 && effect->id != 0x1741) {
        goto ret1;
    }
    {
        int r = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, r) == 0) {
            return 0;
        }
    }
ret1:
    return 1;
}
