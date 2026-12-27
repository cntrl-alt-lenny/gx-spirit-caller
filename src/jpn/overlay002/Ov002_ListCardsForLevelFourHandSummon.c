#include "../game/ov002_effect_steps.h"

extern int func_ov002_021c37e4(int side, int copy);
extern int func_ov002_021ca360(int player, int id);

void Ov002_ListCardsForLevelFourHandSummon(int player, int unusedEffectId, int filter) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[filter];
    int id = card->id;

    if (func_ov002_021c37e4(player, COPY_AT(card)) != 4) {
        return;
    }
    if (func_ov002_021ca360(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
