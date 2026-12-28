#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);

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
