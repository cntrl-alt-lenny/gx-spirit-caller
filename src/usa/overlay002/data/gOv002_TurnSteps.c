#include "../../game/ov002_turn.h"

int (*gOv002_TurnSteps[])(void) = {
    Ov002_StartTurn,
    Ov002_RunDrawPhase,
    Ov002_RunStandbyPhase,
    Ov002_RunMainAndBattlePhases,
    Ov002_RunEndPhase,
    Ov002_FinishTurn,
    0,
};
