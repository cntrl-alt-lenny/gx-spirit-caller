#include "../game/ov002_player_fields.h"
#include "../game/ov002_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

extern int Card_HasSameName(int first, int second);

/* Moves the first card of that name from the deck to the slot, face up. Returns 0 if none is
 * there. */
int Ov002_PlaceDeckCardByName(int player, int cardId, int slot) {
    int i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Card_HasSameName(DUEL.players[player & 1].deck[i].id, cardId)) {
            Ov002_QueueMoveCopyToSlot(player, DECK, COPY(DUEL.players[player & 1].deck[i]), player,
                    slot, 1, 0);
            return 1;
        }
    }
    return 0;
}
