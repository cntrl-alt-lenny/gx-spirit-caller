#include "../game/deck.h"

#include "../game/save_io.h"

struct NamedDeck;

void Save_FindRecipes(void) {
    unsigned int *available;
    int i;
    NamedDeck recipe;

    available = gSave.recipes[0];
    i = 0;
    available[1] = 0;
    available[0] = 0;
    for (; i < SAVE_RECIPES; i++) {
        if (Save_ReadRecipe(i, &recipe)) {
            available[i / 32] |= 1u << (i % 32);
        }
    }
}
