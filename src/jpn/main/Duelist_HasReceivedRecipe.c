#include "../game/system_calls.h"

/* Bit one in the saved duelist record gates the reward roll in StoryEvent_CheckDuelist. */
int Duelist_HasReceivedRecipe(int duelist) {
    char *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    unsigned flags = *(unsigned *)(system + (person - 1) * 24 + 16);

    return (flags << 30) >> 31;
}
