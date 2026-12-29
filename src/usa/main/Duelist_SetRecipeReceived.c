#include "../game/duelist.h"
#include "../game/system_work.h"

void Duelist_SetRecipeReceived(int duelist, unsigned int value) {
    DuelistState *record;
    GetSystemWork();
    record = Duelist_GetState(duelist);
    record->recipeReceived = value & 1;
}
