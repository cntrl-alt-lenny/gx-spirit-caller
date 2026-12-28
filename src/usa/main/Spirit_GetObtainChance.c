#include "../game/system_calls.h"

extern int Duelist_GetDuelCount(int duelist);
extern const CharParam gDuelistParams[];

/* The spirit joins when a roll of 0 to 100 is below the result. Every two duels against it add
 * one. */
int Spirit_GetObtainChance(int duelist) {
    int duels;
    const CharParam *param;

    GetSystemWork();
    duels = Duelist_GetDuelCount(duelist);
    param = &gDuelistParams[duelist];
    return param->spiritChance + (duels >> 1);
}
