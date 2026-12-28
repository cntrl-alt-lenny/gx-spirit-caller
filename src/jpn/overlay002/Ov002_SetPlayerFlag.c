#include "../game/ov002_battle.h"

extern char gOv002_Duel_PlayerFlags[];

#define PLAYER_FLAGS(player) (*(u32 *)(gOv002_Duel_PlayerFlags + PLAYER_OFFSET(player)))

void Ov002_SetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != 0) {
        PLAYER_FLAGS(player) |= 1 << bit;
    } else {
        PLAYER_FLAGS(player) &= ~(1 << bit);
    }
}
