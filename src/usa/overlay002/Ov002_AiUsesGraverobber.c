#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountInGrave(int side, int id);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, int other);

extern const Ov002AiRule data_ov002_022c93f8[];

int Ov002_AiUsesGraverobber(Ov002Effect *effect) {
    Ov002Effect copy = *effect;
    int i = 0;

    if (DUEL.players[effect->player & 1].lifePoints <= 2000) {
        return 0;
    }
    do {
        copy.id = data_ov002_022c93f8[i].cardId;
        if (Card_GetType(copy.id) == 0x16 && Ov002_CountInGrave(1 - effect->player, copy.id) != 0 &&
                data_ov002_022c93f8[i].test(&copy, 0) != 0 && Ov002_CanPlayHandOrSetCard(&copy, 0) != 0) {
            AI_STATE.choice = copy.id;
            return 1;
        }
        i++;
    } while (data_ov002_022c93f8[i].cardId != GRAVEROBBER);
    return 0;
}
