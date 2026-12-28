#include "game/system_calls.h"

extern const CharParam gDuelistParams[];
extern int Duelist_GetDuelCount(int duelist);
extern int Spirit_GetEffect(int id);

/* The recipe comes when a roll of 0 to 100 is below the result. Each duel against the duelist adds
 * two. */
int Duelist_GetRecipeRewardChance(int duelist) {
    const CharParam *param = &gDuelistParams[duelist];
    int duels;

    GetSystemWork();
    duels = Duelist_GetDuelCount(duelist);
    return param->recipeChance + duels * 2 + Spirit_GetEffect(8);
}
