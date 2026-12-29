#include "../../game/ov002_prediction.h"

int (*gOv002_AiTurnSteps[])(void) = {
    Ov002_AiRunOpeningPlays,
    Ov002_AiRunPreBattleSummons,
    Ov002_AiRunBattlePreparation,
    Ov002_AiRunBattlePhase,
    Ov002_AiRunSummonOrSetStep,
    Ov002_AiRunBattlePreparation,
    Ov002_AiRunBattlePhase,
    Ov002_AiRunLateSummonsAndPositions,
    Ov002_AiRunClosingPlays,
    0,
};
