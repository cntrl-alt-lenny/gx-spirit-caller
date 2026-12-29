#include "../game/deck.h"
#include "../game/player_rewards.h"

void PlayerTitle_CheckRecipes(void) {
    int index;

    if (PlayerTitle_IsUnlocked(9) != 0) {
        return;
    }
    for (index = 0; index < 32; index++) {
        if (index == 22 || index == 23) {
            continue;
        }
        if (Recipe_IsAvailable(1, index) == 0) {
            return;
        }
    }
    PlayerTitle_Unlock(9);
}
