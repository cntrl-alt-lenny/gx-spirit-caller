#include "../game/duelist.h"
#include "../game/system_calls.h"

DuelistState *Duelist_GetState(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);

    return &system->people[person - 1];
}
