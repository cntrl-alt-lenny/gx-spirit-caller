/* The quiz: the sheets with the questions, the drawing, the rounds and the exit.
 *
 * The four variables below belong to this file. The set-up (func_ov020_021abbe8)
 * clears the quiz object in one call of size 0xa54, which ends where the section
 * ends. The functions here reach its members by an offset from
 * data_ov020_021ae060, which mwccarm does only for variables defined in the same
 * file. */
typedef unsigned short u16;
typedef unsigned int u32;

/* A sprite of a screen, as the hardware wants it. */
typedef struct { u16 a, b, flags, d; } SpriteEntry;

/* Hands out sprite numbers while a frame is being built. */
typedef struct {
    int index;
    u16 first, last, previous, other, pad0c, saved;
    int unk10;
    int active;
    int unk18;
} Sprites;

typedef struct {
    Sprites sprites;
    SpriteEntry entries[128];
} Screen;

typedef struct {
    int unk00, unk04;
    int visible;
    int unk0c[8];
    int cell;                   /* 0x2c */
    int unk30[5];
    short x, y;                 /* 0x44 */
    int unk48[3];
} Animation;

typedef struct Cells Cells;
typedef struct { int unk00[7]; char unk1c[4]; } CellState;
typedef struct { void *vtable; int unk04, unk08, state; } Heap;
typedef struct { int unk00[18]; } Stream;

typedef struct {
    int phase;
    int text[15];               /* 0x004: text[0] holds the language */
    Screen screens[2];          /* 0x040 */
    int duration, timer;        /* 0x878: of the phase */
    int limit, remaining;       /* 0x880: the time to answer */
    int moveTime, moving;       /* 0x888: of the frame around an answer */
    int lines, page;            /* 0x890: of the question */
    int cursor, previous;
    u16 palette[16];            /* 0x8a0 */
    int pulse, period;          /* 0x8c0 */
    int round;                  /* 0x8c8: from 1 */
    u16 sizes[10];              /* 0x8cc: how many answers each round offers */
    CellState cellState;        /* 0x8e0 */
    int unk900[3];
    void *cellsTask[2];         /* 0x90c */
    void *tilesTask[2];
    Cells *cells[2];            /* 0x91c */
    int *tiles[2];              /* 0x924 */
    Animation animations[2];    /* 0x92c */
    u16 questions[10];          /* 0x9d4 */
    u16 answers[10][4];         /* 0x9e8: which text each place shows; 0 and 1 are right */
    u16 selected[10];           /* 0xa38: 0xffff when the time ran out */
    int *index;                 /* 0xa4c: the file with the place of every text */
    unsigned pressed : 1, unused : 1, advance : 1, pages : 1, next : 1, visible : 1;
    unsigned pageTouch : 1, answerTouch : 1, ticking : 1;
} Quiz;                         /* 0xa54 bytes */

typedef struct { int offset, size; } TextPlace;

/* A background or palette to load. */
typedef struct {
    void *source;
    char pad04[8];
    int offset;
    u16 size, pad12;
    u16 kind, pad16;
    int unk18;
    char pad1c[0xc];
} Load;

typedef struct {
    u32 a, b;
    char pad08[0x14];
    u32 low8 : 8, : 24;
    u32 : 23, flag : 1, : 8;
    u32 : 8, x : 4, y : 4, : 1, mid4 : 4, : 11;
} TextState;

typedef struct {
    int unk00;
    u32 language : 3, : 29;
    char pad08[0xa5c];
    u32 unka64;                 /* bits 20 to 24: which bonus is active */
    char pada68[0x10];
    struct { u16 level; u16 unk02[3]; } bonus[32];  /* 0xa78: bonus numbers have five bits */
    char padb78[0xf40];
    u32 seen[10], correct[10];  /* 0x1ab8: one bit for each question */
    u16 perfect;                /* 0x1b08 */
} Save;

/* The compiler reaches the later ones through the first. */
Heap data_ov020_021ae060 = {0};
int data_ov020_021ae070[5] = {0};
int data_ov020_021ae084[9] = {0};
Quiz data_ov020_021ae0a8 = {0};

/* Files: {tiles, cells} of the two sprite sets, and the backgrounds. */
extern void *data_ov020_021adf68[6];
/* The rows overlap: {picture, colours, cells, animations}[2]. */
extern struct { int file; int unk04[3]; } data_ov020_021adf9c[], data_ov020_021adfa0[], data_ov020_021adfa4[], data_ov020_021adfa8[];
extern const u16 data_ov020_021addc8[4];
extern const int data_ov020_021addd0[2];    /* how many animations each set has */
extern const char data_ov020_021ae040[];    /* the format of a round's number */

extern struct { char pad00[0x52]; u16 repeat, pressed; } data_02104bac;
extern struct { char pad00[0x3c]; int count; } data_021040ac;
extern struct { char pad00[0x1c]; int heap; } data_02104f1c;
extern Save data_02104f4c;
extern TextState data_02102c90;

