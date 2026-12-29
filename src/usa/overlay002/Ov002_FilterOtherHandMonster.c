#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_selection.h"

int Ov002_FilterOtherHandMonster(int player, int area, int index) {
    int cardId;
    if (player != DUEL.requestPlayer && area == HAND) {
        cardId = DUEL.players[player & 1].hand[index].id;
        if (Card_IsMonster(cardId)) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
