#include "../game/player_rewards.h"
#include "../game/scene2d.h"

void Closet_AddItem(int bit) {
    (void)GetSystemWork();
    gSave.clothesAndDisks |= 1 << bit;
}
