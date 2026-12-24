typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u32 a, b;
    unsigned char pad8[20];
    u32 low8:8;
    u32 :24;
    unsigned char pad20[4];
    u32 :17;
    u32 mid4:4;
    u32 :11;
} state_t;
typedef struct {
    void *task;
    int unk4, unk8, addr;
    short size;
    u16 unk12;
    u16 mode:4, flag:1, rest:11;
    u16 unk16;
    u32 layer:7, rest18:25;
    u32 a:8, b:8;
    int tail[2];
} Obj;
typedef struct { int mode, state, active, hit, unk10, height, y, step; } State;
typedef struct {
    int unk0;
    u32 language:3, rest4:29;
    char pad8[0xa4c];
    u32 exp, unkA58, partnerExp;
    int amount;
    char padA64[0x14];
    int active;
} Game;
typedef struct { char pad0[0x52]; u16 level; char pad54[4]; u16 partnerLevel; } Progress;
typedef struct { char pad0[0xd0]; u16 partner; } Select;
typedef struct { int ids[17]; } Table;

extern Game data_02104e6c;
extern state_t data_02102bb0[];
extern State gOv017_Dialog;
extern Progress data_0210586c;
extern Select data_ov017_021b8894;
extern char gOv017_PathClosetSitaAlpha[];
extern int data_020b4634[];
extern const Table gOv017_StatusSpiritCards;

extern void func_02001ba8(u16 *out, u16 c1, u16 c2);
extern void func_02001cec(state_t *p, int a, int b);
/* The definition takes the text as an int. It is a string pointer here because
 * an (int)buf cast makes mwcc compute buf's address once and reuse it, where
 * the original computes it afresh for each call. */
extern void func_0200506c(void *a0, char *a1, int a2, int a3, int a4, int a5);
extern void *func_02006bf0(char *name, int heap, int flags);
extern void Task_Invoke(void *p);
extern u32 Player_GetNextLevelExp(int i);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern int func_0202b0ac(int a0);
extern char *func_0202c06c(int id);
extern void *Vram_GetBankBaseE(void);
extern void *G2S_GetBG1ScrPtr(void);
extern void G2x_SetBlendAlpha_(int *out, int a, int b, int c, int d);
extern int OS_SPrintf(char *buf, const char *fmt, ...);
extern void MIi_CpuClearFast(int value, void *dst, int size);
extern void MIi_CpuCopyFast(int *src, int *dst, u32 count);
extern char *strcpy(char *dst, const char *src);
extern int Ov017_OpenDialog(State *p, int flags, char *text);

#define DISP (*(volatile u32 *)0x04001000)

