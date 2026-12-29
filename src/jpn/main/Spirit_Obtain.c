#include "../game/card_properties.h"
#include "../game/player_rewards.h"
#include "../game/system_calls.h"
#include "../game/scene2d.h"
#include "../game/spirit_tables.h"

void Spirit_Obtain(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    gSave.anySpirit |= 1 << index;
    Card_GiveWithData(gSpiritCardIds[index], 1);
}
