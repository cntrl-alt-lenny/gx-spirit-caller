typedef struct {
    unsigned short x;
    unsigned short y;
} Entry;

typedef struct {
    char pad_00[0xfc];
    void *obj;
    char pad_100[0x1d];
    unsigned char mode;
} Work;

typedef struct Task Task;

extern Work *data_ov004_02293b1c;
extern Entry data_ov004_02209044[];
extern void func_ov004_021fe178(void *obj, int index, int *x, int *y);
extern void func_ov004_021e4b78(int mode, int row, int value);
extern void func_ov004_021e4934(void);
extern void func_ov004_02200acc(Task *task, void (*func)(void));
extern void func_ov004_021e57e8(void);

void func_ov004_021e5808(Task *task) {
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293b1c->obj, 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_02209044[0].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->mode, 4, y);
    } else {
        func_ov004_021e4b78(data_ov004_02293b1c->mode, 4, data_ov004_02209044[0].y);
        func_ov004_021e4934();
        func_ov004_02200acc(task, func_ov004_021e57e8);
    }
}
