typedef unsigned short u16;

struct Work {
    char pad0[0x40];
    void *obj;
};

struct Pos {
    u16 x;
    u16 y;
};

extern struct Work *data_ov004_02293b20;
extern struct Pos data_ov004_02209320[];

extern void func_ov004_021fe178(void *obj, int idx, int *x, int *y);
extern void func_ov004_021e6508(int a, int b);
extern void func_ov004_021e63a0(void);
extern void func_ov004_021e6f44(void);
extern void func_ov004_02200acc(void *task, void (*func)(void));

void func_ov004_021e6f64(void *task)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293b20->obj, 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_02209320[0].y) {
        func_ov004_021e6508(4, y);
        return;
    }
    func_ov004_021e6508(4, data_ov004_02209320[0].y);
    func_ov004_021e63a0();
    func_ov004_02200acc(task, func_ov004_021e6f44);
}
