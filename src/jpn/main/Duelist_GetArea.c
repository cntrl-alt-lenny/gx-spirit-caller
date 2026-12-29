#include "../game/duelist.h"
#include "../game/system_calls.h"

u32 Duelist_GetArea(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);
    DuelistState *state = &system->people[person - 1];

    if (duelist != 0) {
        return state->area;
    }
    return system->area;
}
