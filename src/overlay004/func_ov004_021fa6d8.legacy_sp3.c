typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x, y;
} Point;

typedef struct {
    void *panel;
    void *label;
    void *buttons[2];
    u8 unused10[0x4];
    void *task;
    u8 unused18[0x4];
    u8 layout;
} Dialog;

extern Point data_ov004_022099de[];
extern Dialog *data_ov004_02293c44;
extern void func_ov004_021fa354(int y);
extern void func_ov004_021fa508(void *task, void *arg);
extern void func_ov004_021fa580(void *task, void *arg);
extern void func_ov004_021fe178(void *sprite, int index, int *x, int *y);
extern void func_ov004_02200aac(int index, int arg);
extern void *func_ov004_02200b60(int type, void (*func)(void *, void *), void *arg, int priority);

void func_ov004_021fa6d8(int arg) {
    int x, y;

    func_ov004_021fe178(data_ov004_02293c44->panel, 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_022099de[data_ov004_02293c44->layout].x) {
        func_ov004_021fa354(y);
        return;
    }
    func_ov004_021fa354(data_ov004_022099de[data_ov004_02293c44->layout].x);
    if (data_ov004_02293c44->layout == 5) {
        data_ov004_02293c44->task = func_ov004_02200b60(0, func_ov004_021fa508, 0, 0x78);
    } else {
        data_ov004_02293c44->task = func_ov004_02200b60(0, func_ov004_021fa580, 0, 0x78);
    }
    func_ov004_02200aac(1, arg);
}
