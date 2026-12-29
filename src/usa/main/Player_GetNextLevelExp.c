#include "../game/player_rewards.h"
#include "../game/story_tables.h"

/* How much experience the player needs for the level after this one; 0 for the highest, 99. */
unsigned int Player_GetNextLevelExp(int level) {
    if (level == 0) {
        return 0;
    }
    if (level >= 99) {
        return 0;
    }
    return gPlayerLevelTable[level - 1].experience;
}
