#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

extern int Ov002_GetSlotDefense(int player, int slot);

/* A monster was summoned to the other side, is face up and has at most 2000 DEF. */
int Ov002_CanActivateSliferTheSkyDragon(Ov002Effect *effect) {
    int player = effect->player;
    Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;

    if (summon->player == player) {
        return 0;
    }
    if (SLOT(summon->player, summon->slot).card.id == 0) {
        return 0;
    }
    if (SLOT(summon->player, summon->slot).faceUp == 0) {
        return 0;
    }
    return Ov002_GetSlotDefense(summon->player, summon->slot) <= 2000;
}
