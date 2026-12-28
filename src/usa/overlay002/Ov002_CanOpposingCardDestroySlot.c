#include "../game/ov002_effect.h"

extern int func_ov002_021c1fa4(Ov002Effect *card, int side, int slot, int check);

int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot, int check)
{
    Ov002Effect effect = {0};
    effect.player = 1 - player;
    effect.id = cardId;
    effect.slot = (u16)sourceSlot;
    effect.category = 0;
    return func_ov002_021c1fa4(&effect, player, slot, check);
}
