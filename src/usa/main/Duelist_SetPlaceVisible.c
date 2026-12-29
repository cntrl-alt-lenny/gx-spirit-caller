/* Record the mail reward for the person shared by this duelist's variants. */
#include "../game/duelist.h"
#include "../game/system_calls.h"
#include "../game/system_work.h"

void Duelist_SetPlaceVisible(int duelist, int value) {
    SavedSystem *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    DuelistState *state = &system->people[person - 1];
    state->placeVisible = value;
}