extern void Fill32(int value, void *dest, int size);
extern void Task_Invoke(void *task);
extern void Task_InvokeLocked(void *task);
extern void *Task_PostLocked(int size, int align, int flags);
extern char *Vram_GetBankBaseCD(void);
extern void func_02001a34(int mask);
extern void func_02001bc8(u16 *out, u16 a, u16 b);
extern void func_02001c98(u32 colour, u32 shadow);
extern void func_02001d0c(TextState *text, int width, int height);
extern void func_02001d68(int language);
extern void func_02001e40(TextState *text, int *x, int *y);
extern int func_02001e5c(TextState *text);
extern int func_02004fb8(TextState *text, char *string, int x, int y, int size);
extern void func_02004fe8(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_02005088(TextState *text, char *string, char *dest, int x, int y, int size);
extern int func_020054a4(char *string, int size);
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_02006110(int *x, int *y);
extern u32 func_02006164(void);
extern u32 func_0200617c(void);
extern void *func_020061ac(void);
extern void *func_02006c0c(void *path, int align, int flags);
extern void func_02009758(int id);
extern int func_0201d47c(Load *load);
extern int func_0201e5b8(Load *load);
extern int func_0201ed3c(int **tiles, int file);
extern int func_0201ed74(Cells **cells, int file);
extern void *func_0201edac(void **data, int file);
extern void *func_0201ede4(void **data, int file);
extern int func_0202adf8(int *text);
extern void func_0202ae1c(int language);
extern char *func_0202c0c0(int id);
extern int func_02036590(u32 id, int arg);
extern int func_02037208(int id, int b, int c, int d);
extern int func_020373cc(int a, int b, int c, int d);
extern int func_02038ad4(Stream *stream, void *dest, int size);
extern void func_0207deb0(Heap *heap, int parent, int b);
extern int func_0207e3bc(Cells *cells, u32 index);
extern int func_0207e638(int *tiles, u32 index);
extern void func_0207e8b8(CellState *state);
extern int func_0207ec28(Sprites *s);
extern void func_0207ec68(Sprites *s);
extern void func_0207ed94(Sprites *s);
extern int func_0207f05c(Sprites *s, SpriteEntry *entries, u16 count);
extern int func_0207f138(Sprites *s, u16 first, u16 count, int bank);
extern void func_0207f420(void);
extern void func_0207f510(void *data, int b, int kind, int *out);
extern void func_0207f610(void *data, int b, int kind, int *out);
extern void func_0207f85c(int *p);
extern void func_0207f884(int *p);
extern u32 func_0207f934(SpriteEntry *out, u32 count, int cell, void *matrix, int *position, u16 index, int large);
extern void func_0207fce0(Animation *a, int value);
extern int func_0207fd28(Animation *a, int step);
extern void func_0207fd60(Animation *a, int cell, int *tiles);
extern void func_0208c884(u16 *reg, int value);
extern void func_0208c8cc(u32 a, u32 b, u32 c);
extern void func_0208c940(void);
extern int func_0208cc90(void);
extern void func_0208d030(u16 v);
extern void func_0208d0bc(u16 v);
extern void func_0208d138(u16 v);
extern void func_0208d1e4(int v);
extern void func_0208d7ac(u16 v);
extern void func_0208d8c0(u16 v);
extern void func_0208da2c(int v);
extern int func_0208df0c(void);
extern void *func_0208e1cc(void);
extern void *func_0208e200(void);
extern void func_02092904(void *start, int size);
extern void func_0209448c(int value, void *dest, int size);
extern void func_020944a4(const void *src, void *dest, int size);
extern void func_02094504(int value, void *dest, int size);
extern int func_02097ea4(Stream *stream, int offset, int origin);
extern int func_02097ff0(Stream *stream);
extern int func_02098038(Stream *stream, const char *name);
extern void func_02098388(Stream *stream);
extern int func_020a978c(char *dest, const char *format, ...);
extern char *func_020a6afc(char *dest, char *src);
extern int func_020a991c(void);
extern void func_ov020_021ab708(int set, int kind, int b, int c);
extern int func_ov020_021aa4a0(void *dest, signed char *src);
extern void func_ov020_021aa67c(char *path, int index);
extern void func_ov020_021aa6cc(int **file);
extern void func_ov020_021add24(u16 *src, u16 *dest, u32 packed);

/* Reads text number `sub` of a question, or only its size when there is no out. */
int func_ov020_021aa700(int question, int sub, char *out) {
    Stream file;
    char path[0x40];
    int *row;
    TextPlace *place;
    int offset, size;

    /* Seven {offset, size} pairs for each question. */
    row = data_ov020_021ae0a8.index + question * 14;
    place = (TextPlace *)(row + sub * 2);
    offset = place->offset;
    size = place->size;

    if (out == 0) return size;

    if (size <= 0) {
        *out = 0;
    } else {
        func_02098388(&file);
        func_ov020_021aa67c(path, sub + 1);
        func_02098038(&file, path);
        func_02097ea4(&file, offset, 0);
        func_02092904(out, 0x200);
        func_02038ad4(&file, out, size);
        func_02097ff0(&file);
    }

    return size;
}

/* Is the touch point inside the rectangle? */
int func_ov020_021aa7ac(int rx, int ry, int w, int h) {
    int x, y;
    func_02006110(&x, &y);
    if (x >= rx && y >= ry && x <= rx + w && y <= ry + h) return 1;
    return 0;
}

/* Which answer is being touched, or -1. */
int func_ov020_021aa80c(void) {
    u16 *sizes = data_ov020_021ae0a8.sizes;
    Quiz *q = &data_ov020_021ae0a8;

    if (sizes[data_ov020_021ae0a8.round - 1] == 4) {
        int i, y;
        for (i = 0, y = 0x1c; i < 4; i++, y += 0x28) {
            if (func_ov020_021aa7ac(8, y, 0xf0, 0x24) == 1) return i;
        }
    } else if (q->sizes[q->round - 1] == 3) {
        int y, i;
        for (i = 0, y = 0x1c; i < 3; i++, y += 0x28) {
            if (func_ov020_021aa7ac(8, y, 0xf0, 0x24) == 1) return i;
        }
    }
    return -1;
}

/* Adds one cell; a negative priority or palette keeps the cell's own. */
u32 func_ov020_021aa8f0(Sprites *s, SpriteEntry **out, int cell, int *position, int priority, int palette) {
    u32 n = func_0207f934(*out, (u16)func_0207ec28(s), cell, 0, position, 0, 0);
    if (n != 0) {
        SpriteEntry *p = *out;
        u32 i;
        if (priority >= 0 && priority != ((p->flags & 0xc00) >> 10)) {
            for (i = 0; i < n; i++, p++) {
                p->flags = (p->flags & ~0xc00) | (priority << 10);
            }
        }
        p = *out;
        if (palette >= 0 && palette != ((p->flags & 0xf000) >> 12)) {
            for (i = 0; i < n; i++, p++) {
                p->flags &= ~0xf000;
                p->flags |= palette << 12;
            }
        }
    }
    *out += n;
    return n;
}

/* The four loaders of the backgrounds. */
void func_ov020_021aa9e8(void) {
    Load load;
    void *file = func_02006c0c(data_ov020_021adf68[5], 4, 0);
    func_0201d47c(&load);
    load.kind = (load.kind & ~0xf) | 2;
    load.unk18 = load.unk18 & ~0x1c000;
    load.source = file;
    load.offset = 0x20;
    load.size = 0x180;
    load.kind = load.kind & ~0x10;
    func_0201e5b8(&load);
    Task_Invoke(file);
    func_020944a4((void *)0x05000180, data_ov020_021ae0a8.palette, 0x20);
}

/* Moves the frame to an answer and lets its colours cycle. */
void func_ov020_021aaa80(int index) {
    Quiz *q = &data_ov020_021ae0a8;
    int y = index * 40 + 24;
    if (data_ov020_021ae0a8.moveTime > 0) {
        int delta = (q->previous - index) * 40;
        int moving;
        q->moving -= 0x1000;
        if (q->moving < 0) q->moving = 0;
        moving = q->moving;
        y += delta * moving / q->moveTime;
        if (moving == 0) q->moveTime = 0;
    }
    *(volatile u32 *)0x04000018 = ((-y << 16) & 0x01ff0000) | 0x1fc;
    if (!q->ticking) {
        func_020944a4(q->palette, (void *)0x05000180, 0x20);
    } else {
        q->pulse -= 0x1000;
        if (q->pulse < 0) q->pulse = q->period;
        func_ov020_021add24(q->palette, (u16 *)0x05000180, ((u32)(u16)(q->pulse * 360 / q->period) << 16) | 0x10);
    }
}

void func_ov020_021aab7c(void) {
    Load load;
    void *file = func_02006c0c(data_ov020_021adf68[0], 4, 0);
    func_0201d47c(&load);
    load.kind = (load.kind & ~0xf) | 8;
    load.unk18 = (load.unk18 & ~0x1c000) | 0xc000;
    load.source = file;
    load.kind = load.kind | 0x10;
    func_0201e5b8(&load);
    Task_Invoke(file);
}

void func_ov020_021aabf0(int answers) {
    Load load;
    void *file;
    if (answers == 3) file = func_02006c0c(data_ov020_021adf68[3], 4, 0);
    else file = func_02006c0c(data_ov020_021adf68[1], 4, 0);
    func_0201d47c(&load);
    load.kind = load.kind & ~0xf;
    load.unk18 = (load.unk18 & ~0x1c000) | 0x8000;
    load.source = file;
    load.kind = load.kind | 0x10;
    func_0201e5b8(&load);
    Task_Invoke(file);
}

void func_ov020_021aac78(int answers) {
    Load load;
    void *file;
    if (answers == 3) file = func_02006c0c(data_ov020_021adf68[4], 4, 0);
    else file = func_02006c0c(data_ov020_021adf68[2], 4, 0);
    func_0201d47c(&load);
    load.kind = (load.kind & ~0xf) | 3;
    load.unk18 = load.unk18 & ~0x1c000;
    load.source = file;
    load.kind = load.kind & ~0x10;
    load.offset = 0;
    load.size = 0x1a0;
    func_0201e5b8(&load);
    Task_Invoke(file);
}

/* Draws the title: the round's number, or the text for the end. */
void func_ov020_021aad10(void) {
    char title[0x40];
    Quiz *q = &data_ov020_021ae0a8;
    char *vram = Vram_GetBankBaseCD();
    int width;
    Fill32(0, title, 0x40);
    if (data_ov020_021ae0a8.round <= 10) {
        func_020a978c(title, func_0202c0c0(0x6eb), q->round);
    } else {
        func_020a6afc(title, func_0202c0c0(0x6ec));
    }
    func_02001d0c(&data_02102c90, 0x1c, 3);
    func_02001d68(data_02104f4c.language);
    data_02102c90.flag = 0;
    width = func_020054a4(title, 0xe);
    func_02001c98(0xf, 1);
    func_02005088(&data_02102c90, title, vram + 0x20, (0xe0 - width) >> 1, 4, 0xe);
}

void func_ov020_021aae0c(void) {
    char *row = (char *)func_0208e200() + 0x44;
    int i;
    for (i = 0; i < 3; i++) {
        func_0209448c(0, row, 0x38);
        row += 0x40;
    }
}

void func_ov020_021aae48(void) {
    Fill32(0, Vram_GetBankBaseCD() + 0x20, 0xa80);
}

void func_ov020_021aae64(void) {
    char *p;
    int tile;
    int x;
    int y;
    p = (char *)func_0208e200() + 0x44;
    tile = 1;
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 0x1c; x++) {
            *(u16 *)p = tile | 0xf000;
            p += 2;
            tile++;
        }
        p += 8;
    }
}

