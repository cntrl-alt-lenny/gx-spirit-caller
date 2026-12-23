typedef struct {
    void *obj;
    char pad[0x1a];
    unsigned char flag;
} Work;

extern Work *data_ov004_02293c44;

extern void func_ov004_021fe178(void *obj, int idx, int *x, int *y);
extern void func_ov004_021fa354(int y);
extern void func_ov004_02200acc(void *task, void (*func)(void *));
extern void func_ov004_021fa020(void *task);
extern void func_ov004_021fa0d4(void *task);

void func_ov004_021fa130(void *task)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293c44->obj, 0, &x, &y);
    y += 0xc;
    func_ov004_021fa354(y);
    if (y < 0xc0) {
        return;
    }
    if (data_ov004_02293c44->flag) {
        func_ov004_02200acc(task, func_ov004_021fa0d4);
    } else {
        func_ov004_02200acc(task, func_ov004_021fa020);
    }
}
