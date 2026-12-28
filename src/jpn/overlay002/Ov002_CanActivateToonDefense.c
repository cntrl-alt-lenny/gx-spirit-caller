#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsToon(int id);
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);
extern int Ov002_GetSlotLevel(int player, int slot);

/* 2 when an attack (with a value other than 0) on the player's face-up Toon of level 4 or lower can
 * be answered, unless a face-up monster of the player has an enabled link from Ring of Magnetism.
 * Otherwise 1 when the card is played (category 0). It never answers another copy of itself. */
int Ov002_CanActivateToonDefense(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous != 0 && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == EVENT_ATTACK && effect->value != 0) {
        int target = BATTLE.other;
        int slot = BATTLE.otherSlot;

        if (target == effect->player && BATTLE.direct == 0) {
            if (Card_IsToon(SLOT(target, slot).card.id) != 0 && SLOT(target, slot).faceUp != 0 &&
                    Ov002_GetSlotLevel(target, slot) <= 4 &&
                    Ov002_CountFaceUpMonstersLinkedToId(target, RING_OF_MAGNETISM) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0;
}
