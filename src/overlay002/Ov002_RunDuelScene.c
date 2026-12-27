typedef int (*StepFn)(void);

typedef struct {
    int index;
    int stepFrame;
} StepState;

extern StepState data_ov002_022d0f2c;
extern StepFn data_ov002_022cba04[];

int Ov002_RunDuelScene(void) {
    StepFn step = data_ov002_022cba04[data_ov002_022d0f2c.index];

    if (step != 0) {
        if (step() != 0) {
            data_ov002_022d0f2c.index++;
            data_ov002_022d0f2c.stepFrame = 0;
        }
        return 0;
    }
    return 1;
}
