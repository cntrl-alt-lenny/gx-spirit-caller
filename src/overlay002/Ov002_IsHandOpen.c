#include "game/ov002_player_fields.h"
#include "game/ov002_card_search.h"
#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

/* Bit 1 of the player's flags: the hand is shown to the other side. */
int Ov002_IsHandOpen(int player) {
    return (gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags >> PLAYER_HAND_OPEN_BIT) &
            1;
}
