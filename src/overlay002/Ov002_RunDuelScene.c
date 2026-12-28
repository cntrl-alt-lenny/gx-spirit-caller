typedef int (*StepFn)(void);

typedef struct {
    int index;
    int stepFrame;
} StepState;

extern StepState gOv002_DuelScene;
extern StepFn gOv002_DuelSceneSteps[];

int Ov002_RunDuelScene(void) {
    StepFn step = gOv002_DuelSceneSteps[gOv002_DuelScene.index];

    if (step != 0) {
        if (step() != 0) {
            gOv002_DuelScene.index++;
            gOv002_DuelScene.stepFrame = 0;
        }
        return 0;
    }
    return 1;
}
