/* The character card screen: set-up, clean-up, the per-frame draw and the redraw
 * of the parts that changed. data_ov017_021b8128 belongs to this file: only
 * func_ov017_021b670c and func_ov017_021b7230 use it, and mwccarm loads its
 * address twice in the first one, which it does only for a variable defined in
 * the same file. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 a, b;
    u8 pad8[0x14];
    struct { u32 low8 : 8; u32 : 24; };
    u8 pad20[4];
    struct { u32 : 17; u32 mid4 : 4; u32 : 11; };
} state_t;

typedef struct {
    void *task;
    int pad4;
    int x;
    int base;
    u16 size;
    u16 pad12;
    struct { u16 mode : 4, enabled : 1, rest14 : 11; };
    struct { u16 low16 : 15, later : 1; };
    struct { u32 left : 7, top : 7, palette : 3, rest18 : 15; };
    int pad1c[3];
} Config;

typedef struct { int unk0, unk4; } Cell;
typedef struct { int pad[11]; Cell *cells; } Bank;
typedef struct {
    void *state;
    void *unk04;
    Bank *bank;
    int pad0c[18];
    int loaded[2];
} Part;

typedef struct {
    Part parts[5];
    u8 hair, face, wear, disc;
    u16 partner;
    u16 pad1d2;
    int title;
    u16 hidden, changed;
    int x, y, targetX, stepX;
    int partnerX, partnerY, partnerTargetX, partnerStepX;
} Screen;

typedef struct {
    int unk00;
    u32 language : 3;
    u32 rest04 : 29;
    char pad08[0xa34];
    u8 nameLanguage : 3;
    char padA3D[0x27];
    u32 card;
    char padA68[0x98];
    u8 titleLanguage;
} Global;

typedef struct { int v[8]; } Table;

extern char data_ov017_021b8694[], data_ov017_021b86d4[], data_ov017_021b8714[], data_ov017_021b8754[];

/* The four path buffers. */
char *data_ov017_021b8128[4] = {
    data_ov017_021b8694,
    data_ov017_021b86d4,
    data_ov017_021b8714,
    data_ov017_021b8754,
};

extern Global data_02104e6c;
extern state_t data_02102bb0;
extern int data_020b4634[];
extern char data_021058a9[], data_0210596d[];
extern int data_02103fcc[];
extern const Table data_ov017_021b7e3c;
extern char data_ov017_021b8138[], data_ov017_021b8154[];
extern char data_ov017_021b8170[], data_ov017_021b8190[], data_ov017_021b81b0[], data_ov017_021b81d0[];
extern char data_ov017_021b81f0[], data_ov017_021b8210[], data_ov017_021b8230[], data_ov017_021b8250[];
extern void *data_ov017_021b867c[];

extern void func_02001ba8(u16 *colors, u16 a, u16 b);
extern void func_02001cec(state_t *p, int width, int height);
extern void func_02001d48(int language);
extern void func_0200506c(state_t *p, char *text, void *dest, int x, int y, int size);
extern int func_02005488(char *text, int size);
extern void func_020057e4(void (*callback)(void));
extern void func_02005898(void);
extern void *func_02006bf0(void *path, int a, int b);
extern void Task_Invoke(void *p);
extern void Task_InvokeLocked(void *p);
extern int func_0201d428(Config *config);
extern int func_0201e564(Config *config);
extern void func_0201e78c(void);
extern void *func_0201e910(int which, void *src, void *offset, int index, int mode, void *matrix, int slot, int priority, int tile, int palette, int objmode, int mosaic);
extern void func_0201eee8(void *state, Bank **bank, int *loaded);
extern void func_0201ef3c(void **state, void **b, Bank **bank, int tiles, int colors, int f, char **paths, int h, int size, int *loaded);
extern char *func_0202c06c(int id);
extern char *func_0208de24(void);
extern char *func_0208de78(void);
extern char *func_0208e0e4(void);
extern char *func_0208e138(void);
extern void OS_SPrintf(char *dest, char *format, int value);
extern void func_0209372c(void);
extern void func_0209445c(void *src, int *dest, u32 size);
extern void func_ov017_021b6674(void);
extern void func_ov017_021b72a8(Screen *self, char **paths);
extern void func_ov017_021b7390(Screen *self, char **paths);
extern void func_ov017_021b7478(Screen *self, char **paths);
extern void func_ov017_021b758c(Screen *self);

