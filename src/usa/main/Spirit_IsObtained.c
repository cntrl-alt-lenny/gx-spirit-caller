#include "../game/player_rewards.h"
#include "../game/system_calls.h"
#include "../game/scene2d.h"

int Spirit_IsObtained(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    return (1 << index) & gSave.anySpirit;
}
