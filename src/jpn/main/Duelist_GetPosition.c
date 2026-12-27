#include "../game/system_calls.h"

void Duelist_GetPosition(int duelist, int *x, int *y) {
    SavedSystem *system = SAVED_SYSTEM();

    if (duelist == 0) {
        *x = system->playerX;
        *y = system->playerY;
    } else {
        DuelistState *state = &system->people[Duelist_GetPerson(duelist) - 1];

        *x = state->x;
        *y = state->y;
    }
}
