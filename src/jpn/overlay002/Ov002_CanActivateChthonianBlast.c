#include "../game/ov002_battle.h"

int Ov002_CanActivateChthonianBlast(Ov002Effect *effect) {
    if (effect->event == EVENT_DESTROYED || effect->event == EVENT_SLOT_DEPARTURE) {
        if (effect->departure.controller == effect->player &&
                effect->departure.slot <= LAST_MONSTER_SLOT && !effect->departure.skipCheck &&
                effect->departure.faceUp && effect->departure.countsAsDestroyed &&
                effect->departure.destination == GRAVE) {
            return 1;
        }
    }
    return 0;
}
