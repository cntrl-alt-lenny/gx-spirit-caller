#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"

extern char gOv002_Duel_PlayerFlags[];

#define PLAYER_FLAGS(player) (gOv002_Duel.players[(player) & 1].slots[PLAYER_EFFECTS].flags)

void Ov002_SetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != 0) {
        PLAYER_FLAGS(player) |= 1 << bit;
    } else {
        PLAYER_FLAGS(player) &= ~(1 << bit);
    }
}