void Ov017_ShowStatus(void) {
    Obj setup;
    char buf[0x20];
    u16 colors[16];
    int y, x;
    u16 *map;
    u16 tile;
    u32 value;
    char *base;
    char *text;

    if (data_02104e6c.active) {
        u16 *bg1 = (volatile u16 *)0x0400100a;
        *bg1 = (*bg1 & 0x43) | 0x9c00;
        *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0x9a00;
        *bg1 = (*bg1 & ~3) | 2;
        *(volatile u16 *)0x04001008 &= ~3;
        Ov017_OpenDialog(&gOv017_Dialog, 1, func_0202c06c(0x6d1));
        return;
    }
    {
        u16 *bg2 = (volatile u16 *)0x0400100c;
        u16 *bg1 = (volatile u16 *)0x0400100a;
        *bg2 = (*bg2 & 0x43) | 0x1e08;
        *bg1 = (*bg1 & 0x43) | 0x1d08;
        *bg1 = (*bg1 & ~3) | 1;
    }
    func_0201d428(&setup);
    setup.task = func_02006bf0(gOv017_PathClosetSitaAlpha, 4, 0);
    setup.addr = 0x40;
    setup.mode = 7;
    setup.flag = 0;
    setup.size = 0;
    setup.layer = 2;
    func_0201e564(&setup);
    Task_Invoke(setup.task);
    G2x_SetBlendAlpha_((int *)0x04001050, 4, 8, 15, 4);

    {
        u16 *dst;
        u16 id;
        int row, col;
        dst = (u16 *)((char *)G2S_GetBG1ScrPtr() + 0x46);
        id = 0xb0;
        MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 0x1600, 0x8c0);
        func_02001cec(data_02102bb0, 10, 7);
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 10; col++) {
                dst[col] = id | 0x2000;
                id++;
            }
            dst += 32;
        }
    }
    func_0200506c(data_02102bb0, func_0202c06c(0x6c4), (int)Vram_GetBankBaseE() + 0x1600, 2, 2, 12);
    func_0200506c(data_02102bb0, func_0202c06c(0x6c5), (int)Vram_GetBankBaseE() + 0x1600, 2, 26, 12);

    {
        u16 *dst;
        int row, id, col;
        dst = (u16 *)((char *)G2S_GetBG1ScrPtr() + 0x206);
        id = 0xf6;
        MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 0x1ec0, 0x1200);
        func_02001cec(data_02102bb0, 10, 9);
        for (row = 0; row < 9; row++) {
            for (col = 0; col < 10; col++) {
                dst[col] = id | 0x2000;
                id = (u16)(id + 1);
            }
            dst += 32;
        }
    }
    func_0200506c(data_02102bb0, func_0202c06c(0x6c6), (int)Vram_GetBankBaseE() + 0x1ec0, 2, 2, 12);
    func_0200506c(data_02102bb0, func_0202c06c(0x6c8), (int)Vram_GetBankBaseE() + 0x1ec0, 2, 18, 12);
    func_0200506c(data_02102bb0, func_0202c06c(0x6c7), (int)Vram_GetBankBaseE() + 0x1ec0, 2, 42, 12);
    func_0200506c(data_02102bb0, func_0202c06c(0x6c8), (int)Vram_GetBankBaseE() + 0x1ec0, 2, 58, 12);

    {
        u16 *dst;
        int row, id, col;
        dst = (u16 *)((char *)G2S_GetBG1ScrPtr() + 0x5a);
        id = 0x186;
        MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 0x30c0, 0xe00);
        func_02001cec(data_02102bb0, 17, 7);
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 17; col++) {
                dst[col] = id | 0x1000;
                id = (u16)(id + 1);
            }
            dst += 32;
        }
    }
    {
        Table table = gOv017_StatusSpiritCards;
        int partner;
        int seen;
        char *s;
        partner = data_ov017_021b8894.partner;
        if (partner == 0) {
            text = func_0202c06c(0x79f);
        } else if (data_02104e6c.language == 2
                   || (data_02104e6c.language == 3 && table.ids[partner] == 0x1757)) {
            /* keep the first space, break the line at every later one */
            seen = 0;
            strcpy(buf, (const char *)func_0202b0ac(table.ids[partner]));
            if (buf[0] != 0) {
                s = buf;
                do {
                    if (*s == ' ') {
                        if (seen) *s = '\n';
                        else seen = 1;
                    }
                } while (*++s != 0);
            }
            text = buf;
        } else {
            text = (char *)func_0202b0ac(table.ids[partner]);
        }
    }
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, text, (int)(base + 0x30c0), 1, 26, 12);
    OS_SPrintf(buf, func_0202c06c(0x6c9), data_02104e6c.amount);
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, buf, (int)(base + 0x30c0), 2, 2, 12);

    tile = 0x1fd;
    MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 0x3fa0, 0x1200);
    map = (u16 *)((char *)G2S_GetBG1ScrPtr() + 0x21a);
    func_02001cec(data_02102bb0, 16, 9);
    for (y = 0; y < 9; y++) {
        for (x = 0; x < 16; x++) {
            map[x] = tile | 0x1000;
            tile++;
        }
        map += 32;
    }
    OS_SPrintf(buf, func_0202c06c(0x6ca), data_0210586c.level);
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, buf, (int)(base + 0x3fa0), 2, 2, 12);
    if (data_0210586c.level >= 99) value = 0;
    else value = Player_GetNextLevelExp(data_0210586c.level) - data_02104e6c.exp;
    OS_SPrintf(buf, func_0202c06c(0x6cb), value);
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, buf, (int)(base + 0x3fa0), 2, 18, 12);
    OS_SPrintf(buf, func_0202c06c(0x6ca), data_0210586c.partnerLevel);
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, buf, (int)(base + 0x3fa0), 2, 42, 12);
    if (data_0210586c.partnerLevel >= 99) value = 0;
    else value = Player_GetNextLevelExp(data_0210586c.partnerLevel) - data_02104e6c.partnerExp;
    OS_SPrintf(buf, func_0202c06c(0x6cb), value);
    base = Vram_GetBankBaseE();
    func_0200506c(data_02102bb0, buf, (int)(base + 0x3fa0), 2, 58, 12);

    MIi_CpuCopyFast(data_020b4634, (int *)0x05000420, 0x20);
    func_02001ba8(colors, 0x3ff, 0);
    MIi_CpuCopyFast((int *)colors, (int *)0x05000440, 0x20);
    MIi_CpuCopyFast((int *)colors, (int *)0x05000640, 0x20);
    *(volatile u16 *)0x0400100a &= ~3;
    {
        u32 enable = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((enable | 6) << 8);
    }
}
