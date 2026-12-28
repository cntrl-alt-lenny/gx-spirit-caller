#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanSpecialSummon(int player);

int Ov002_CanActivateSummonWithDeckOrList(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (*(int *)(gOv002_Duel_DeckCount + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
        int filter = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
