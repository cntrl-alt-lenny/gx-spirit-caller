#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

/* A reply to a Special Summon or to a monster being Set. */
int Ov002_CanActivateDDTrapHole(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    /* EVENT_SPECIAL_SUMMON or EVENT_SET_MONSTER */
    return (u16)(effect->event + (u16)-EVENT_SPECIAL_SUMMON) <= 1;
}
