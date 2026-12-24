#include "../game/ov007_core.h"

CardMonster *Ov007_FindMonster(EffectView *view, int card) {
    CardMonster *monster = data_020c95b4;

    card = func_0202bc5c(card);
    while (monster->id >= 0) {
        if (monster->id == card) {
            return monster;
        }
        monster++;
    }
    return 0;
}
