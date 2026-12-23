typedef int (*StepFn)(int);

struct DuelState {
    char pad[0xd2c];
    int step;
    int sub;
};

extern struct DuelState data_ov002_022d008c;
extern StepFn data_ov002_022cb86c[];

int func_ov002_022626c4(int a)
{
    StepFn fn = data_ov002_022cb86c[data_ov002_022d008c.step];
    if (fn != 0) {
        if (fn(a)) {
            data_ov002_022d008c.sub = 0;
            data_ov002_022d008c.step = data_ov002_022d008c.step + 1;
        }
        return 0;
    }
    return 1;
}
