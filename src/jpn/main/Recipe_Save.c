#include "../game/deck.h"

extern void func_02008bf4(void);
extern void Recipe_SetAvailable(int group, int index, int available);
extern int Save_WriteRecipe(int slot, NamedDeck *recipe);

int Recipe_Save(int group, int slot, NamedDeck *recipe) {
    func_02008bf4();
    switch (group) {
    case 0:
        return Save_WriteRecipe(slot, recipe);
    case 1:
        Recipe_SetAvailable(1, slot, 1);
        return 1;
    }
    return 0;
}
