#include "../game/save_io.h"
#include "../game/deck.h"

int Save_EraseRecipe(int slot) {
    int result = Save_WriteRecipe(slot, 0);

    Recipe_SetAvailable(0, slot, 0);
    return result;
}
