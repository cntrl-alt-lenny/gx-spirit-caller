#include "game/system_work.h"

struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

int Duelist_GetBaseRecipeChance(int duelist) {
    const CharParam *entry;
    (void)GetSystemWork();
    entry = &gDuelistParams[duelist];
    return entry->recipeChance;
}
