typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u32 attr01;
    u32 attr23;
} Sprite;

typedef struct {
    void *canvas[4];
    Sprite *digits[10];
} NumberPad;

typedef struct Task Task;

extern Point data_ov004_02209350[];
extern NumberPad *data_ov004_02293b20;

extern void func_ov004_021e6508(int row, int y);
extern void func_ov004_021e6f64(Task *task);
extern void func_ov004_02200acc(Task *task, void (*func)(Task *task));

static inline void GetSpritePosition(const Sprite *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021e6fe8(Task *task) {
    int x;
    int y;

    GetSpritePosition(data_ov004_02293b20->digits[9], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > data_ov004_02209350[9].y) {
        func_ov004_021e6508(3, y);
        return;
    }
    func_ov004_021e6508(3, data_ov004_02209350[9].y);
    func_ov004_021e6508(4, 0xc0);
    func_ov004_02200acc(task, func_ov004_021e6f64);
}
