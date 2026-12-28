#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"
#include "game/card_ids.h"

extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);

int Ov002_CanActivateOverpoweringEye(Ov002Effect *effect) {
    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    return Ov002_CountFaceUpMonstersLinkedToId(1 - effect->player, RING_OF_MAGNETISM) == 0;
}
