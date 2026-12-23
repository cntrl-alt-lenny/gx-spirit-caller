typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} Oam;

typedef struct {
    u32 unk0;
    u32 unk4;
    Oam *oam;
    u8 count;
} Obj;

static inline void SetMode(Oam *oam, int mode)
{
    oam->attr01 = (oam->attr01 & ~0xc00) | (mode << 10);
}

static inline void SetPalette(Oam *oam, int palette)
{
    oam->attr2 = (oam->attr2 & ~0xf000) | (palette << 12);
}

void func_ov004_021fe330(Obj *obj, int index, int mode, int palette)
{
    Oam *oam = obj->oam;
    int i;

    if (index >= 0) {
        SetMode(&oam[index], mode);
        SetPalette(&oam[index], palette);
        return;
    }
    for (i = 0; i < obj->count; i++) {
        SetMode(&oam[i], mode);
        SetPalette(&oam[i], palette);
    }
}
