typedef int (*StepFn)(void);

typedef struct {
    int index;
    int stepFrame;
} StepState;

extern StepState data_ov002_022d0e4c;
extern StepFn data_ov002_022cb904[];

int Ov002_RunDuelScene(void) {
    StepFn step = data_ov002_022cb904[data_ov002_022d0e4c.index];

    if (step != 0) {
        if (step() != 0) {
            data_ov002_022d0e4c.index++;
            data_ov002_022d0e4c.stepFrame = 0;
        }
        return 0;
    }
    return 1;
}
