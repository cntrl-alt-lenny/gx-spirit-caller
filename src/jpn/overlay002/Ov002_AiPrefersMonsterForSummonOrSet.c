#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

int Ov002_AiPrefersMonsterForSummonOrSet(int player, int card) {
    if (Ov002_AiIsGraveBenefitCard(card)) {
        return 1;
    }
    if (Ov002_CanSetMonster(player)) {
        switch (card) {
        case MAN_EATER_BUG:
        case HANE_HANE:
        case NIGHT_ASSAILANT:
            return Ov002_CountMonsters(1 - player) > 0;
        case MAGICIAN_OF_FAITH:
            return Ov002_CountInGraveByType(player, CARD_TYPE_SPELL) > 0;
        case MASK_OF_DARKNESS:
            return Ov002_CountInGraveByType(player, CARD_TYPE_TRAP) > 0;
        case SKELENGEL:
        case MORPHING_JAR:
            return DUEL.players[player & 1].handCount < 3;
        case CYBER_JAR:
        case MORPHING_JAR_2:
            return Ov002_AiCompareBoards(player) < 0;
        }
    }
    return 0;
}
