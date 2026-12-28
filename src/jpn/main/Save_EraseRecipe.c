#include "../game/deck.h"

extern int Save_WriteRecipe(int slot, const NamedDeck *recipe);
extern void Recipe_SetAvailable(int group, int index, int available);

int Save_EraseRecipe(int slot) {
    int result = Save_WriteRecipe(slot, 0);

    Recipe_SetAvailable(0, slot, 0);
    return result;
}
