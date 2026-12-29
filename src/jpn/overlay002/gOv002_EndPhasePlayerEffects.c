#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"

/* Ov002_EndPhaseCheckPlayerEffects uses the flag to decide whether to ask the player before
 * triggering the effect. */
const Ov002EndPhasePlayerEffect gOv002_EndPhasePlayerEffects[5] = {
    { LAST_WILL, 1 },
    { 0x1449, 0 },
    { 0x144c, 0 },
    { 0x1452, 0 },
    { THE_FORGIVING_MAIDEN, 0 },
};
