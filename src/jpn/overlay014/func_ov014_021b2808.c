/* The name-entry screen: its cards, the cursor and the pen input. The six
 * buttons belong to this file: func_ov014_021b3468 walks them as one array of
 * six and func_ov014_021b2808 indexes them with the cursor column. The constant
 * tables of func_ov014_021b2808 and func_ov014_021b2eb8 follow the number format
 * in .rodata, and the first is reached from the address of the format. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x, y;
    u8 w, h;
    u16 cellPriority, layer;
    u16 target;           /* cursor column in the low byte, row in the high byte */
} Button;

typedef struct { int unk0, unk4; } Cell;
typedef struct { int pad[11]; Cell *cells; } Bank;
typedef struct {
    int state;
    int busy;             /* 1 and 2 while a message box is open */
    int timer;
    char name[0x20];
    int leaving;
    int column, row;      /* the cursor */
    int *sprites;
    int *unk3c;
    Bank *bank;
    int loaded[2];
} Pane;

typedef struct { u32 bits; u16 tile; } Sprite;
typedef struct { char text[8]; } Format;
typedef struct { int *cells, *animation, *tiles, *colors; } Files;
typedef struct { int f0, f4, state; } Dialog;
typedef struct { char pad[0x54]; u16 hair : 8; u16 face : 8; int changed; } Profile;
typedef struct { u32 language : 3; } Settings;

typedef struct {
    void *task;
    int unk04, unk08, base;
    short size;
    short unk12;
    u16 mode : 4;
    u16 flag : 1;
    u16 rest14 : 11;
    char pad16[6];
    u32 a : 8;
    u32 b : 8;
    char end[8];
} Config;

typedef struct {
    u32 a, b;
    u8 pad8[20];
    struct { u32 low8 : 8; u32 : 24; };
    u8 pad20[4];
    struct { u32 : 17; u32 mid4 : 4; u32 : 11; };
} state_t;

Button data_ov014_021b4c48[6] = {
    { 176,   8,  72, 40, 2, 0, 0x0000 },
    { 176,  56,  35, 40, 2, 0, 0x0100 },
    { 213,  56,  35, 40, 2, 0, 0x0101 },
    { 176, 104,  35, 40, 2, 0, 0x0200 },
    { 213, 104,  35, 40, 2, 0, 0x0201 },
    {  44, 156, 162, 26, 2, 0, 0x0300 },
};
const Format data_ov014_021b4af8 = { "No.%02d" };

extern u32 data_02104e6c[];
extern struct { char pad[0x52]; u16 pressed, repeat; } data_02104acc;
extern state_t data_02102bb0[];
extern int data_020b4634[];
extern int data_ov014_021b4bd8[], data_ov014_021b4c10[], data_ov014_021b4c2c[], data_ov014_021b4bf4[];
extern char data_ov014_021b4c90[], data_ov014_021b4ca4[], data_ov014_021b4cc0[];
extern char data_ov014_021b4ce0[], data_ov014_021b4cfc[], data_ov014_021b4d18[];
extern Profile data_ov014_02234ff4;
extern Dialog data_ov014_0223505c;

extern void func_02001cec(state_t *p, int a, int b);
extern void func_02004f3c(void *a, char *text, int c, int d, int e, int f);
extern int func_02005488(char *text, int size);
extern void *func_02005d90(int which, int slot);
extern void func_020060f4(int *px, int *py);
extern void func_0200612c(int *px, int *py);
extern int func_02006160(void);
extern int func_02006190(void);
extern void *func_02006bf0(void *path, int a, int b);
extern void Task_Invoke(void *p);
extern int func_0201d428(Config *config);
extern int func_0201e564(Config *config);
extern void func_0201e78c(void);
extern void *func_0201e910(int which, void *src, void *offset, int index, int mode, void *matrix, int slot, int priority, int tile, int palette, int objmode, int mosaic);
extern void func_0201ef3c(int **a0, int **a1, Bank **a2, int a3, int s0, int s1, Files *files, int s3, int s4, int *loaded);
extern char *func_0202c06c(int id);
extern int func_020371b8(int a, int b, int c, int d);
extern void func_0208c79c(u16 *reg, int value);
extern int func_0208dd64(void);
extern int func_0208dfb8(void);
extern int OS_SPrintf(char *dest, const char *format, ...);
extern void func_020943b0(void *src, void *dest, int size);
extern void func_02094410(int value, int dest, int size);
extern void func_0209445c(int *src, int *dest, u32 size);
extern int func_ov005_021acf10(int a, int b);
extern int func_ov014_021b3984(Pane *self, u16 *dst, const u16 *src, int count, int unused4);
extern int func_ov014_021b43e8(void *self);
/* This caller passes the dialog; the callee ignores it. */
extern int func_ov014_021b4710(Dialog *self);
extern int func_ov014_021b474c(Dialog *self);
extern int func_ov014_021b49c4(Dialog *self);

