#include "../../game/ov002_turn.h"

int (*gOv002_DuelSteps[])(void) = {
    Ov002_SkipInitialDuelStep,
    Ov002_RunDuelPlayStep,
    Ov002_RunDuelResultStep,
    0,
};
