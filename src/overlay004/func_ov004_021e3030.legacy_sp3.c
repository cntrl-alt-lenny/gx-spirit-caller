typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
    u16 attr2;
} Obj;

typedef struct {
    int task;
    Obj *obj;
    u8 type;
    u8 frame;
} Work;

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern Work *data_ov004_02293ac4;
extern u8 data_ov004_02208f60[];
extern Pos data_ov004_02208f64;

extern void *func_ov004_021ff97c(int size, int align);
extern void *func_ov004_021fe7f0(int a, int b);
extern void func_ov004_021e2efc(void);
extern int func_ov004_02200b60(int a, int b, int c, unsigned char d);

static inline void SetPriority(Obj *obj, int priority)
{
    obj->attr2 = (obj->attr2 & ~0xc00) | (priority << 10);
}

static inline void SetModePalette(Obj *obj, int mode, int pal)
{
    obj->attr01 = (obj->attr01 & ~0xc00) | (mode << 10);
    obj->attr2 = (obj->attr2 & ~0xf000) | (pal << 12);
}

static inline void SetPosition(Obj *obj, int x, int y)
{
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e3030(int type)
{
    data_ov004_02293ac4 = func_ov004_021ff97c(0xc, 4);
    data_ov004_02293ac4->type = type;
    data_ov004_02293ac4->obj = func_ov004_021fe7f0(0, 0x47);
    SetPriority(data_ov004_02293ac4->obj, 1);
    SetModePalette(data_ov004_02293ac4->obj, 0, data_ov004_02208f60[type]);
    SetPosition(data_ov004_02293ac4->obj, data_ov004_02208f64.x, data_ov004_02208f64.y);
    data_ov004_02293ac4->task = func_ov004_02200b60(1, (int)func_ov004_021e2efc, 0, 0x78);
}
