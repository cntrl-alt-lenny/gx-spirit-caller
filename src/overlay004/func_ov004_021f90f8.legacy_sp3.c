typedef unsigned short u16;

struct Work {
    char pad0[0x10];
    void *obj;
};

struct Layout {
    char pad0[0xc];
    u16 limit;
    char pad1[4];
    u16 y;
};

extern struct Work *data_ov004_02293c3c;
extern struct Layout data_ov004_022098fc;

extern void func_ov004_021fe178(void *obj, int index, int *x, int *y);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_02200acc(void *task, void (*func)(void *, void *));
extern void func_ov004_021f9020(void *task, void *arg);

void func_ov004_021f90f8(void *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293c3c->obj, 0, &x, &y);
    x -= 8;
    if (x > data_ov004_022098fc.limit) {
        func_ov004_021fe224(data_ov004_02293c3c->obj, -1, x, data_ov004_022098fc.y);
    } else {
        x = data_ov004_022098fc.limit;
        func_ov004_021fe224(data_ov004_02293c3c->obj, -1, x, data_ov004_022098fc.y);
        func_ov004_02200acc(task, func_ov004_021f9020);
    }
}
