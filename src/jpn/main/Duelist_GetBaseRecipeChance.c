#include "../game/duelist.h"
#include "../game/system_work.h"

struct SavedSystem;

int Duelist_GetBaseRecipeChance(int duelist) {
    const CharParam *entry;
    (void)GetSystemWork();
    entry = &gDuelistParams[duelist];
    return entry->recipeChance;
}
