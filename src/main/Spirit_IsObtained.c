#include "game/player_rewards.h"
#include "game/spirit_tables.h"
#include "game/system_calls.h"
#include "game/scene2d.h"

int Spirit_IsObtained(int duelist) {
    int index = Duelist_GetPerson(duelist) - FIRST_SPIRIT_PERSON;

    return (1 << index) & gSave.anySpirit;
}
