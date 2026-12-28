#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_AiIsGraveBenefitCard(int id);
extern int Ov002_CanSetMonster(int arg0);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_AiCompareBoards(int player);
extern char gOv002_HandCounts[];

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
            return *(unsigned int *)(gOv002_HandCounts + (player & 1) * sizeof(Ov002Player)) < 3;
        case CYBER_JAR:
        case MORPHING_JAR_2:
            return Ov002_AiCompareBoards(player) < 0;
        }
    }
    return 0;
}
