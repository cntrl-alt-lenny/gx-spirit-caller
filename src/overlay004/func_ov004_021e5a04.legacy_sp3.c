/* func_ov004_021e5a04: slide the on-screen keyboard down until it reaches its
 * hidden position, then move on to the next task. */

typedef unsigned char u8;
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
    u8 unk_000[0x60];
    Sprite *sprite;
    u8 unk_064[0xb9];
    u8 page;
} Keyboard;

typedef struct Task Task;

extern Point data_ov004_0220906c[];
extern Keyboard *data_ov004_02293b1c;

extern void func_ov004_021e4b78(int page, int mode, int y);
extern void func_ov004_021e5954(Task *task);
extern void func_ov004_02200acc(Task *task, void (*func)(Task *task));

static inline void GetSpritePosition(const Sprite *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021e5a04(Task *task) {
    int x;
    int y;

    GetSpritePosition(data_ov004_02293b1c->sprite, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > data_ov004_0220906c[12].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->page, 1, y);
        return;
    }
    func_ov004_021e4b78(data_ov004_02293b1c->page, 1, data_ov004_0220906c[12].y);
    func_ov004_021e4b78(data_ov004_02293b1c->page, 2, 0xc0);
    func_ov004_02200acc(task, func_ov004_021e5954);
}