int func_ov017_021b670c(Screen *self) {
    int margin;
    u16 x;
    Config config;
    u16 *map;
    int i;
    int offset;
    int k;
    u16 tile;
    char *text;
    int message;
    int j;
    char *heading;
    u32 value;
    u16 *window;
    u16 colors[16];
    u16 number;

    func_02001cec(&data_02102bb0, 8, 2);
    heading = func_0202c06c(0x6c3);
    func_0200506c(&data_02102bb0, heading, func_0208de78() + 0x2580, 2, 2, 12);
    tile = 0x12c;
    map = (u16 *)func_0208e138() + 0x14;
    for (j = 0; j < 2; j++) {
        for (k = 0; k < 8; k++) map[k] = tile++ | 0x2000;
        map += 32;
    }
    func_02001ba8(colors, 0, 0x7fff);
    func_0209445c(colors, (int *)0x05000040, 0x20);

    func_0201d428(&config);
    config.task = func_02006bf0(data_ov017_021b8138, 4, 0);
    config.mode = 2;
    config.base = 0x6c00;
    config.enabled = 1;
    config.size = 0x200;
    config.palette = 2;
    config.left = 13;
    config.top = 3;
    func_0201e564(&config);
    config.later = 1;
    config.palette = 7;
    config.top = 8;
    func_0201e564(&config);
    config.top = 13;
    func_0201e564(&config);
    Task_Invoke(config.task);

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0: offset = 0x6f; message = 10; x = 2; break;
        case 1: offset = 0x10f; message = 11; x = 14; break;
        case 2: offset = 0x1af; message = 12; x = 26; break;
        }
        map = (u16 *)func_0208e0e4() + offset;
        func_02001cec(&data_02102bb0, 6, 2);
        text = func_0202c06c(message + 0x6c2);
        func_0200506c(&data_02102bb0, text, func_0208de24() + x * 32, 2, 3, 10);
        number = x;
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 6; j++) map[j] = number++ | 0x1000;
            map += 32;
        }
    }
    func_0209445c(data_020b4634, (int *)0x05000000, 0x20);
    func_0209445c(data_020b4634, (int *)0x05000060, 0x20);
    func_02001ba8(colors, 0x3ff, 0);
    func_0209445c(colors, (int *)0x05000020, 0x20);

    window = (u16 *)func_0208e0e4() + 0xb0;
    func_02001d48(data_02104e6c.nameLanguage);
    func_02001cec(&data_02102bb0, 16, 2);
    func_0200506c(&data_02102bb0, data_021058a9, func_0208de24() + 0x4c0, 2, 1, 12);
    tile = 0x26;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 16; k++) window[k] = tile++;
        window += 32;
    }

    margin = 0;
    window = (u16 *)func_0208e0e4() + 0x14d;
    func_02001d48(data_02104e6c.titleLanguage);
    func_02001cec(&data_02102bb0, 20, 2);
    k = 0x90 - func_02005488(data_0210596d, 12);
    if (k >= 20) margin += 20;
    else margin += k;
    func_0200506c(&data_02102bb0, data_0210596d, func_0208de24() + 0x8c0, margin + 6, 1, 12);
    tile = 0x46;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 20; k++) window[k] = tile++;
        window += 32;
    }

    func_0201d428(&config);
    config.task = func_02006bf0(data_ov017_021b8154, 4, 0);
    config.base = 0x40;
    config.mode = 2;
    config.enabled = 1;
    config.palette = 2;
    config.size = 0x400;
    config.x = -1;
    func_0201e564(&config);
    Task_Invoke(config.task);

    value = data_02104e6c.card;
    data_ov017_021b867c[2] = 0;
    data_ov017_021b867c[1] = 0;
    data_ov017_021b867c[0] = 0;
    self->hair = value & 0x1f;
    self->face = (value & 0x3e0) >> 5;
    self->wear = (value & 0x7c00) >> 10;
    self->disc = (value & 0xf8000) >> 15;
    self->title = (value & 0x7e000000) >> 25;
    self->partner = (value & 0x1f00000) >> 20;

    window = (u16 *)func_0208e0e4() + 0x1ed;
    func_02001d48(data_02104e6c.language);
    func_ov017_021b758c(self);
    tile = 0x6e;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 20; k++) window[k] = tile++;
        window += 32;
    }

    OS_SPrintf(data_ov017_021b8128[0], data_ov017_021b8170, self->hair);
    OS_SPrintf(data_ov017_021b8128[1], data_ov017_021b8190, self->hair);
    OS_SPrintf(data_ov017_021b8128[2], data_ov017_021b81b0, self->hair);
    OS_SPrintf(data_ov017_021b8128[3], data_ov017_021b81d0, self->hair);
    func_0201e78c();
    func_0209372c();
    func_0201ef3c(&self->parts[0].state, &self->parts[0].unk04, &self->parts[0].bank, 0, 0, 1,
                  data_ov017_021b8128, 1, 0x200, self->parts[0].loaded);
    OS_SPrintf(data_ov017_021b8128[0], data_ov017_021b81f0, self->face);
    OS_SPrintf(data_ov017_021b8128[1], data_ov017_021b8210, self->face);
    OS_SPrintf(data_ov017_021b8128[2], data_ov017_021b8230, self->face);
    OS_SPrintf(data_ov017_021b8128[3], data_ov017_021b8250, self->face);
    func_0201e78c();
    func_0209372c();
    func_0201ef3c(&self->parts[1].state, &self->parts[1].unk04, &self->parts[1].bank, 0x6000, 0x200, 1,
                  data_ov017_021b8128, 1, 0x200, self->parts[1].loaded);
    func_ov017_021b72a8(self, data_ov017_021b8128);
    func_ov017_021b7390(self, data_ov017_021b8128);
    func_ov017_021b7478(self, data_ov017_021b8128);

    self->x = self->targetX = 0x50;
    self->y = 0x60;
    self->partnerX = self->partnerTargetX = 0x18;
    self->partnerY = 0x40;
    value = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((value | 0x17) << 8);
    func_020057e4(func_ov017_021b6674);
    return 1;
}

