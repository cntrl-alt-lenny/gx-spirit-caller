#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_selection.h"

extern unsigned int Card_GetType(int id);

int Ov002_AiUsesGraverobber(Ov002Effect *effect) {
    Ov002Effect copy = *effect;
    int i = 0;

    if (DUEL.players[effect->player & 1].lifePoints <= 2000) {
        return 0;
    }
    do {
        copy.id = gOv002_AiMainPhaseOneCards[i].card;
        if (Card_GetType(copy.id) == 0x16 && Ov002_CountInGraveByExactId(1 - effect->player, copy.id) != 0 &&
                gOv002_AiMainPhaseOneCards[i].function(&copy, 0) != 0 && Ov002_CanPlayHandOrSetCard(&copy, 0) != 0) {
            AI_STATE.choice = copy.id;
            return 1;
        }
        i++;
    } while (gOv002_AiMainPhaseOneCards[i].card != GRAVEROBBER);
    return 0;
}