/* Draws the question and works out how many rows it takes. */
void func_ov020_021aaeac(int question) {
    Quiz *q = &data_ov020_021ae0a8;
    int size;
    char *expanded;
    char *text;
    char *vram;
    int lines, height;

    vram = Vram_GetBankBaseCD();
    size = (func_ov020_021aa700(question, 0, 0) + 4) & ~3;
    Fill32(0, text = Task_PostLocked(size, 4, 0), size);
    func_ov020_021aa700(question, 0, text);
    size = (func_ov020_021aa4a0(0, (signed char *)text) + 4) & ~3;
    expanded = Task_PostLocked(size, 4, 0);
    Fill32(0, expanded, size);
    func_ov020_021aa4a0(expanded, (signed char *)text);
    func_02001d0c(&data_02102c90, 0x1b, 0x100);
    func_02001d68(data_02104f4c.language);
    data_02102c90.flag = 0;
    data_02102c90.x = 1;
    data_02102c90.y = 1;
    func_02004fb8(&data_02102c90, expanded, 1, 1, 0xe);
    func_02001e40(&data_02102c90, &lines, &height);
    if (lines > 1) height += 0xe;
    q->lines = (height + 7) >> 3;
    func_02001d0c(&data_02102c90, 0x1b, q->lines);
    func_02001d68(data_02104f4c.language);
    func_02001c98(0xf, 1);
    data_02102c90.x = 0;
    data_02102c90.y = 0;
    func_02004fe8(&data_02102c90, expanded, vram + 0xaa0, 1, 1, 0xe);
    Task_InvokeLocked(expanded);
    Task_InvokeLocked(text);
}

void func_ov020_021ab06c(void) {
    char *row = (char *)func_0208e200() + 6 + 0x100;
    int i;
    for (i = 0; i < 18; i++) {
        func_0209448c(0, row, 0x36);
        row += 0x40;
    }
}

void func_ov020_021ab0ac(void) {
    char *vram = Vram_GetBankBaseCD();
    func_0209448c(0, vram + 0xaa0, data_ov020_021ae0a8.lines * 0x360);
}

/* Shows one page of the question, 17 rows further for each. Returns the page. */
int func_ov020_021ab0d8(int page) {
    Quiz *q = &data_ov020_021ae0a8;
    char *p = (char *)func_0208e200() + 0x106;
    int tile = 0x55;
    int total = data_ov020_021ae0a8.lines;
    int remainder = total % 17;
    int rows;
    int y, x;
    page = page % ((total - remainder) / 17 + 1);
    tile += page * 0x1cb;
    if (total - page * 17 < 18)
        rows = q->lines - page * 17;
    else
        rows = 18;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < 27; x++) {
            *(u16 *)p = tile | 0xf000;
            p += 2;
            tile++;
        }
        p += 10;
    }
    for (; y < 18; y++) {
        func_0209448c(0, p, 0x36);
        p += 0x40;
    }
    return page;
}

