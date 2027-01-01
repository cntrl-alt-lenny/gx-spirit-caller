#include "game/ov002_effect.h"
#include "game/ov002_battle.h"
typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_CanActivateNutrientZ(Ov002Effect *a, Ov002Effect *b) {
    if (b != 0 && b->id != a->id) {
        return 0;
    }
    if (a->event == EVENT_BEFORE_DAMAGE) {
        if (a->damage.bits.source != 1 - a->player) {
            return 0;
        }
        if (a->damage.bits.target != a->player) {
            return 0;
        }
        return a->damage.bits.amount >= 2000;
    }
    return 0;
}
