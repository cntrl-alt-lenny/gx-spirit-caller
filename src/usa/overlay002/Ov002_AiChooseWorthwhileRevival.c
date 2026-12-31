#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "game/ov002_decision_cards.h"
#include "../game/card_data.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetFlipKind(int id);

int Ov002_AiChooseWorthwhileRevival(Ov002Effect *effect) {
    int id;
    int score;
    int opposingAttack, opposingDefence;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0 &&
            Ov002_AiShouldAvoidListCard(effect->id, CARD_LIST.chosen) == 0) {
        id = Ov002_GetChosenListCard()->id;
        switch (effect->id) {
        case SILENT_FIEND:
        case FULFILLMENT_OF_THE_CONTRACT:
            score = Card_GetDefence(id);
            break;
        case BOOK_OF_LIFE:
        case RE_FUSION: {
            int bestStat;
            if (Card_GetAttack(id) > Card_GetDefence(id)) {
                bestStat = Card_GetAttack(id);
            } else {
                bestStat = Card_GetDefence(id);
            }
            score = bestStat;
            break;
        }
        default:
            score = Card_GetAttack(id);
            break;
        }
        Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &opposingAttack, &opposingDefence, 0);
        if ((score > 1700 && score >= (opposingAttack > opposingDefence ? opposingAttack
                                                                        : opposingDefence) - 500) ||
                (score > 1000 && Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0)) {
            return 1;
        }
    }
    return 0;
}