/* Draws one answer, smaller when it takes more than one line. */
void func_ov020_021ab1dc(int place, int question, int sub) {
    int offset;
    char *base;
    int size;
    char *raw;
    char *text;
    int y;
    int height;
    base = (char *)func_0208df0c() + 0x20;
    offset = place * 0xc80;
    size = (func_ov020_021aa700(question, sub + 1, 0) + 4) & ~3;
    raw = Task_PostLocked(size, 4, 0);
    Fill32(0, raw, size);
    func_ov020_021aa700(question, sub + 1, raw);
    size = (func_ov020_021aa4a0(0, (signed char *)raw) + 4) & ~3;
    text = Task_PostLocked(size, 4, 0);
    Fill32(0, text, size);
    func_ov020_021aa4a0(text, (signed char *)raw);
    func_02001d68(data_02104f4c.language);
    data_02102c90.flag = 0;
    if (func_020054a4(text, 14) + 2 <= 200) y = 9;
    else y = 1;
    func_02001d0c(&data_02102c90, 25, 4);
    func_02001d68(data_02104f4c.language);
    func_02001c98(15, 1);
    height = 14;
    func_02004fb8(&data_02102c90, text, 2, y, height);
    if (func_02001e5c(&data_02102c90) == 0) height = 12;
    func_02005088(&data_02102c90, text, base + offset, 1, y, height);
    Task_InvokeLocked(text);
    Task_InvokeLocked(raw);
}

/* The four below draw or clear the answer at one place. The first argument, how
 * many answers there are, is not used. */
void func_ov020_021ab364(int count, int place) {
    int base = (int)func_0208e1cc();
    int offset = (place * 5 + 4) * 32 + 5;
    int tile = 1;
    int x, y;
    tile += place * 100;
    offset = base + offset * 2;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 25; x++) {
            *(u16 *)offset = tile | 0xf000;
            offset += 2;
            tile++;
        }
        offset += 14;
    }
}

void func_ov020_021ab3c8(int count, int place) {
    u16 *row = (u16 *)func_0208e1cc() + ((place * 5 + 4) * 32 + 5);
    int i;
    for (i = 0; i < 4; i++) {
        func_0209448c(0, row, 0x32);
        row += 0x20;
    }
}

void func_ov020_021ab418(int count, int place) {
    Fill32(0, (char *)func_0208df0c() + 0x20 + place * 0xc80, 0xc80);
}

void func_ov020_021ab43c(int count, int place) {
    int base = (int)func_0208e1cc();
    int offset = (place * 5 + 4) * 32 + 5;
    int tile = 1;
    int x, y;
    tile += place * 100;
    offset = base + offset * 2;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 25; x++) {
            *(u16 *)offset = tile | 0xe000;
            offset += 2;
            tile++;
        }
        offset += 14;
    }
}

/* Draws the number of one round on the result page; -1 sets the page up. */
void func_ov020_021ab4a0(int index) {
    char *vram = Vram_GetBankBaseCD();
    char text[12];
    data_ov020_021ae0a8.lines = 18;
    func_02001d0c(&data_02102c90, 27, 18);
    func_02001d68(0);
    func_02001c98(15, 1);
    if (index < 0) {
        func_0207f884(data_ov020_021ae084);
        func_0207f85c(data_ov020_021ae070);
        func_ov020_021ab708(0, 2, 0, 0);
        func_ov020_021ab0d8(0);
        return;
    }
    if (index >= 10) index = 9;
    Fill32(0, text, 12);
    func_020a978c(text, data_ov020_021ae040, index + 1);
    func_02004fe8(&data_02102c90, text, vram + 0xaa0, (index * 2 / 10) * 108 + 1, (index % 5) * 28 + 8, 14);
}

/* A mark, right or wrong, for each round up to last. */
int func_ov020_021ab5c4(int last, Sprites *s, SpriteEntry **out) {
    Quiz *q = &data_ov020_021ae0a8;
    int total = 0;
    int i;
    int position[2];
    int answer;
    int cell;
    if (last < 0) last = 0;
    else if (last >= 10) last = 9;
    for (i = 0; i <= last; i++) {
        answer = q->selected[i] == 0xffff ? 0xffff : q->answers[i][q->selected[i]];
        position[0] = (0x48 + (i * 2 / 10) * 0x6c) << 12;
        position[1] = (0x24 + (i % 5) * 0x1c) << 12;
        if (answer <= 1) {
            cell = func_0207e638(q->tiles[0], 2);
        } else {
            cell = func_0207e638(q->tiles[0], 3);
            position[0] += 0x1000;
            position[1] += 0x1000;
        }
        total += func_ov020_021aa8f0(s, out, cell, position, 0, -1);
    }
    return total;
}

/* Loads the picture and the colours of one sprite set. */
void func_ov020_021ab708(int set, int kind, int b, int c) {
    void *picture;
    void *colours;
    void *pictureTask;
    void *coloursTask;
    pictureTask = func_0201edac(&picture, data_ov020_021adf9c[set].file);
    func_0207f610(picture, b, kind, data_ov020_021ae084);
    Task_Invoke(pictureTask);
    coloursTask = func_0201ede4(&colours, data_ov020_021adfa0[set].file);
    func_0207f510(colours, c, kind, data_ov020_021ae070);
    Task_Invoke(coloursTask);
}

/* Loads the cells and the animations of one sprite set. */
void func_ov020_021ab798(int set, void **cellsTask, void **tilesTask, Cells **cells, int **tiles) {
    *cellsTask = (void *)func_0201ed74(cells, data_ov020_021adfa4[set].file);
    *tilesTask = (void *)func_0201ed3c(tiles, data_ov020_021adfa8[set].file);
}

void func_ov020_021ab7dc(void **cellsTask, void **tilesTask) {
    if (*cellsTask != 0) {
        Task_Invoke(*cellsTask);
        *cellsTask = 0;
    }
    if (*tilesTask != 0) {
        Task_Invoke(*tilesTask);
        *tilesTask = 0;
    }
}

/* The bar with the time that is left, in sixteen steps. */
int func_ov020_021ab81c(Sprites *s, SpriteEntry **out) {
    Quiz *q = &data_ov020_021ae0a8;
    int count;
    int i;
    int total;
    int position[2];
    int kind;
    if (data_ov020_021ae0a8.limit == 0)
        count = 16;
    else
        count = ((q->limit - q->remaining) << 4) / q->limit;
    position[0] = 0xc6000;
    position[1] = 0x4000;
    total = 0;
    for (i = 0; i < count; i++) {
        if (i == 0) kind = 4;
        else if (i == 15) kind = 6;
        else kind = 5;
        total += func_ov020_021aa8f0(s, out, func_0207e638(q->tiles[0], (u16)kind), position, 0, -1);
        position[0] -= 0xa000;
    }
    return total;
}

/* The marks at an answer. Each returns how many sprites it used. */
int func_ov020_021ab8f8(int place, Sprites *s, SpriteEntry **out) {
    int position[2];
    position[0] = 0xb000;
    position[1] = (place * 0x28 + 0x23) << 12;
    return func_ov020_021aa8f0(s, out, func_0207e638(data_ov020_021ae0a8.tiles[0], 2), position, 0, -1);
}

