#include "../game/player_rewards.h"
#include "../game/save.h"

int PlayerTitle_IsUnlocked(int title) {
    return gSave.titles[title / 32] & (1 << (title % 32));
}
