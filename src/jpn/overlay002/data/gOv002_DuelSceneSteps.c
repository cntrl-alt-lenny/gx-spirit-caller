extern int Ov002_InitDuelGraphics(void);
extern int Ov002_StartDuelScene(void);
extern int Ov002_RunDuelFrame(void);
extern int Ov002_FinishDuelScene(void);

int (*gOv002_DuelSceneSteps[])(void) = {
    Ov002_InitDuelGraphics,
    Ov002_StartDuelScene,
    Ov002_RunDuelFrame,
    Ov002_FinishDuelScene,
    0,
};
