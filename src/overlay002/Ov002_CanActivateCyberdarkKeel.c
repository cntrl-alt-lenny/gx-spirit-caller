#include "game/ov002_effect.h"
#include "game/ov002_battle.h"
#include "game/ov002_summon.h"

/* 2 when a monster of the other player was destroyed, 1 on a Normal Summon, else 0. */
int Ov002_CanActivateCyberdarkKeel(Ov002Effect *effect) {
    unsigned int event = effect->event;
    if (event == EVENT_DESTROYED) {
        return effect->eventPlayer == effect->player ? 0 : 2;
    }
    return event == EVENT_NORMAL_SUMMON;
}
