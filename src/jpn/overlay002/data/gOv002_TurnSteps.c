extern int Ov002_StartTurn(void);
extern int Ov002_RunDrawPhase(void);
extern int Ov002_RunStandbyPhase(void);
extern int Ov002_RunMainAndBattlePhases(void);
extern int Ov002_RunEndPhase(void);
extern int Ov002_FinishTurn(void);

int (*gOv002_TurnSteps[])(void) = {
    Ov002_StartTurn,
    Ov002_RunDrawPhase,
    Ov002_RunStandbyPhase,
    Ov002_RunMainAndBattlePhases,
    Ov002_RunEndPhase,
    Ov002_FinishTurn,
    0,
};
