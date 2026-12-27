#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(int id);

int Ov002_FilterOtherHandMonster(int player, int area, int index) {
    int cardId;
    if (player == DUEL.requestPlayer) {
        goto zero;
    }
    if (area != HAND) {
        goto zero;
    }
    cardId = DUEL.players[player & 1].hand[index].id;
    if (Card_IsMonster(cardId)) {
        return PICK_TARGET_MASK;
    }
zero:
    return 0;
}
