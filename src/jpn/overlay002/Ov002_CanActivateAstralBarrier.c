#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateAstralBarrier(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous != 0) {
        if (previous->id == effect->id) {
            return 0;
        }
    }
    if (effect->event == EVENT_ATTACK) {
        if (BATTLE.other == effect->player && BATTLE.direct == 0) {
            if (Ov002_CountFaceUpMonstersLinkedToId(BATTLE.other, RING_OF_MAGNETISM) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0;
}
