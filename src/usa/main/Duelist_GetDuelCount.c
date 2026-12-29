#include "../game/duelist.h"
#include "../game/system_calls.h"

int Duelist_GetDuelCount(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);
    DuelistState *state = &system->people[person - 1];

    return state->results[0] + state->results[1] + state->results[2];
}
