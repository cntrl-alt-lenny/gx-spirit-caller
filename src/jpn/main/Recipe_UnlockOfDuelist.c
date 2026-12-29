#include "../game/deck.h"
#include "../game/system_calls.h"

int Recipe_UnlockOfDuelist(int duelist) {
    int index;

    index = Recipe_GetNumberOfPerson(Duelist_GetPerson(duelist)) - 1;
    if (index < 0) {
        return 0;
    }
    if (Recipe_IsAvailable(1, index) != 0) {
        return 0;
    }
    Recipe_SetAvailable(1, index, 1);
    return 1;
}
