typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 position;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct {
    u16 x;
    u16 y;
} Point;

extern u8 data_ov004_02293b6c;
extern u8 data_ov004_02293b70;
extern Sprite *data_ov004_02293b78;
extern Point data_ov004_02209444;
extern u16 data_ov004_02209490[][4];
extern u16 data_ov004_02209492[][4];
extern u16 data_ov004_02209494[][4];
extern u16 data_ov004_02209496[][4];
extern void func_ov004_021ea1a8(void);
extern void func_ov004_021e3e68(int);
extern void func_ov004_021f8d20(int);
extern int func_ov004_021e3834(int id, int pos, int value);
extern Sprite *func_ov004_021fe7f0(int, int);
extern void func_ov004_021e3bf8(int x0, int x1, int y0, int y1);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021ea14c(void);

static inline void SetPosition(Sprite *s, int x, int y) {
    s->position = (s->position & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ea344(void) {
    data_ov004_02293b70 = 0;
    func_ov004_021ea1a8();
    func_ov004_021e3e68(0x10);
    func_ov004_021f8d20(3);
    func_ov004_021e3834(0x39, -1, 0);
    data_ov004_02293b78 = func_ov004_021fe7f0(0, 0x5b);
    SetPosition(data_ov004_02293b78, data_ov004_02209444.x, data_ov004_02209444.y);
    data_ov004_02293b78->priority = 3;
    func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c][0],
                        data_ov004_02209494[data_ov004_02293b6c][0],
                        data_ov004_02209492[data_ov004_02293b6c][0],
                        data_ov004_02209496[data_ov004_02293b6c][0]);
    func_ov004_021e7958(func_ov004_021ea14c);
}
