#include "../game/deck.h"
#include "../game/player_rewards.h"
#include "../game/system_calls.h"

struct SavedSystem;

#include "../game/spirit_tables.h"

void PlayerTitle_CheckDuelists(int unusedDuelist) {
    IdList people;
    unsigned int i;

    GetSystemWork();
    people = gPlayerTitleRequiredPeople;
    if (PlayerTitle_IsUnlocked(0x18) != 0) {
        return;
    }
    {
        int result = 0;
        unsigned char *person = people.ids;

        for (i = 0; i < sizeof(people.ids); i++, person++) {
            if (Duelist_GetRecord(Duelist_GetForPerson(*person), result) == 0) {
                return;
            }
        }
    }
    PlayerTitle_Unlock(0x18);
}
