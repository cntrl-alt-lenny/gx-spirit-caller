#include "../game/system_calls.h"

int Duelist_GetDuelsToday(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);

    return system->people[person - 1].duelsToday;
}
