#include "../game/system_calls.h"

int Duelist_GetRecord(int duelist, int result) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);

    return system->people[person - 1].results[result];
}
