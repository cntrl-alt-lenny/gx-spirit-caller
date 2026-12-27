#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf09c[];

void Ov002_ListCardsForOpponentDeckTop(int player, int unusedEffectId, int unusedFilter) {
    int opp = 1 - player;

    if (*(int *)((char *)data_ov002_022cf09c + (opp & 1) * (int)sizeof(Ov002Player)) == 0) {
        return;
    }
    Ov002_AddToCardList(opp, DECK, 0);
}
