#include "../game/duelist.h"
#include "../game/system_calls.h"

void Duelist_SetPosition(int duelist, int x, int y) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);
    DuelistState *state = &system->people[person - 1];

    if (duelist == 0) {
        system->playerX = x;
        system->playerY = y;
    } else {
        state->x = x;
        state->y = y;
    }
}
