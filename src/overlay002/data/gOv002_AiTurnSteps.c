extern int Ov002_AiRunOpeningPlays(void);
extern int Ov002_AiRunPreBattleSummons(void);
extern int Ov002_AiRunBattlePreparation(void);
extern int Ov002_AiRunBattlePhase(void);
extern int Ov002_AiRunSummonOrSetStep(void);
extern int Ov002_AiRunLateSummonsAndPositions(void);
extern int Ov002_AiRunClosingPlays(void);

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
