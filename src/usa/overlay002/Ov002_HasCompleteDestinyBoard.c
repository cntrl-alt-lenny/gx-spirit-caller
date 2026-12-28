#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);

int Ov002_HasCompleteDestinyBoard(int player) {
    if (Ov002_CountActiveCardsOf(player, DESTINY_BOARD, -1) == 0) {
        return 0;
    }
    if (Ov002_FindFaceUpSpellOrTrap(player, SPIRIT_MESSAGE_I) < 0) {
        return 0;
    }
    if (Ov002_FindFaceUpSpellOrTrap(player, SPIRIT_MESSAGE_N) < 0) {
        return 0;
    }
    if (Ov002_FindFaceUpSpellOrTrap(player, SPIRIT_MESSAGE_A) < 0) {
        return 0;
    }
    return Ov002_FindFaceUpSpellOrTrap(player, SPIRIT_MESSAGE_L) >= 0;
}
