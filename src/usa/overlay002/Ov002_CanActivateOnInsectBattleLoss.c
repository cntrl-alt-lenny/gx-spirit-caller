#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

enum { TYPE_INSECT = 10 };

/* When a monster is destroyed in battle: the value holds its copy, which tells its side of the battle. */
int Ov002_CanActivateOnInsectBattleLoss(Ov002Effect *effect) {
    int side;

    if (effect->event != EVENT_DESTROYED) {
        goto no;
    }
    if (BATTLE.sides[1].packed == ((DestructionEvent *)&effect->value)->copy) {
        side = 1;
    } else {
        side = 0;
    }
    return BATTLE.sides[side].type == TYPE_INSECT;
no:
    return 0;
}
