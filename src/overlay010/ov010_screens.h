/* What the overlay's two list screens share: the types of the objects they hold
 * and the functions they call. Each screen's own state is in its own file. */
#ifndef OV010_SCREENS_H
#define OV010_SCREENS_H

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { short left, top, right, bottom; } Rect;
typedef struct { int a, b; } SpriteEntry;
typedef struct { u16 v[2]; } Cells2;
typedef struct { u16 v[6]; } Cells6;
typedef struct { u32 v[3]; } Ids3;
typedef struct { u16 priority:2, rest:14; } BgControl;

/* Hands out sprite numbers while a frame is being built. */
typedef struct {
    int index;
    u16 first, last, previous, other, pad0c, saved;
    int unk10;
    int active;
    int unk18;
} Sprites;

/* A sprite animation. */
typedef struct {
    int unk00, unk04;
    int visible;
    int unk0c[8];
    int frame;
    int unk30[9];
} Animation;

typedef struct {
    int unk00[2];
    int mode, state, trigger;
    void (*callback)(int);
    int target;
    short x, y;
    u16 width, height;
} Button;

typedef struct {
    int unk00, scroll;
    int unk08;
    int position;
    int unk10[2];
    int active;
    int unk1c[6];
    Rect rect[5];
    int unk5c[5];
    unsigned dirty:1, disabled:1, rest:30;
    int cells[6];
    int hit[6];
} ScrollBar;

/* The selection frame that moves over the list. */
typedef struct {
    int unk00[11];
    void *cell;
    int unk30[9];
    short x, y, right, bottom;
    int index, min, max, state;
    short height, pad6e;
    int timer;
    unsigned disabled:1, rest:31;
} Cursor;

/* The visible part of the tree: overlay 5 draws it. */
typedef struct {
    void *layout;
    int unk04[2];
    short x0, y0, x1, y1;
    u16 width, height;
    int vram0, vram1;
    u16 *map;
    u16 palette, pad26;
    int unk28[2];
    int x, position;
    u16 used, unk3a;
    int unk3c[4];
    int unk4c[2];
    int state;
    int unk58;
    u16 mode:2, unk5c2:1, unk5c3:1, unk5c4:2, columns:4, unk5c10:6;
    u16 pad5e;
} List;

typedef struct { int key, prev, next, used, f10, f14, f18; } Entry;
/* A place among the children of one entry. */
typedef struct { Entry *cur, *next; int unk08; } Cursor3;
typedef struct Layout Layout;
typedef struct Cells Cells;
typedef struct { unsigned int unk00[8]; unsigned int flags; int unk24[3]; } TextState;
typedef struct { int unk00[18]; } Stream;
typedef struct { int unk00[5]; int phase; } CardPage;

extern struct { char pad[0x52]; u16 repeat, pressed, held; } data_02104bac;
typedef struct {
    int unk00;
    u32 language:3, rest:29;
    char pad08[0x1860];
    u32 owned1[8], open1[8];    /* first screen: one bit for each entry */
    u32 owned2[2], seen2[2], open2[2];
    u16 complete1:4, rest18c0:12;
    u16 complete2:4, rest18c2:12;
} Save;
extern Save data_02104f4c;
extern struct { char pad[0x60]; int blend, fade, fadeLength; int (*next)(void); } data_ov010_021b8d44;
extern Layout data_ov005_021b1db4;
extern List data_ov005_021b1ddc;
extern ScrollBar data_ov010_021b8c2c;
extern TextState data_02102c90;

