#include "../game/deck.h"

extern void func_02008bf4(void);
extern int Save_EraseRecipe(int slot);
extern void Recipe_SetAvailable(int group, int index, int available);

int Recipe_Delete(int group, int slot) {
    func_02008bf4();
    switch (group) {
    case 0:
        return Save_EraseRecipe(slot);
    case 1:
        Recipe_SetAvailable(1, slot, 0);
        return 1;
    default:
        return 0;
    }
}
