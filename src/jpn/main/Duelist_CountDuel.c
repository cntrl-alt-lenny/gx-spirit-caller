#include "../game/duelist.h"
#include "../game/system_calls.h"

/* Counts a duel for the duelist's day, and the duels since the last spirit. Duel_RunScene calls it
 * for a duelist with a number, not after link duels or puzzles. */
void Duelist_CountDuel(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    DuelistState *state = &system->people[Duelist_GetPerson(duelist) - 1];

    Duelist_GetDuelsToday(duelist);
    system->lastOpponent = duelist;
    state->duelsToday++;
    if (Duelist_IsSpirit(duelist)) {
        system->spiritDuelDay = system->day;
        system->duelsSinceSpirit = 0;
        system->duelledSpirit = 1;
    } else {
        u32 count = system->duelsSinceSpirit + 1;

        if (count > 255) {
            system->duelsSinceSpirit = 255;
        } else {
            system->duelsSinceSpirit = count;
        }
    }
    system->storyChosen = 0;
}
