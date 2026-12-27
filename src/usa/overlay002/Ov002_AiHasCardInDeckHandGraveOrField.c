#include "../game/ov002_field.h"

extern int Ov002_CountInDeck(int self, unsigned short cardId);
extern int Ov002_CountInHand(int player, unsigned short cardId);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CountSlotMatches(int self, int cardId);

int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId) {
    if (Ov002_CountInDeck(player, (unsigned short)cardId)) {
        return 1;
    }
    if (Ov002_CountInHand(player, (unsigned short)cardId)) {
        return 1;
    }
    if (Ov002_CountInGrave(player, cardId)) {
        return 1;
    }
    return Ov002_CountSlotMatches(player, cardId) != 0;
}
