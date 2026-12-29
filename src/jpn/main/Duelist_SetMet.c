#include "../game/duelist.h"
#include "../game/system_calls.h"

void Duelist_SetMet(int duelist, int met) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);

    system->people[person - 1].met = met;
}
