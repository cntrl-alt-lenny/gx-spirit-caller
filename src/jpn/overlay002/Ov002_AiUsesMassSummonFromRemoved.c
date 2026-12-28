#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_AiUsesMassSummonFromRemoved(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int capacity;
    int count;

    count = Ov002_CountListableCards(effect->player, effect->id, 0);
    capacity = Ov002_CountFreeMonsterZones(effect->player);
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, SPELL_ECONOMICS, -1) != 0) {
        if (Ov002_CountActiveCardsOf(1 - effect->player, KING_TIGER_WANGHU, -1) != 0) {
            return 0;
        }
    }
    if (count >= capacity) {
        count = capacity;
    }
    return count >= 2;
}