int func_ov017_021b6e40(Screen *self) {
    u32 value;
    Part *part;
    int i;

    value = 0;
    value |= self->hair & 31;
    value |= (self->face & 31) << 5;
    value |= (self->wear & 31) << 10;
    value |= (self->disc & 31) << 15;
    value |= (self->partner & 31) << 20;
    value |= ((u32)self->title & 63) << 25;
    data_02104e6c.card = value;
    part = self->parts;
    for (i = 0; i < 5; i++, part++) {
        if (part->loaded[0]) {
            func_0201eee8(part->state, &part->bank, part->loaded);
            part->loaded[1] = 0;
            part->loaded[0] = 0;
        }
    }
    func_02005898();
    for (i = 0; i < 3; i++) {
        if (data_ov017_021b867c[i]) Task_InvokeLocked(data_ov017_021b867c[i]);
    }
    return 1;
}

/* Bits of "hidden" and "changed": 4 the figure, 8 the disc, 0x10 the partner, 0x40 the title. */
int func_ov017_021b6f10(Screen *self) {
    int pos[2];
    int delta = 0;
    int x, y;

    if (self->x == self->targetX) {
        self->stepX = 0;
    } else {
        delta = self->targetX - self->x;
        self->stepX++;
    }
    x = self->x + delta * self->stepX / 10;
    y = self->y;
    pos[0] = x << 12;
    pos[1] = y << 12;
    if (!(self->hidden & 4)) {
        func_0201e910(1, self->parts[0].bank->cells, pos, 0, 0, 0, 0, 3, 0, 0, 0, 0);
        func_0201e910(1, &self->parts[0].bank->cells[1], pos, 0, 0, 0, 4, 3, 0, 0, 0, 0);
        func_0201e910(1, self->parts[1].bank->cells, pos, 0, 0, 0, 1, 3, 0x6000, 0x200, 0, 0);
        func_0201e910(1, self->parts[2].bank->cells, pos, 0, 0, 0, 3, 3, 0xa000, 0x400, 0, 0);
        if (!(self->hidden & 8) && self->wear != 6 && self->wear != 11) {
            func_0201e910(1, self->parts[3].bank->cells, pos, 0, 0, 0, 2, 3, 0x12000, 0x600, 0, 0);
        }
    }
    if (x == self->targetX) self->x = self->targetX;
    delta = 0;
    if (self->partnerX == self->partnerTargetX) {
        self->partnerStepX = 0;
    } else {
        delta = self->partnerTargetX - self->partnerX;
        self->partnerStepX++;
    }
    x = self->partnerX + delta * self->partnerStepX / 10;
    y = self->partnerY;
    {
        int phase = (data_02103fcc[14] >> 3) & 7;
        Table table = data_ov017_021b7e3c;
        y += table.v[phase];
        pos[0] = x << 12;
        pos[1] = y << 12;
        if (!(self->hidden & 0x10) && self->partner != 0) {
            func_0201e910(1, self->parts[4].bank->cells, pos, 0, 0, 0, 5, 3, 0x16000, 0x800, 0, 0);
        }
    }
    if (x == self->partnerTargetX) self->partnerX = self->partnerTargetX;
    self->changed = self->hidden;
    self->hidden = 0;
    return 1;
}

int func_ov017_021b7230(Screen *self) {
    if (self->hidden & 0x40) {
        func_ov017_021b758c(self);
    } else {
        if (self->changed & 4) func_ov017_021b72a8(self, data_ov017_021b8128);
        if (self->changed & 8) func_ov017_021b7390(self, data_ov017_021b8128);
        if (self->changed & 0x10) func_ov017_021b7478(self, data_ov017_021b8128);
    }
    return 1;
}
