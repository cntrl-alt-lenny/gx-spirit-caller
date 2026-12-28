/* Record the mail reward for the person shared by this duelist's variants. */
#include "../game/system_work.h"
extern int Duelist_GetPerson(int duelist);

void Duelist_SetPlaceVisible(int duelist, int value) {
    SavedSystem *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    DuelistState *state = &system->people[person - 1];
    state->placeVisible = value;
}
