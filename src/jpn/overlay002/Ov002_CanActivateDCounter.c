#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsDestinyHero(int id);

/* Answers an attack on a face-up Destiny Hero of the effect's own side. */
int Ov002_CanActivateDCounter(Ov002Effect *effect) {
    if (effect->event == EVENT_ATTACK) {
        int player = effect->player;
        int target = BATTLE.other;
        int slot = BATTLE.otherSlot;

        if (target == player && BATTLE.direct == 0 &&
                Card_IsDestinyHero(Ov002_GetSlotCardId(target, slot)) != 0 &&
                SLOT(target, slot).faceUp != 0) {
            return 1;
        }
    }
    return 0;
}
