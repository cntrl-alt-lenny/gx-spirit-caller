typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    void *sprites[5];
} Panel;

extern Panel *data_ov004_02293c3c;
extern Pos data_ov004_022098fc[];
extern void func_ov004_021f94b0(void *task);
extern void func_ov004_021fe178(void *sprite, int index, int *x, int *y);
extern void func_ov004_021fe224(void *sprite, int index, int x, int y);
extern void func_ov004_02200acc(void *task, void (*func)(void *));

void func_ov004_021f9594(void *task) {
    int x;
    int y;
    int i;

    func_ov004_021fe178(data_ov004_02293c3c->sprites[1], 0, &x, &y);
    x += 8;
    if (x < data_ov004_022098fc[1].x || x > 0x100) {
        for (i = 1; i < 5; i++) {
            func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, x, data_ov004_022098fc[i].y);
        }
        return;
    }
    x = data_ov004_022098fc[1].x;
    for (i = 1; i < 5; i++) {
        func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, x, data_ov004_022098fc[i].y);
    }
    func_ov004_02200acc(task, func_ov004_021f94b0);
}