int func_ov020_021ab964(int place, Sprites *s, SpriteEntry **out) {
    int position[2];
    position[0] = 0xc000;
    position[1] = (place * 0x28 + 0x24) << 12;
    return func_ov020_021aa8f0(s, out, func_0207e638(data_ov020_021ae0a8.tiles[0], 3), position, 0, -1);
}

/* The button for the next page. */
int func_ov020_021ab9d0(Sprites *s, SpriteEntry **out) {
    int position[2];
    Quiz *q = &data_ov020_021ae0a8;
    u16 cell = data_ov020_021ae0a8.pressed == 1 ? 1 : 0;
    position[0] = 0xd8000;
    position[1] = 0;
    return func_ov020_021aa8f0(s, out, func_0207e638(q->tiles[0], cell), position, 0, -1);
}

int func_ov020_021aba54(int place, Sprites *s, SpriteEntry **out) {
    int position[2];
    position[0] = 0x24000;
    position[1] = (place * 0x28 + 0x1e) << 12;
    return func_ov020_021aa8f0(s, out, func_0207e638(data_ov020_021ae0a8.tiles[0], 8), position, 3, -1);
}

int func_ov020_021abac0(int place, Sprites *s, SpriteEntry **out) {
    int position[2];
    position[0] = 0x24000;
    position[1] = (place * 0x28 + 0x1e) << 12;
    return func_ov020_021aa8f0(s, out, func_0207e638(data_ov020_021ae0a8.tiles[0], 7), position, 3, -1);
}

int func_ov020_021abb2c(int place, Sprites *s, SpriteEntry **out) {
    int position[2];
    position[0] = 0x3000;
    position[1] = (place * 0x28 + 0x1a) << 12;
    return func_ov020_021aa8f0(s, out, func_0207e638(data_ov020_021ae0a8.tiles[0], 9), position, -1, -1);
}

int func_ov020_021abb94(Sprites *s, SpriteEntry **out) {
    int position[2];
    Animation *a = &data_ov020_021ae0a8.animations[1];
    int cell = a->cell;
    position[0] = (a->x + 0x77) << 12;
    position[1] = (a->y + 0xae) << 12;
    return func_ov020_021aa8f0(s, out, cell, position, 0, -1);
}

/* Clears the quiz, sets both screens up, and draws ten questions: first those
 * never seen, then those not yet answered right, then the rest. */
int func_ov020_021abbe8(void) {
    typedef struct { u16 v[4]; } Order;
    Order shuffled;
    Order initial;
    int k, j, i, n, a, b;
    u16 *list, *cur;
    u16 tmp;
    Quiz *q = &data_ov020_021ae0a8;
    *(volatile u32 *)0x04000000 = *(volatile u32 *)0x04000000 & ~0x1f00;
    *(volatile u32 *)0x04001000 = *(volatile u32 *)0x04001000 & ~0x1f00;
    Fill32(0, q, sizeof(Quiz));
    func_0207deb0(&data_ov020_021ae060, data_02104f1c.heap, 4);
    func_0207f884(data_ov020_021ae084);
    func_0207f85c(data_ov020_021ae070);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    func_0207e8b8(&data_ov020_021ae0a8.cellState);
    func_02094504(0x200, (void *)0x07000000, 0x400);
    func_02094504(0x200, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    func_0208da2c(1);
    func_0208d8c0(2);
    func_0208d138(4);
    func_0208d0bc(8);
    func_0208d7ac(0x40);
    func_0208d030(0x80);
    {
        u16 power = *(volatile u16 *)0x04000304;
        power = power & ~0x8000;
        *(volatile u16 *)0x04000304 = power;
    }
    func_0208c8cc(1, 0, 0);
    {
        volatile u16 *bg = (volatile u16 *)0x04000008;
        bg[0] = (bg[0] & 0x43) | 0x3e80;
        bg[1] = (bg[1] & 0x43) | 0x3d04;
        bg[2] = (bg[2] & 0x43) | 0x1c0c;
        bg[3] = (bg[3] & 0x43) | 0x1f10;
        *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0x1f10;
        *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x1e80;
    }
    func_02001a34(14);
    func_02001bc8((u16 *)0x050001e0, 0x7fff, 0x421);
    func_02001bc8((u16 *)0x050001c0, 0x3def, 0x421);
    func_02001bc8((u16 *)0x050005e0, 0x7fff, 0x421);
    func_0202adf8(data_ov020_021ae0a8.text);
    data_ov020_021ae0a8.text[0] = data_02104f4c.language;
    func_0202ae1c(data_ov020_021ae0a8.text[0]);
    func_02005bfc(1);
    func_02005bfc(2);
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffcfffef) | 0x200010;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_0207f420();
    func_0207f138(&data_ov020_021ae0a8.screens[0].sprites, 0, 0x80, 0);
    func_0207f138(&data_ov020_021ae0a8.screens[1].sprites, 0, 0x80, 1);
    data_ov020_021ae0a8.phase = 0;
    n = 0;
    if (((data_02104f4c.unka64 & 0x1f00000) >> 20) == 8) {
        if (data_02104f4c.bonus[8].level != 1) {
            if (data_02104f4c.bonus[8].level != 2) n = 3;
            else n = 10;
        } else n = 5;
    }
    for (i = 0; i < n; i++) q->sizes[i] = 3;
    for (; i < 10; i++) q->sizes[i] = 4;
    for (i = 0; i < 100; i++) {
        a = func_020a991c() % 10;
        b = func_020a991c() % 10;
        tmp = q->sizes[a];
        q->sizes[a] = q->sizes[b];
        q->sizes[b] = tmp;
    }
    func_ov020_021aa6cc(&q->index);
    {
        int counts[3] = {0, 0, 0};
        list = Task_PostLocked(0x20c, 4, 0);
        cur = list;
        for (i = 1; i < 0x106; i++) {
            u32 mask = 1u << (i & 31);
            if (i >= 0x51 && i <= 0x55) {
                data_02104f4c.seen[i >> 5] &= ~mask;
                data_02104f4c.correct[i >> 5] &= ~mask;
            } else if (!(data_02104f4c.seen[i >> 5] & mask)) {
                *cur++ = i;
                counts[0]++;
            }
        }
        if (counts[0] < 10) {
            for (i = 1; i < 0x106; i++) {
                if ((data_02104f4c.seen[i >> 5] & (1u << (i & 31))) && !(data_02104f4c.correct[i >> 5] & (1u << (i & 31)))) {
                    *cur++ = i;
                    counts[1]++;
                }
            }
        }
        if (counts[0] + counts[1] < 10) {
            for (i = 1; i < 0x106; i++) {
                if ((data_02104f4c.seen[i >> 5] & (1u << (i & 31))) && (data_02104f4c.correct[i >> 5] & (1u << (i & 31)))) {
                    *cur++ = i;
                    counts[2]++;
                }
            }
        }
        cur = list;
        for (j = 0; j < 3; j++) {
            if (counts[j] != 0) {
                int t;
                for (t = 0; t < 0x20c; t++) {
                    u16 *first = cur + func_020a991c() % counts[j];
                    u16 *second = cur + func_020a991c() % counts[j];
                    tmp = *first;
                    *first = *second;
                    *second = tmp;
                }
                cur += counts[j];
            }
        }
        func_020944a4(list, q->questions, sizeof(q->questions));
        for (i = 0; i < 100; i++) {
            u16 from = func_020a991c() % 10;
            u16 to = func_020a991c() % 10;
            tmp = q->questions[from];
            q->questions[from] = q->questions[to];
            q->questions[to] = tmp;
        }
    }
    initial = *(const Order *)data_ov020_021addc8;
    for (k = 0; k < 10; k++) {
        /* Text 2 is a second right answer; not every question has one. */
        if (func_ov020_021aa700(q->questions[k], 2, 0)) q->answers[k][0] = func_020a991c() & 1;
        else q->answers[k][0] = 0;
        if (func_ov020_021aa700(q->questions[k], 6, 0)) {
            int m;
            shuffled = initial;
            for (m = 0; m < 100; m++) {
                u16 from = func_020a991c() & 3;
                u16 to = func_020a991c() & 3;
                tmp = shuffled.v[from];
                shuffled.v[from] = shuffled.v[to];
                shuffled.v[to] = tmp;
            }
            q->answers[k][1] = shuffled.v[0];
            q->answers[k][2] = shuffled.v[1];
            q->answers[k][3] = shuffled.v[2];
        } else {
            q->answers[k][1] = 2;
            q->answers[k][2] = 3;
            q->answers[k][3] = 4;
        }
    }
    Task_InvokeLocked(list);
    return 1;
}

