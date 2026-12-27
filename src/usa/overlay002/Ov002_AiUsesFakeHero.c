#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(unsigned int bit, unsigned int code);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_0202f3dc(int card);

int Ov002_AiUsesFakeHero(Ov002Effect *effect) {
    if (Ov002_CountInHand(effect->player, ELEMENTAL_HERO_NEOS)) {
        return Ov002_CountFaceUpMonstersWhere(effect->player, func_0202f3dc) > 0;
    }
    return 0;
}
