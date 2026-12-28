#include "../game/deck.h"

extern void Recipe_DoNothing(void);
extern void Recipe_SetAvailable(int group, int index, int available);
extern int Save_WriteRecipe(int slot, const NamedDeck *recipe);

int Recipe_Save(int group, int slot, const NamedDeck *recipe) {
    Recipe_DoNothing();
    switch (group) {
    case 0:
        return Save_WriteRecipe(slot, recipe);
    case 1:
        Recipe_SetAvailable(1, slot, 1);
        return 1;
    }
    return 0;
}
