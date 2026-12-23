typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
} Obj;

typedef struct {
    int unk0;
    Obj *obj;
    u8 unk8[0xc];
    u8 index;
} Work;

extern Work *data_ov004_02293bbc;
extern u8 data_ov004_02209584[];

static inline void SetPosition(Obj *obj, int x, int y)
{
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021eeff4(void)
{
    Work *work = data_ov004_02293bbc;
    int i = (int)work->index > 3 ? 3 : (int)work->index;

    SetPosition(work->obj, data_ov004_02209584[i * 3 + 2], 0x28);
}
