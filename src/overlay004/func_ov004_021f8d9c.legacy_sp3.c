typedef unsigned short u16;

struct Work {
    void *obj[5];
};

struct Pos {
    u16 x;
    u16 y;
};

extern struct Work *data_ov004_02293c3c;
extern struct Pos data_ov004_022098fc[];

extern void func_ov004_021fe178(void *obj, int index, int *x, int *y);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_021fe484(void *obj);
extern void func_ov004_021ff92c(struct Work **work);
extern void func_ov004_02200aac(int index, void *task);

void func_ov004_021f8d9c(void *task)
{
    int x;
    int y;
    int i;
    int j;

    func_ov004_021fe178(data_ov004_02293c3c->obj[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < 5; i++) {
        func_ov004_021fe224(data_ov004_02293c3c->obj[i], -1, x, data_ov004_022098fc[i].y);
    }
    if (x > 0x1d6 || x < 0x100) {
        return;
    }
    func_ov004_02200aac(0, task);
    for (j = 0; j < 5; j++) {
        func_ov004_021fe484(data_ov004_02293c3c->obj[j]);
    }
    func_ov004_021ff92c(&data_ov004_02293c3c);
}
