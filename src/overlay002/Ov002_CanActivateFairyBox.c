#include "game/ov002_battle.h"
#include "game/ov002_effect.h"

/* On an attack with a value, when the attacking side is not this card's player. */
int Ov002_CanActivateFairyBox(Ov002Effect *effect) {
    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    return gOv002_Battle.player != effect->player;
}
