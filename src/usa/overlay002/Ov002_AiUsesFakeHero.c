#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(int bit, int code);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Card_IsNeoSpacian(int card);

int Ov002_AiUsesFakeHero(Ov002Effect *effect) {
    if (Ov002_CountInHand(effect->player, ELEMENTAL_HERO_NEOS)) {
        return Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsNeoSpacian) > 0;
    }
    return 0;
}
