#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

extern int Ov002_CountSlotMatches(int player, int cardId);
extern unsigned int Card_GetIcon(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);

int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountSlotMatches(effect->player, effect->id) - (effect->slot <= FIELD_SLOT) <= 0) {
        return 1;
    }
    if (Card_GetIcon(effect->id) == 4) {
        if (Card_GetType(effect->id) == CARD_TYPE_TRAP) {
            if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player,
                    URIA_LORD_OF_SEARING_FLAMES)) {
                return 1;
            }
        } else {
            if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player,
                    HAMON_LORD_OF_STRIKING_THUNDER)) {
                return 1;
            }
        }
    }
    return 0;
}
