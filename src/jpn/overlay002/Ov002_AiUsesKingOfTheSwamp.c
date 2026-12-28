#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersInHand(int player);

int Ov002_AiUsesKingOfTheSwamp(Ov002Effect *effect) {
    if (Ov002_FindInDeckById(effect->player, POLYMERIZATION) < 0) {
        return 0;
    }
    if (Ov002_AiHasCardInHandOrField(effect->player, POLYMERIZATION) != 0) {
        return 0;
    }
    {
        int onField = Ov002_CountMonsters(effect->player);
        int inHand = Ov002_CountMonstersInHand(effect->player);
        return (onField + inHand) >= 3;
    }
}
