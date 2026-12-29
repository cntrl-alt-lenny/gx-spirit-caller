#include "../game/ov002_effect.h"

int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot, int check)
{
    Ov002Effect effect = {0};
    effect.player = 1 - player;
    effect.id = cardId;
    effect.slot = (u16)sourceSlot;
    effect.category = 0;
    return Ov002_CanEffectDestroySlot(&effect, player, slot, check);
}
