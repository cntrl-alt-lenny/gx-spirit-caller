typedef int (*StepFn)(void);

typedef struct {
    int index;
    int field_04;
} StepState;

extern StepState data_ov002_022d0e4c;
extern StepFn data_ov002_022cb904[];

int func_ov002_0229ac78(void) {
    StepFn fn = data_ov002_022cb904[data_ov002_022d0e4c.index];
    if (fn != 0) {
        if (fn() != 0) {
            data_ov002_022d0e4c.index++;
            data_ov002_022d0e4c.field_04 = 0;
        }
        return 0;
    }
    return 1;
}
