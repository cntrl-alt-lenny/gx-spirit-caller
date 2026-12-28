#include "../game/ov002_field.h"

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountSlotMatches(int player, int cardId);

int Ov002_AiHasCardInHandOrField(int player, int cardId) {
    if (Ov002_CountInHand(player, (u16)cardId) != 0) {
        return 1;
    }
    return Ov002_CountSlotMatches(player, cardId) != 0;
}
