typedef unsigned char u8;
typedef unsigned long u32;

typedef struct {
    u32 attr01;
    u32 attr23;
} Oam;

typedef struct {
    u32 unk0;
    u32 unk4;
    Oam *oam;
    u8 count;
} Obj;

typedef struct {
    u8 unk0[0x224];
    void *pool;
} Screen;

extern Screen *data_ov004_02293c74;
extern void func_ov004_02200260(Obj *obj);
extern void func_ov004_021fe96c(void *pool, Obj *obj);

static inline void SetEffect(Oam *oam, int effect)
{
    oam->attr01 = (oam->attr01 & ~0x3e000300) | effect;
}

void func_ov004_021fe484(Obj *obj)
{
    int side = 0;
    Oam *oam;
    int i;

    for (i = 0, oam = obj->oam; i < obj->count; i++, oam++) {
        SetEffect(oam, 0x200);
    }
    func_ov004_02200260(obj);
    if ((u8 *)obj >= (u8 *)&data_ov004_02293c74[1]) {
        side = 1;
    }
    func_ov004_021fe96c(data_ov004_02293c74[side].pool, obj);
}
