#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesGearGolemTheMovingFortress(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_PassesAttackRestrictions(effect->player, effect->slot, 1) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(LEVEL_LIMIT_AREA_B) != 0) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return DUEL.players[(1 - effect->player) & 1].lifePoints < 2000;
}
