#include "game/ov007_core.h"

CardMonster *Ov007_FindMonster(EffectView *view, int card) {
    CardMonster *monster = data_020c9694;

    card = func_0202bcb0(card);
    while (monster->id >= 0) {
        if (monster->id == card) {
            return monster;
        }
        monster++;
    }
    return 0;
}