int func_ov014_021b2808(Pane *self);
int func_ov014_021b3468(Pane *self);
int Ov014_HitTestPrimary(Pane *self, Button *button);
int Ov014_HitTestSecondary(Pane *self, Button *button);
int func_ov014_021b369c(Pane *self);
void func_ov014_021b3838(Pane *self, int which);

static inline int getLanguage(void) {
    return ((Settings *)&data_02104e6c[1])->language;
}

static inline void drawCursor(Sprite *sprite, int x, int y, int tile) {
    sprite->bits = ((x & 0x1ff) << 16) | ((y & 0xff) | 0xc0000000);
    sprite->tile = tile | 0x800;
    func_020943b0(sprite, func_02005d90(2, 0), 6);
}

int func_ov014_021b2808(Pane *self) {
    int pos[2];
    u16 colors[4] = { 0x4080, 0x7e40, 0x7f20, 0x7f60 };
    int cell;
    Button *button;
    int i, j;
    Sprite sprite;

    func_ov014_021b3984(self, (u16 *)0x05000618, colors, 4, 0x600100);
    pos[0] = data_ov014_021b4c48[0].x << 12;
    pos[1] = data_ov014_021b4c48[0].y << 12;
    button = &data_ov014_021b4c48[0];
    cell = getLanguage() * 2 + 7;
    if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    button = &data_ov014_021b4c48[1];
    cell = 3;
    pos[0] = button->x << 12;
    pos[1] = button->y << 12;
    if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    button = &data_ov014_021b4c48[2];
    cell = 5;
    pos[0] = (button->x - 29) << 12;
    pos[1] = button->y << 12;
    if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    button = &data_ov014_021b4c48[3];
    cell = 3;
    pos[0] = button->x << 12;
    pos[1] = button->y << 12;
    if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    button = &data_ov014_021b4c48[4];
    cell = 5;
    pos[0] = (button->x - 29) << 12;
    pos[1] = button->y << 12;
    if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    button = &data_ov014_021b4c48[5];
    cell = 0;
    pos[0] = button->x << 12;
    pos[1] = button->y << 12;
    if (self->name[0] == 0) cell = 2;
    else if (self->busy == 0 && Ov014_HitTestPrimary(self, button)) cell++;
    func_0201e910(2, &self->bank->cells[cell], pos, 0, 0, 0, button->layer, button->cellPriority, 0x3c00, 0, 0, 0);

    if (self->busy == 0 && func_02006190() == 0) {
        switch (self->row) {
        case 0:
            button = &data_ov014_021b4c48[0];
            for (i = 0; i < 2; i++) drawCursor(&sprite, button->x - 3 + i * 64, button->y - 3, i * 16);
            break;
        case 1:
            button = &data_ov014_021b4c48[self->column + 1];
            drawCursor(&sprite, button->x - 3 - self->column, button->y - 3, 0x20);
            break;
        case 2:
            button = &data_ov014_021b4c48[self->column + 3];
            drawCursor(&sprite, button->x - 3 - self->column, button->y - 3, 0x20);
            break;
        case 3:
            button = &data_ov014_021b4c48[5];
            for (j = 0; j < 3; j++) drawCursor(&sprite, button->x + j * 64, button->y - 3, 0x30 + j * 16);
            break;
        }
    }
    return 1;
}

