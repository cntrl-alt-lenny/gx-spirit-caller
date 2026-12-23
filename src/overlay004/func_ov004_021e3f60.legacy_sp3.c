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

extern int func_0209e450(void);
extern int func_0209e4f8(void);
extern void func_ov004_021fe828(int file, int index, char *dst);

#define REG_IME (*(volatile u16 *)0x04000208)

static inline u16 DisableIrq(void) {
    u16 prev = REG_IME;
    REG_IME = 0;
    return prev;
}

static inline u16 RestoreIrq(u16 enable) {
    u16 prev = REG_IME;
    REG_IME = enable;
    return prev;
}

static inline void SetPosition(Oam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(Oam *oam, int priority) {
    oam->attr2 = (oam->attr2 & ~0xc00) | (priority << 10);
}

void func_ov004_021e3f60(void) {
    int level = 0;
    u16 irq = DisableIrq();

    if (func_0209e4f8() != 0x8000) {
        level = func_0209e450();
    }
    RestoreIrq(irq);

    func_ov004_021fe828(0, data_ov004_02208ffc[data_ov004_02293b18->type][level],
                        (char *)data_ov004_02293b18->oam);
    SetPosition(data_ov004_02293b18->oam, data_ov004_02208ff8.x, data_ov004_02208ff8.y);
    SetPriority(data_ov004_02293b18->oam, 2);
}
