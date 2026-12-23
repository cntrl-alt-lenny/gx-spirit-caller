typedef unsigned short u16;

typedef struct Task Task;

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    void *blocks[5];
} Work;

extern Pos data_ov004_022098fc[];
extern Work *data_ov004_02293c3c;

extern void func_ov004_021f8e70(Task *task);
extern void func_ov004_021fe178(void *obj, int index, int *x, int *y);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_02200acc(Task *task, void (*func)(Task *task));

void func_ov004_021f8f48(Task *task) {
    int x;
    int y;
    int i;

    func_ov004_021fe178(data_ov004_02293c3c->blocks[2], 0, &x, &y);
    x -= 8;
    if (x > data_ov004_022098fc[1].x) {
        for (i = 2; i < 5; i++) {
            func_ov004_021fe224(data_ov004_02293c3c->blocks[i], -1, x, data_ov004_022098fc[i].y);
        }
    } else {
        x = data_ov004_022098fc[1].x;
        for (i = 2; i < 5; i++) {
            func_ov004_021fe224(data_ov004_02293c3c->blocks[i], -1, x, data_ov004_022098fc[i].y);
        }
        func_ov004_02200acc(task, func_ov004_021f8e70);
    }
}