int func_ov014_021b2dec(Pane *self) {
    int done = 0;
    switch (self->state) {
    case 0:
        ++self->timer;
        func_0208c79c((u16 *)0x0400006c, self->timer - 16);
        func_0208c79c((u16 *)0x0400106c, self->timer - 16);
        if (self->timer >= 16) {
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 1:
        if (func_ov014_021b3468(self)) self->state = 2;
        break;
    case 2:
        ++self->timer;
        func_0208c79c((u16 *)0x0400006c, -self->timer);
        func_0208c79c((u16 *)0x0400106c, -self->timer);
        if (self->timer >= 16) done = 1;
        break;
    }
    return done;
}

int func_ov014_021b2eb8(Pane *self) {
    Config config;
    int tiles;
    char *text;

    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4c90, 4, 0);
    config.mode = 8; config.base = 0; config.flag = 0; config.size = 0x20; config.unk08 = 0;
    func_0201e564(&config);
    Task_Invoke(config.task);
    {
        int map, n, i, j;
        map = func_0208dfb8() + 0x42;
        n = 20;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 20; j++) { ((u16 *)map)[j] = n; n = (u16)(n + 1); }
            map += 64;
        }
    }
    tiles = func_0208dd64();
    func_02094410(0, tiles + 0x280, 0xc80);
    func_02001cec(data_02102bb0, 20, 5);
    text = func_0202c06c(0x6a5);
    func_02004f3c(data_02102bb0, text, tiles + 0x280, 4, 4, 12);
    if (self->name[0] != 0) {
        int width = func_02005488(self->name, 12);
        func_02004f3c(data_02102bb0, self->name, tiles + 0x280, (160 - width) / 2, 20, 12);
    }
    {
        u16 n;
        int i, j;
        int map;
        map = func_0208dfb8() + 0x1c2;
        n = 120;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 20; j++) { ((u16 *)map)[j] = n++; }
            map += 64;
        }
    }
    func_ov014_021b3838(self, 0);
    {
        u16 n;
        int i, j;
        int map;
        map = func_0208dfb8() + 0x342;
        n = 220;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 20; j++) { ((u16 *)map)[j] = n++; }
            map += 64;
        }
    }
    func_ov014_021b3838(self, 1);

    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4ca4, 4, 0);
    config.mode = 6; config.base = 0x2800; config.flag = 0; config.size = 0x40; config.unk08 = -1;
    func_0201e564(&config);
    Task_Invoke(config.task);
    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4cc0, 4, 0);
    config.mode = 9; config.flag = 0; config.base = 0x3000; config.size = 0x20;
    func_0201e564(&config);
    Task_Invoke(config.task);
    func_0209445c(data_020b4634, (int *)0x05000460, 0x20);
    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4ce0, 4, 0);
    config.base = 0; config.mode = 9; config.flag = 0; config.size = 0;
    func_0201e564(&config);
    Task_Invoke(config.task);
    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4cfc, 4, 0);
    config.mode = 9; config.flag = 0; config.base = 0x1000; config.size = -1;
    func_0201e564(&config);
    Task_Invoke(config.task);
    func_0201d428(&config);
    config.task = func_02006bf0(data_ov014_021b4d18, 4, 0);
    config.mode = 9; config.flag = 0; config.base = 0x1800; config.size = -1;
    func_0201e564(&config);
    Task_Invoke(config.task);
    {
        Files files = { data_ov014_021b4bd8, data_ov014_021b4c10, data_ov014_021b4c2c, data_ov014_021b4bf4 };
        func_0201e78c();
        func_0201ef3c(&self->sprites, &self->unk3c, &self->bank, 0x3c00, 0, 2, &files, 1, 0x200, self->loaded);
    }
    {
        u32 planes = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((planes | 16) << 8);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1c00;
    }
    return 1;
}

/* Move the cursor to the button when the pen has just touched it. */
int Ov014_HitTestPrimary(Pane *self, Button *button) {
    int px;
    int py;
    func_020060f4(&px, &py);
    if (self->busy != 0) {
        return 0;
    }
    if (func_02006190() != 0 && button->x <= px && button->x + button->w > px && button->y <= py && button->y + button->h > py) {
        self->column = button->target & 0xff;
        self->row = (button->target >> 8) & 0xff;
        return 1;
    }
    return 0;
}

/* Is the released pen inside the button? */
int Ov014_HitTestSecondary(Pane *self, Button *button) {
    int px;
    int py;
    func_0200612c(&px, &py);
    if (func_02006160() != 0 && button->x <= px && button->x + button->w > px && button->y <= py && button->y + button->h > py) {
        return 1;
    }
    return 0;
}

