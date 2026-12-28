#include "../game/ov002_turn.h"

/* Deck counts begin at this label, one player record apart. */
extern char gOv002_Duel_DeckCount[];

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

/* Sends request 8 to `player`, unless the other player's deck is empty. */
void Ov002_RequestShowOtherDeck(int player) {
    if (*(int *)((char *)gOv002_Duel_DeckCount + ((1 - player) & 1) * sizeof(Ov002Player)) == 0) {
        return;
    }
    Ov002_StartPlayerRequest(player, 8, 0, 0);
}