extern void Copy32(const void *src, void *dest, int size);
extern void Fill32(int value, void *dest, int size);
extern int Strlen(char *text);
extern void Task_InvokeLocked(void *task);
extern void *Task_PostLocked(int size, int align, int flags);
extern void *Vram_GetBankBaseCD(void);
extern void func_02001bc8(u16 *out, u16 a, u16 b);
extern void func_02001d0c(TextState *text, int width, int height);
extern void func_02001d68(int language);
extern void func_02001dc4(TextState *text, u32 value);
extern void func_02001ddc(TextState *text, char *string, char *dest, u32 x, u32 y, u32 size, void *draw);
extern void func_02004f58(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_02004fe8(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_02005088(void *a, int b, int c, int d, int e, int f);
extern int func_020054a4(char *string, int size);
extern int func_020055b4(TextState *text);
extern void func_02005bfc(int flags);
extern u32 func_02006194(void);
extern void func_0200a7a4(u32 *out);
extern void func_02012560(int a, int b);
extern int func_0201261c(void);
/* Declared void where it is defined, but it leaves its callee's result in r0. */
extern int func_020139b4(void);
extern int func_0202adf8(int *text);
extern char *func_0202c0c0(int id);
extern int func_02037208(int id, int b, int c, int d);
extern int func_020373cc(int a, int b, int c, int d);
extern int func_0207e3bc(Cells *cells, u32 index);
extern int func_0207e638(int *tiles, u32 index);
extern void func_0207ec68(Sprites *s);
extern void func_0207ed94(Sprites *s);
extern int func_0207f05c(Sprites *s, SpriteEntry *entries, u16 count);
extern int func_0207f138(Sprites *s, u16 first, u16 count, int bank);
extern void func_0207f420(void);
extern void func_0207fce0(Animation *a, int value);
extern int func_0207fd28(Animation *a, int step);
extern void func_0207fd60(Animation *a, int cell, int *tiles);
extern int func_0208c844(volatile u16 *reg);
extern void func_0208c884(u16 *reg, int value);
extern void func_0208d030(u16 v);
extern void func_0208d0bc(u16 v);
extern void func_0208d138(u16 v);
extern void func_02094504(int value, void *dest, int size);
extern void func_02001c98(u32 colour, u32 shadow);
extern void func_02001e40(TextState *text, int *x, int *y);
extern int func_02004fb8(TextState *text, char *string, int x, int y, int size);
extern void func_02005210(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_0200a488(u32 *owned, u32 *open);
extern CardPage *func_0202c93c(void);
extern void func_0202c9c0(int active);
extern int func_0202cdf8(void);
extern void func_0202ce24(void);
extern int func_0202d9a0(void);
extern int func_0202d9f8(void);
extern int func_02038ad4(Stream *stream, void *dest, int size);
extern void *func_0208e200(void);
extern void func_0208e318(int *reg, int first, int second, int a, int b);
extern void func_0208f2a8(void);
extern void func_0208f2f4(void *source, int offset, int size);
extern void func_0208f368(void);
extern void func_02092904(void *start, int size);
extern void func_020945f4(void *dest, int value, int size);
extern int func_02097ea4(Stream *stream, int offset, int origin);
extern int func_02097ff0(Stream *stream);
extern int func_02098038(Stream *stream, char *name);
extern void func_02098388(Stream *stream);
extern char *func_020a6a28(char *text, char *pattern);
extern char *func_020a6afc(char *dest, char *src);
/* The compiler's signed division: the quotient is in r0, the remainder in r1. */
extern long long func_020b3870(int a, int b);

extern void func_ov005_021aaf08(Layout *layout);
extern void func_ov005_021aaf40(Layout *layout);
extern void func_ov005_021aaf6c(Layout *layout, int file);
extern int func_ov005_021ab0fc(Layout *layout);
extern int func_ov005_021ab108(Layout *layout, int mask);
extern int func_ov005_021ab260(Layout *layout, int key);
extern int func_ov005_021ab274(Layout *layout, int key, Cursor3 *child);
extern int func_ov005_021ab2e0(Layout *layout, Cursor3 *child);
extern int func_ov005_021ab318(Layout *layout, int key);
extern void func_ov005_021ab32c(Layout *layout, int key, int mask);
extern void func_ov005_021ab354(Layout *layout, int key, int mask);
extern u16 func_ov005_021ab384(Layout *layout, int key, u32 mask);
extern int func_ov005_021ab3a0(Layout *layout, int key);
extern int func_ov005_021ab3b4(Layout *layout, int key);
extern void func_ov005_021ab3e8(List *list, Layout *layout, Rect *area, int mode, int palette, void *callback);
extern void func_ov005_021ab6ac(List *list);
extern int func_ov005_021ab858(List *list, int step, Sprites *s, SpriteEntry **out);
extern void func_ov005_021abb00(List *list);
extern void func_ov005_021abbfc(List *list);
extern void func_ov005_021abc68(List *list, int x, int position);
extern void func_ov005_021abc74(List *list, int *x, int *position);
extern void func_ov005_021abe5c(List *list);
extern void func_ov005_021ac91c(List *list);
extern int func_ov005_021ac984(List *list);
/* Returns a constant, so its definition takes nothing; the callers pass a list. */
extern int func_ov005_021ac9c8(List *list);
extern int func_ov005_021ac9d0(List *list, int index);
extern int func_ov005_021ac9dc(List *list, int key);
extern void func_ov005_021aca30(List *list, int step);
extern void func_ov005_021aca64(List *list, int step);
extern void func_ov005_021acacc(List *list, void *callback);
extern void func_ov005_021acad4(List *list, void *callback);
extern void func_ov005_021acadc(List *list, int count, int *frames, Cells *cells, int *tiles);

extern void func_ov010_021b235c(ScrollBar *bar);
extern int func_ov010_021b238c(ScrollBar *bar);
extern void func_ov010_021b23f4(ScrollBar *bar, int position);
extern void func_ov010_021b2450(ScrollBar *bar, int min, int max);
extern void func_ov010_021b2490(ScrollBar *bar, int length);
extern void func_ov010_021b2514(ScrollBar *bar, int part, int x, int y);
extern void func_ov010_021b25f8(ScrollBar *bar, int *tiles, u16 *cells);
extern int func_ov010_021b2480(ScrollBar *bar);
extern int func_ov010_021b2488(ScrollBar *bar);
extern int func_ov010_021b24f4(ScrollBar *bar);
extern int func_ov010_021b2df8(int card);
extern int func_ov010_021b2630(ScrollBar *bar, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b2864(Button *button);
extern void func_ov010_021b287c(Button *button, void (*callback)(void), int target);
extern void func_ov010_021b2888(Button *button, int mode);
extern void func_ov010_021b2890(Button *button, u16 x, u16 y, u16 width, u16 height);
extern void func_ov010_021b28f0(Button *button, int *tiles, u16 *cells);
extern int func_ov010_021b2924(Button *button, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b2c18(int kind, int which, Rect *rect, int tile, int palette);
extern void func_ov010_021b2db8(int bg, int value, int size);
extern int func_ov010_021b2ddc(int bg);
extern void func_ov010_021b32ac(int state, int alt, int kind);
extern void func_ov010_021b34dc(int a, int b, int c);
extern void func_ov010_021b3564(void **cellsTask, void **tilesTask, Cells **cells, int **tiles);
extern void func_ov010_021b35a4(void **cellsTask, void **tilesTask, Cells **cells, int **tiles);
extern void func_ov010_021b35e4(int bg, Rect *rect, int tile, int palette);
extern void func_ov010_021b3660(Cursor *cursor);
extern void func_ov010_021b2860(Button *button);
extern void func_ov010_021b3664(Cursor *cursor, Cells *cells, int *tiles);
extern void func_ov010_021b36e4(Cursor *cursor, Rect *area);
extern void func_ov010_021b3734(Cursor *cursor, int min, int max);
extern int func_ov010_021b3774(Cursor *cursor, int step, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b3998(Cursor *cursor);
extern int func_ov010_021b39c0(Cursor *cursor);
extern void func_ov010_021b3a14(Cursor *cursor, int index);

#endif
