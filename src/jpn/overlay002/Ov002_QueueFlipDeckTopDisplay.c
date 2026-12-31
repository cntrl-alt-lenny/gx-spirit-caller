#include "../game/ov002_duel.h"
#include "game/ov002_command_ids.h"

#include "ov002_core.h"

/* Only queue the display if the deck contains a card. */
void Ov002_QueueFlipDeckTopDisplay(int player) {
    if (gOv002_Duel.players[player & 1].deckCount == 0) {
        return;
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_DECK_TOP_DISPLAY),
            0xD, 0, 0);
}
