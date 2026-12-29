#include "../game/ov002_card_search.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
/* Ov002_IsHandOpen: indexed-table bit read (unsigned >> for lsr). */
extern char gOv002_Duel_PlayerFlags[];
int Ov002_IsHandOpen(int a0) {
    return (gOv002_Duel.players[a0 & 1].slots[PLAYER_EFFECTS].flags >> 1) & 1;
}