int func_ov014_021b3468(Pane *self) {
    int i;
    Button *button;
    switch (self->busy) {
    case 0:
        if (data_02104acc.pressed) {
            u32 keys = data_02104acc.repeat;
            if (keys & 1) return func_ov014_021b369c(self);
            else if (keys & 0x40) {
                switch (self->row) {
                case 0: if (self->name[0] == 0) self->row = 2; else self->row = 3; break;
                case 1: case 2: case 3: --self->row; break;
                }
                func_020371b8(0x38, -1, 0, 1);
            } else if (keys & 0x80) {
                switch (self->row) {
                case 0: case 1: ++self->row; break;
                case 2: if (self->name[0] == 0) self->row = 0; else self->row = 3; break;
                case 3: self->row = 0; break;
                }
                func_020371b8(0x38, -1, 0, 1);
            } else if (keys & 0x30) {
                if (self->row != 1 && self->row != 2) break;
                self->column = 1 - self->column;
                func_020371b8(0x38, -1, 0, 1);
            } else if ((keys & 8) && self->name[0]) {
                if (self->row < 3) {
                    self->row = 3;
                    func_020371b8(0x38, -1, 0, 1);
                }
            }
        } else {
            button = data_ov014_021b4c48;
            for (i = 0; i < 6; i++, button++) {
                if (Ov014_HitTestSecondary(self, button)) return func_ov014_021b369c(self);
            }
        }
        break;
    case 1:
        if (func_ov014_021b474c(&data_ov014_0223505c)) self->busy = 2;
        func_ov014_021b49c4(&data_ov014_0223505c);
        break;
    case 2:
        if (func_ov014_021b4710(&data_ov014_0223505c)) {
            if (1 - data_ov014_0223505c.state) return 1;
            self->busy = 0;
        }
        break;
    }
    return 0;
}

int func_ov014_021b369c(Pane *self) {
    switch (self->row) {
    case 0:
        self->leaving = 1;
        func_ov005_021acf10((int)self->name, 0);
        func_020371b8(0x3a, -1, 0, 1);
        return 1;
    case 1: {
        int value = data_ov014_02234ff4.hair;
        if (self->column) {
            value++;
            if (value > 10) value = 1;
        } else {
            value--;
            if (value <= 0) value = 10;
        }
        data_ov014_02234ff4.hair = (u16)value;
        data_ov014_02234ff4.changed = 1;
        func_ov014_021b3838(self, 0);
        func_020371b8(0x3a, -1, 0, 1);
        break;
    }
    case 2: {
        int value = data_ov014_02234ff4.face;
        if (self->column) {
            value++;
            if (value > 10) value = 1;
        } else {
            value--;
            if (value <= 0) value = 10;
        }
        data_ov014_02234ff4.face = (u16)value;
        data_ov014_02234ff4.changed = 2;
        func_ov014_021b3838(self, 1);
        func_020371b8(0x3a, -1, 0, 1);
        break;
    }
    case 3:
        if (self->name[0]) {
            func_ov014_021b43e8(&data_ov014_0223505c);
            self->busy = 1;
            func_020371b8(0x3a, -1, 0, 1);
        }
        break;
    }
    return 0;
}

void func_ov014_021b3838(Pane *self, int which) {
    int offset = 0;
    u16 value = 0;
    int message = 0;
    Format format = data_ov014_021b4af8;
    char buf[8];
    int dest;
    char *text;
    int x;
    switch (which) {
    case 0:
        offset = 0x78;
        value = (int)data_ov014_02234ff4.hair;
        message = 0x6a7;
        break;
    case 1:
        value = (int)data_ov014_02234ff4.face;
        message = 0x6a6;
        offset = 0xdc;
        break;
    }
    dest = func_0208dd64() + (offset << 5);
    func_02094410(0, dest, 0xc80);
    func_02001cec(data_02102bb0, 0x14, 5);
    text = func_0202c06c(message);
    func_02004f3c(data_02102bb0, text, dest, 4, 4, 0xc);
    OS_SPrintf(buf, format.text, value);
    x = func_02005488(buf, 0xc);
    x = (0xa0 - x) / 2;
    func_02004f3c(data_02102bb0, buf, dest, x, 0x14, 0xc);
}
