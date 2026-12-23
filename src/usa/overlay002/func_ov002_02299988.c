struct State524 {
    int pad[2];
    int step;
};

struct Data16c {
    char pad[0xcec];
    void *obj;
};

extern struct State524 data_ov002_022cd444;
extern struct Data16c data_ov002_022d008c;

extern int func_ov002_022973ac(void *obj, int a);
extern int func_ov002_02297c58(void *obj);
extern int func_ov002_0229968c(void *obj, int a, int b);

int func_ov002_02299988(void)
{
    void *obj = data_ov002_022d008c.obj;
    int i;

    switch (data_ov002_022cd444.step) {
    case 0:
        if (func_ov002_022973ac(obj, 1)) {
            return 0;
        }
        data_ov002_022cd444.step++;
    case 1:
        if (func_ov002_02297c58(obj)) {
            return 0;
        }
        data_ov002_022cd444.step++;
    case 2:
        for (i = 0; i <= 4; i++) {
            if (func_ov002_0229968c(obj, i, 1)) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
