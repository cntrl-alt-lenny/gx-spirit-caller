#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

/* Sends request 8 to `player`, unless the other player's deck is empty. */
void Ov002_RequestShowOtherDeck(int player) {
    if (gOv002_Duel.players[(1 - player) & 1].deckCount == 0) {
        return;
    }
    Ov002_StartPlayerRequest(player, 8, 0, 0);
}
