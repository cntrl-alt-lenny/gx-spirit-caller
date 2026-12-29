#include "../game/duelist.h"
#include "../game/system_calls.h"

/* Bit one in the saved duelist record gates the reward roll in StoryEvent_CheckDuelist. */
int Duelist_HasReceivedRecipe(int duelist) {
    SavedSystem *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);

    return system->people[person - 1].recipeReceived;
}
