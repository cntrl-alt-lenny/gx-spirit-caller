#include "../game/system_calls.h"

extern int Duelist_GetDuelCount(int duelist);
extern int Spirit_GetEffect(int id);
extern const CharParam gDuelistParams[];

/* The place is told when a roll of 0 to 100 is below the result. 0 for a duelist whose base is 0;
 * for the others each duel against them adds one, up to 100 in all. */
int Duelist_GetPlaceRevealChance(int duelist) {
    const CharParam *param;
    s8 chance;

    GetSystemWork();
    param = &gDuelistParams[duelist];
    chance = param->placeChance;
    if (chance == 0) {
        return 0;
    }
    if (chance + Duelist_GetDuelCount(duelist) + Spirit_GetEffect(11) >= 100) {
        return 100;
    }
    return chance + Duelist_GetDuelCount(duelist) + Spirit_GetEffect(11);
}
