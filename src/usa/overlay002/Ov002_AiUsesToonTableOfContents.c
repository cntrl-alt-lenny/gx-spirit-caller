#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);
extern int func_020311b4(int id);

int Ov002_AiUsesToonTableOfContents(Ov002Effect *effect) {
    int i;

    if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player, TOON_WORLD) != 0) {
        return 1;
    }
    if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player, EXODIA_THE_FORBIDDEN_ONE) != 0) {
        return 1;
    }
    for (i = 0; i <= FIELD_SLOT; i++) {
        char *slot_row = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player) + i * 20;
        unsigned int id = ((Ov002CardWord *)(slot_row + 0x30))->id;
        if (id != 0 && *(unsigned short *)(slot_row + 0x38) != 0) {
            if (func_020311b4(id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
