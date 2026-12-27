#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int func_ov002_0227d18c(int id);
extern int func_ov002_021c9bb4(int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountInGraveByType(int player, int);
extern int Ov002_AiCompareBoards(int player);
extern char data_ov002_022cf098[];

int func_ov002_0228624c(int player, int card) {
    if (func_ov002_0227d18c(card)) {
        return 1;
    }
    if (func_ov002_021c9bb4(player)) {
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
            return *(unsigned int *)(data_ov002_022cf098 + (player & 1) * sizeof(Ov002Player)) < 3;
        case CYBER_JAR:
        case MORPHING_JAR_2:
            return Ov002_AiCompareBoards(player) < 0;
        }
    }
    return 0;
}
