#include "../game/ov006_core.h"

/* Returns 0 when the card has no model. */
CardMonster *Ov006_FindCardModel(ModelView *view, int card) {
    CardMonster *monster = gCardModels.entries;

    card = Card_GetMonsterVisualId(card);
    while (monster->id >= 0) {
        if (monster->id == card) {
            return monster;
        }
        monster++;
    }
    return 0;
}
