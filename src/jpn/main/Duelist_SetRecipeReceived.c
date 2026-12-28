#include "../game/system_work.h"

extern DuelistState *Duelist_GetState(int duelist);

void Duelist_SetRecipeReceived(int duelist, unsigned int value) {
    DuelistState *record;
    GetSystemWork();
    record = Duelist_GetState(duelist);
    record->recipeReceived = value & 1;
}