/* Loads the pictures. */
int func_ov020_021ac394(void) {
    int i, j;
    Animation *a, *first;
    int count;
    Quiz *q = &data_ov020_021ae0a8;
    int **tiles;
    Cells **cells;
    void **tilesTask, **cellsTask;
    func_ov020_021ab708(0, 1, 0, 0);
    func_ov020_021ab708(1, 2, 0, 0);
    tiles = data_ov020_021ae0a8.tiles;
    cells = data_ov020_021ae0a8.cells;
    tilesTask = data_ov020_021ae0a8.tilesTask;
    cellsTask = data_ov020_021ae0a8.cellsTask;
    for (i = 0; i < 2; i++, tiles++, cells++, tilesTask++, cellsTask++) {
        func_ov020_021ab798(i, cellsTask, tilesTask, cells, tiles);
    }
    /* Set in two steps: written as one address it does not match. */
    first = (Animation *)q;
    first = ((Quiz *)first)->animations;
    for (i = 0; i < 2; i++, first++) {
        count = data_ov020_021addd0[i];
        j = 0;
        if (j < count) {
            a = first;
            do {
                func_0207fd60(a, func_0207e3bc(q->cells[i], (u16)j), q->tiles[i]);
                func_0207fce0(a, 0x1000);
                a->visible = 1;
                a++;
                j++;
            } while (j < count);
        }
    }
    func_ov020_021aa9e8();
    func_ov020_021aabf0(4);
    func_ov020_021aac78(4);
    func_ov020_021aab7c();
    data_ov020_021ae0a8.duration = 0x1e000;
    data_ov020_021ae0a8.timer = 0x1e000;
    func_0208c884((u16 *)0x0400006c, -16);
    func_0208c884((u16 *)0x0400106c, -16);
    return 1;
}

/* One frame of the fade that brings the quiz in. */
int func_ov020_021ac4fc(void) {
    int i;
    Quiz *q = &data_ov020_021ae0a8;
    int done = 0;
    Screen *screen = data_ov020_021ae0a8.screens;
    SpriteEntry *out[2];
    int counts[2] = {0, 0};
    int brightness;
    for (i = 0; i < 2; screen++, i++) {
        func_0207ed94(&screen->sprites);
        func_0207ec68(&screen->sprites);
    }
    out[0] = q->screens[0].entries;
    out[1] = q->screens[1].entries;
    counts[0] += func_ov020_021ab81c(&q->screens[0].sprites, out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) func_0207f05c(&q->screens[i].sprites, q->screens[i].entries, (u16)counts[i]);
    }
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x1b00;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 1;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 2;
    *(volatile u16 *)0x0400000c = *(volatile u16 *)0x0400000c & ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1900;
    *(volatile u16 *)0x04001008 = *(volatile u16 *)0x04001008 & ~3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 1;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 2;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    func_0208c940();
    *(volatile u32 *)0x04001000 |= 0x10000;
    q->timer -= 0x1000;
    if (q->timer < 0) q->timer = 0;
    brightness = -(q->timer << 4) / q->duration;
    func_0208c884((u16 *)0x0400006c, brightness);
    func_0208c884((u16 *)0x0400106c, brightness);
    if (q->timer == 0) {
        func_0208c884((u16 *)0x0400006c, 0);
        func_0208c884((u16 *)0x0400106c, 0);
        q->phase = 1;
        func_020373cc(0x1b, 1, 0, -1);
        done = 1;
    }
    return done;
}

