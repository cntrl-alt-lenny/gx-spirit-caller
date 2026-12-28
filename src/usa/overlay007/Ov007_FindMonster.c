#include "../game/ov007_core.h"

CardMonster *Ov007_FindMonster(EffectView *view, int card) {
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
