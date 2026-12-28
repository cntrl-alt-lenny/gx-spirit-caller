#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanActivateUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateUnionOrMainPhaseOneOption(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->slot >= FIRST_BACK_ROW && TURN.phase == MAIN_PHASE_1) {
        if (Ov002_CountActiveCards(MASK_OF_RESTRICT) == 0) {
            return 2;
        }
    }
    return Ov002_CanActivateUnionEquipOrSummon(effect, previous);
}