static inline int getPlanes(void) {
    return (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void setPlanes(int planes) {
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | (planes << 8);
}

static inline void setTime(int time) {
    data_ov020_021ae0a8.duration = time;
    data_ov020_021ae0a8.timer = time;
}

/* One frame of the quiz: the input, the phase and the drawing. */
int func_ov020_021ac71c(void) {
    Quiz *q = &data_ov020_021ae0a8;
    int handled = 0;
    int done = 0;
    SpriteEntry *out[2];
    int counts[2] = {0, 0};
    int i;
    Screen *screen = data_ov020_021ae0a8.screens;

    for (i = 0; i < 2; i++) {
        func_0207ed94(&screen->sprites);
        func_0207ec68(&screen->sprites);
        screen++;
    }
    q->next = 0;
    if (func_02006164()) {
        if (q->pages == 1 && q->answerTouch == 0 && func_ov020_021aa7ac(216, 0, 35, 25) == 1) {
            q->pageTouch = 1;
            q->pressed = 1;
            q->next = 1;
            handled = 1;
        }
    } else if (func_020061ac()) {
        if (q->pageTouch == 1)
            q->pressed = func_ov020_021aa7ac(216, 0, 35, 25) == 1 ? 1 : 0;
    } else if (func_0200617c()) {
        if (q->pageTouch == 1) {
            q->pageTouch = 0;
            q->pressed = 0;
        }
        handled = 1;
    }
    if (q->phase == 6) {
        if (func_02006164()) {
            if (q->pageTouch == 0 && q->answerTouch == 0) {
                int index = func_ov020_021aa80c();
                if (index != -1) {
                    q->previous = q->cursor;
                    q->cursor = index;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    q->answerTouch = 1;
                    handled = 1;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        } else if (func_020061ac()) {
            handled = 1;
            if (q->answerTouch == 1) {
                int index = func_ov020_021aa80c();
                if (index != -1 && index != q->cursor) {
                    q->previous = q->cursor;
                    q->cursor = index;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    q->answerTouch = 1;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        } else if (func_0200617c()) {
            if (q->answerTouch == 1) {
                q->answerTouch = 0;
                q->advance = 1;
            }
            handled = 1;
        }
    }
    if (!handled) {
        if (q->phase == 6) {
            if (data_02104bac.pressed & 1) {
                q->answerTouch = 0;
                q->advance = 1;
            } else if (q->moving == 0) {
                int last = q->sizes[q->round - 1] - 1;
                if ((data_02104bac.repeat & 0x80) && q->cursor < last) {
                    q->previous = q->cursor;
                    q->cursor++;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    func_02037208(0x38, -1, 0, 1);
                } else if ((data_02104bac.repeat & 0x40) && q->cursor > 0) {
                    q->previous = q->cursor;
                    q->cursor--;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        }
        if (q->pageTouch == 0 && q->pages == 1 && (data_02104bac.pressed & 0x800))
            q->next = 1;
    }
    if (q->next == 1) {
        func_ov020_021ab06c();
        q->page = func_ov020_021ab0d8(q->page + 1);
        func_02037208(0x35, -1, 0, 1);
    }

    out[0] = q->screens[0].entries;
    out[1] = q->screens[1].entries;
    switch (q->phase) {
    case 1:
        func_ov020_021aae0c();
        func_ov020_021aae48();
        func_ov020_021ab06c();
        func_ov020_021ab0ac();
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            func_ov020_021ab3c8(q->sizes[q->round - 1], i);
            func_ov020_021ab418(q->sizes[q->round - 1], i);
        }
        q->page = 0;
        q->pages = 0;
        q->visible = 0;
        q->cursor = 0;
        q->moving = 0;
        q->moveTime = 1;
        q->ticking = 0;
        q->advance = 1;
        break;
    case 2:
        if (q->timer == q->duration) {
            func_ov020_021aad10();
            func_ov020_021aae64();
        }
        q->timer -= 0x1000;
        if (q->timer <= 0) {
            q->advance = 1;
            func_02037208(0x94, -1, 0, 1);
        }
        break;
    case 3:
        q->remaining += 0x1000;
        if (q->remaining >= q->limit) {
            q->remaining = q->limit;
            q->timer -= 0x1000;
            if (q->timer <= 0) {
                func_02037208(0x95, -1, 0, 1);
                q->advance = 1;
            }
        }
        break;
    case 4:
        if (q->timer == q->duration) {
            func_ov020_021aaeac(q->questions[q->round - 1]);
            func_ov020_021ab0d8(q->page);
            q->pages = q->lines > 18 ? 1 : 0;
        }
        q->timer -= 0x1000;
        if (q->timer <= 0) {
            q->advance = 1;
            if (q->sizes[q->round - 1] == 3) {
                func_ov020_021aabf0(3);
                func_ov020_021aac78(3);
            }
        }
        break;
    case 5: {
        int question = q->questions[q->round - 1];
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            func_ov020_021ab1dc(i, question, q->answers[q->round - 1][i]);
            func_ov020_021ab364(q->sizes[q->round - 1], i);
        }
        q->advance = 1;
        break;
    }
    case 6: {
        int old = (q->remaining << 4) / q->limit;
        int now;
        q->remaining -= 0x1000;
        now = (q->remaining << 4) / q->limit;
        if (now < 5) q->ticking = 1;
        if (old != now && q->ticking == 1) func_02037208(0x96, -1, 0, 1);
        if (q->remaining < 0) q->advance = 1;
        break;
    }
    case 7:
        if (q->moving > 0) {
            func_ov020_021aaa80(q->cursor);
        } else {
            int selection = q->selected[q->round - 1];
            q->visible = 0;
            if (selection != 0xffff) {
                if (q->timer < (q->duration >> 1) || !(q->timer & 0x2000))
                    counts[0] += func_ov020_021abb2c(selection, &q->screens[0].sprites, &out[0]);
            } else {
                q->timer = 0;
            }
            q->timer -= 0x1000;
            if (q->timer < 0) q->advance = 1;
        }
        break;
    case 8:
        if (q->timer == q->duration) {
            for (i = 0; i < q->sizes[q->round - 1]; i++) {
                if (q->answers[q->round - 1][i] > 1) {
                    func_ov020_021ab43c(q->sizes[q->round - 1], i);
                    if (i == q->selected[q->round - 1]) func_02037208(0xbe, -1, 0, 1);
                } else if (i == q->selected[q->round - 1]) {
                    func_02037208(0xbd, -1, 0, 1);
                }
            }
            if (q->selected[q->round - 1] == 0xffff) func_02037208(0xbe, -1, 0, 1);
        }
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            if (q->answers[q->round - 1][i] <= 1) {
                counts[0] += func_ov020_021aba54(i, &q->screens[0].sprites, &out[0]);
                counts[0] += func_ov020_021ab8f8(i, &q->screens[0].sprites, &out[0]);
            } else {
                counts[0] += func_ov020_021abac0(i, &q->screens[0].sprites, &out[0]);
                if (i == q->selected[q->round - 1])
                    counts[0] += func_ov020_021ab964(i, &q->screens[0].sprites, &out[0]);
            }
        }
        if (q->selected[q->round - 1] != 0xffff)
            counts[0] += func_ov020_021abb2c(q->selected[q->round - 1], &q->screens[0].sprites, &out[0]);
        q->timer -= 0x1000;
        if (q->timer < 0) {
            q->remaining = 0;
            func_ov020_021aabf0(4);
            func_ov020_021aac78(4);
            q->advance = 1;
        }
        break;
    case 9:
        if (q->timer == q->duration) {
            Save *save;
            func_ov020_021aae0c();
            func_ov020_021aae48();
            func_ov020_021ab06c();
            func_ov020_021ab0ac();
            for (i = 0; i < q->sizes[q->round - 1]; i++) {
                func_ov020_021ab3c8(q->sizes[q->round - 1], i);
                func_ov020_021ab418(q->sizes[q->round - 1], i);
            }
            q->page = 0;
            q->pages = 0;
            q->visible = 0;
            q->cursor = 0;
            q->moving = 0;
            q->moveTime = 1;
            func_ov020_021ab4a0(-1);
            save = &data_02104f4c;
            for (i = 0; i < 10; i++) {
                int id = q->questions[i];
                save->seen[id >> 5] |= 1 << (id & 31);
                if (q->answers[i][q->selected[i]] <= 1) save->correct[id >> 5] |= 1 << (id & 31);
            }
            q->round++;
            func_ov020_021aad10();
            func_ov020_021aae64();
            func_ov020_021ab4a0(0);
            q->timer -= 0x1000;
        } else {
            int timer, old, now;
            old = q->timer * 20 / q->duration - 10;
            timer = q->timer -= 0x1000;
            now = timer * 20 / q->duration - 10;
            if (timer < 0) {
                counts[1] += func_ov020_021ab5c4(9, &q->screens[1].sprites, &out[1]);
                q->advance = 1;
            } else {
                int last = 9 - old;
                int current = 9 - now;
                if (last >= 10) last = 9;
                if (current >= 10) current = 9;
                if (current != last) {
                    for (i = last + 1; i <= current; i++) func_ov020_021ab4a0(i);
                }
                counts[1] += func_ov020_021ab5c4(current, &q->screens[1].sprites, &out[1]);
            }
        }
        break;
    }

    counts[0] += func_ov020_021ab81c(&q->screens[0].sprites, &out[0]);
    if (q->visible == 1) {
        setPlanes(getPlanes() | 4);
        func_ov020_021aaa80(q->cursor);
    } else {
        setPlanes(getPlanes() & ~4);
    }
    if (q->pages == 1) {
        counts[0] += func_ov020_021ab9d0(&q->screens[0].sprites, &out[0]);
        counts[1] += func_ov020_021abb94(&q->screens[1].sprites, &out[1]);
    }
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) func_0207f05c(&q->screens[i].sprites, q->screens[i].entries, (u16)counts[i]);
    }
    {
        Animation *animation;
        int n, k, j;
        for (k = 0; k < 2; k++) {
            n = data_ov020_021addd0[k];
            j = 0;
            if (j < n) {
                animation = &q->animations[k];
                do {
                    func_0207fd28(animation, 0x1000);
                    j++;
                    animation++;
                } while (j < n);
            }
        }
    }
    if (q->advance == 1) {
        q->advance = 0;
        switch (q->phase) {
        case 1:
            q->round++;
            setTime(0x28000);
            q->phase = 2;
            break;
        case 2:
            q->limit = 0x1e000;
            q->remaining = 0;
            setTime(0x1e000);
            q->phase = 3;
            break;
        case 3:
            setTime(0x3c000);
            q->phase = 4;
            break;
        case 4:
            if (q->sizes[q->round - 1] != 0) {
                int round = q->round - 1;
                for (i = 0; i < 100; i++) {
                    int a = func_020a991c() % q->sizes[q->round - 1];
                    int b = func_020a991c() % q->sizes[q->round - 1];
                    u16 tmp = q->answers[round][a];
                    q->answers[round][a] = q->answers[round][b];
                    q->answers[round][b] = tmp;
                }
            }
            q->phase = 5;
            break;
        case 5: {
            int extra;
            q->visible = 1;
            if (((data_02104f4c.unka64 & 0x1f00000) >> 20) != 2) {
                extra = 0;
            } else {
                u16 level = data_02104f4c.bonus[2].level;
                if (level != 1) {
                    extra = level != 2 ? 180 : 720;
                } else {
                    extra = 360;
                }
            }
            data_ov020_021ae0a8.limit = (extra + 720) << 12;
            data_ov020_021ae0a8.remaining = (extra + 720) << 12;
            q->period = 0x1e000;
            q->pulse = 0x1e000;
            q->phase = 6;
            break;
        }
        case 6:
            if (q->remaining < 0) {
                q->selected[q->round - 1] = 0xffff;
                q->visible = 0;
            } else {
                q->selected[q->round - 1] = q->cursor;
                func_02037208(0x3a, -1, 0, 1);
            }
            setTime(0x5a000);
            q->phase = 7;
            break;
        case 7:
            setTime(0xb4000);
            q->phase = 8;
            break;
        case 8:
            if (q->round != 10) {
                q->phase = 1;
            } else {
                setTime(0x258000);
                q->phase = 9;
            }
            break;
        case 9:
            q->phase = 10;
            setTime(0x3c000);
            func_02036590(0x08f00000, 60);
            func_02036590(0x08f00003, 60);
            done = 1;
            break;
        }
    }
    return done;
}

/* One frame of the fade that takes the quiz out. */
int func_ov020_021ad780(void) {
    Quiz *q = &data_ov020_021ae0a8;
    int done = 0;
    SpriteEntry *out[2];
    int counts[2] = {0, 0};
    int i;
    Screen *screen = data_ov020_021ae0a8.screens;
    int brightness;
    for (i = 0; i < 2; i++) {
        func_0207ed94(&screen->sprites);
        func_0207ec68(&screen->sprites);
        screen++;
    }
    out[0] = q->screens[0].entries;
    out[1] = q->screens[1].entries;
    counts[0] += func_ov020_021ab81c(&q->screens[0].sprites, out);
    counts[1] += func_ov020_021ab5c4(9, &q->screens[1].sprites, &out[1]);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) func_0207f05c(&q->screens[i].sprites, q->screens[i].entries, (u16)counts[i]);
    }
    q->timer -= 0x1000;
    if (q->timer < 0) q->timer = 0;
    brightness = -16 - -(q->timer << 4) / q->duration;
    func_0208c884((u16 *)0x0400006c, brightness);
    func_0208c884((u16 *)0x0400106c, brightness);
    if (!q->timer) {
        setPlanes(0);
        func_0208c884((u16 *)0x0400006c, -16);
        *(volatile u32 *)0x04001000 &= ~0x1f00;
        func_0208c884((u16 *)0x0400106c, -16);
        done = 1;
    }
    return done;
}

/* Releases the files, counts the right answers and records a perfect result. */
int func_ov020_021ad910(void) {
    Quiz *q = &data_ov020_021ae0a8;
    int i;
    void **tilesTask = data_ov020_021ae0a8.tilesTask;
    void **cellsTask = data_ov020_021ae0a8.cellsTask;
    for (i = 0; i < 2; i++) {
        func_ov020_021ab7dc(cellsTask, tilesTask);
        tilesTask++;
        cellsTask++;
    }
    data_021040ac.count = 0;
    for (i = 0; i < 10; i++) {
        if (q->answers[i][q->selected[i]] <= 1) data_021040ac.count++;
    }
    if (data_021040ac.count == 10) {
        Save *save = &data_02104f4c;
        func_02009758(16);
        if (data_02104f4c.perfect < 0x7fff) save->perfect++;
        if (save->perfect >= 10) func_02009758(17);
    }
    if (q->index != 0) {
        Task_Invoke(q->index);
        q->index = 0;
    }
    return 1;
}
