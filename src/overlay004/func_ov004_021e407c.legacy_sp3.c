typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u32 attr01;
    u16 attr2;
} Oam;

typedef struct {
    Oam *oam;
    int unk4;
    signed char type;
} Work;

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern Work *data_ov004_02293b18;
extern const u8 data_ov004_02208ffc[][4];
extern const Pos data_ov004_02208ff8;

extern void *func_ov004_021ff9a0(int size, int align);
extern Oam *func_ov004_021fe7f0(int file, int index);
extern int func_ov004_02200b60(int a, void (*func)(void), int b, int c);
extern void func_ov004_021e3f60(void);

static inline void SetPosition(Oam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(Oam *oam, int priority) {
    oam->attr2 = (oam->attr2 & ~0xc00) | (priority << 10);
}

void func_ov004_021e407c(int type) {
    if (data_ov004_02293b18 != 0) {
        return;
    }
    data_ov004_02293b18 = func_ov004_021ff9a0(0xc, 4);
    data_ov004_02293b18->type = type;
    data_ov004_02293b18->oam = func_ov004_021fe7f0(0, data_ov004_02208ffc[type][0]);
    SetPosition(data_ov004_02293b18->oam, data_ov004_02208ff8.x, data_ov004_02208ff8.y);
    SetPriority(data_ov004_02293b18->oam, 2);
    data_ov004_02293b18->unk4 = func_ov004_02200b60(0, func_ov004_021e3f60, 0, 0x78);
}
