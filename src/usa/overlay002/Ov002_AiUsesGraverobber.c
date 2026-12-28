#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountInGrave(int side, u32 id);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);

extern const Ov002AiRule gOv002_AiMainPhaseOneCards[];

int Ov002_AiUsesGraverobber(Ov002Effect *effect) {
    Ov002Effect copy = *effect;
    int i = 0;

    if (DUEL.players[effect->player & 1].lifePoints <= 2000) {
        return 0;
    }
    do {
        copy.id = gOv002_AiMainPhaseOneCards[i].cardId;
        if (Card_GetType(copy.id) == 0x16 && Ov002_CountInGrave(1 - effect->player, copy.id) != 0 &&
                gOv002_AiMainPhaseOneCards[i].test(&copy, 0) != 0 && Ov002_CanPlayHandOrSetCard(&copy, 0) != 0) {
            AI_STATE.choice = copy.id;
            return 1;
        }
        i++;
    } while (gOv002_AiMainPhaseOneCards[i].cardId != GRAVEROBBER);
    return 0;
}
