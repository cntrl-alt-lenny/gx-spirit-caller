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

extern struct { char pad[0x52]; u16 repeat, pressed, held; } data_02104acc;
typedef struct {
    int unk00;
    u32 language:3, rest:29;
    char pad08[0x1860];
    u32 owned1[8], open1[8];    /* first screen: one bit for each entry */
    u32 owned2[2], seen2[2], open2[2];
    u16 complete1:4, rest18c0:12;
    u16 complete2:4, rest18c2:12;
} Save;
extern Save data_02104e6c;
extern struct { char pad[0x60]; int blend, fade, fadeLength; int (*next)(void); } data_ov010_021b8c44;
extern Layout data_ov005_021b1cb4;
extern List data_ov005_021b1cdc;
extern ScrollBar data_ov010_021b8b2c;
extern TextState data_02102bb0;

extern void Copy32(const void *src, void *dest, int size);
extern void Fill32(int value, void *dest, int size);
extern int Strlen(char *text);
extern void Task_InvokeLocked(void *task);
extern void *Task_PostLocked(int size, int align, int flags);
extern void *Vram_GetBankBaseCD(void);
extern void func_02001ba8(u16 *out, u16 a, u16 b);
extern void func_02001cec(TextState *text, int width, int height);
extern void func_02001d48(int language);
extern void func_02001da4(TextState *text, u32 value);
extern void func_02001dbc(TextState *text, char *string, char *dest, u32 x, u32 y, u32 size, void *draw);
extern void func_02004f3c(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_02004fcc(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_0200506c(void *a, int b, int c, int d, int e, int f);
extern int func_02005488(char *string, int size);
extern int func_02005598(TextState *text);
extern void func_02005be0(int flags);
extern u32 func_02006178(void);
extern void func_0200a788(u32 *out);
extern void func_0201252c(int a, int b);
extern int func_020125e8(void);
extern int func_02013980(void);
extern int func_0202ada4(int *text);
extern char *func_0202c06c(int id);
extern int func_020371b8(int id, int b, int c, int d);
extern int func_0203737c(int a, int b, int c, int d);
extern int NNS_G2dGetAnimSequenceByIdx(Cells *cells, u32 index);
extern int NNS_G2dGetCellDataByIdx(int *tiles, u32 index);
extern void func_0207eb80(Sprites *s);
extern void func_0207ecac(Sprites *s);
extern int func_0207ef74(Sprites *s, SpriteEntry *entries, u16 count);
extern int func_0207f050(Sprites *s, u16 first, u16 count, int bank);
extern void func_0207f338(void);
extern void NNS_G2dSetCellAnimationSpeed(Animation *a, int value);
extern int NNS_G2dTickCellAnimation(Animation *a, int step);
extern void NNS_G2dInitCellAnimation(Animation *a, int cell, int *tiles);
extern int func_0208c75c(volatile u16 *reg);
extern void func_0208c79c(u16 *reg, int value);
extern void func_0208cf48(int v);
extern void func_0208cfd4(int v);
extern void func_0208d050(int v);
extern void func_02094410(int value, void *dest, int size);
extern void func_02001c78(u32 colour, u32 shadow);
extern void func_02001e20(TextState *text, int *x, int *y);
extern int func_02004f9c(TextState *text, char *string, int x, int y, int size);
extern void func_020051f4(TextState *text, char *string, char *dest, int x, int y, int size);
extern void func_0200a46c(u32 *owned, u32 *open);
extern CardPage *func_0202c8e8(void);
extern void func_0202c96c(int active);
extern int func_0202cda4(void);
extern void func_0202cdd0(void);
extern int func_0202d94c(void);
extern int func_0202d9a4(void);
extern int func_02038a84(Stream *stream, void *dest, int size);
extern void *func_0208e118(void);
extern void func_0208e230(int *reg, int first, int second, int a, int b);
extern void func_0208f1c0(void);
extern void func_0208f20c(void *source, int offset, int size);
extern void func_0208f280(void);
extern void func_0209281c(void *start, int size);
extern void func_02094500(void *dest, int value, int size);
extern int func_02097db0(Stream *stream, int offset, int origin);
extern int func_02097efc(Stream *stream);
extern int func_02097f44(Stream *stream, char *name);
extern void func_02098294(Stream *stream);
extern char *STD_SearchString(char *text, char *pattern);
extern char *STD_CopyString(char *dest, const char *src);

extern void func_ov005_021aae28(Layout *layout);
extern void func_ov005_021aae60(Layout *layout);
extern void func_ov005_021aae8c(Layout *layout, int file);
extern int func_ov005_021ab01c(Layout *layout);
extern int func_ov005_021ab028(Layout *layout, int mask);
extern int func_ov005_021ab180(Layout *layout, int key);
extern int func_ov005_021ab194(Layout *layout, int key, Cursor3 *child);
extern int func_ov005_021ab200(Layout *layout, Cursor3 *child);
extern int func_ov005_021ab238(Layout *layout, int key);
extern void func_ov005_021ab24c(Layout *layout, int key, int mask);
extern void func_ov005_021ab274(Layout *layout, int key, int mask);
extern u16 func_ov005_021ab2a4(Layout *layout, int key, u32 mask);
extern int func_ov005_021ab2c0(Layout *layout, int key);
extern int func_ov005_021ab2d4(Layout *layout, int key);
extern void func_ov005_021ab308(List *list, Layout *layout, Rect *area, int mode, int palette, void *callback);
extern void func_ov005_021ab5cc(List *list);
extern int func_ov005_021ab778(List *list, int step, Sprites *s, SpriteEntry **out);
extern void func_ov005_021aba20(List *list);
extern void func_ov005_021abb1c(List *list);
extern void func_ov005_021abb88(List *list, int x, int position);
extern void func_ov005_021abb94(List *list, int *x, int *position);
extern void func_ov005_021abd7c(List *list);
extern void func_ov005_021ac814(List *list);
extern int func_ov005_021ac87c(List *list);
extern int func_ov005_021ac8c0(List *list);
extern int func_ov005_021ac8c8(List *list, int index);
extern int func_ov005_021ac8d4(List *list, int key);
extern void func_ov005_021ac928(List *list, int step);
extern void func_ov005_021ac95c(List *list, int step);
extern void func_ov005_021ac9c4(List *list, void *callback);
extern void func_ov005_021ac9cc(List *list, void *callback);
extern void func_ov005_021ac9d4(List *list, int count, int *frames, Cells *cells, int *tiles);

extern void func_ov010_021b225c(ScrollBar *bar);
extern int func_ov010_021b228c(ScrollBar *bar);
extern void func_ov010_021b22f4(ScrollBar *bar, int position);
extern void func_ov010_021b2350(ScrollBar *bar, int min, int max);
extern void func_ov010_021b2390(ScrollBar *bar, int length);
extern void func_ov010_021b2414(ScrollBar *bar, int part, int x, int y);
extern void func_ov010_021b24f8(ScrollBar *bar, int *tiles, u16 *cells);
extern int func_ov010_021b2380(ScrollBar *bar);
extern int func_ov010_021b2388(ScrollBar *bar);
extern int func_ov010_021b23f4(ScrollBar *bar);
extern int func_ov010_021b2cf8(int card);
extern int func_ov010_021b2530(ScrollBar *bar, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b2764(Button *button);
extern void func_ov010_021b277c(Button *button, void (*callback)(void), int target);
extern void func_ov010_021b2788(Button *button, int mode);
extern void func_ov010_021b2790(Button *button, u16 x, u16 y, u16 width, u16 height);
extern void func_ov010_021b27f0(Button *button, int *tiles, u16 *cells);
extern int func_ov010_021b2824(Button *button, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b2b18(int kind, int which, Rect *rect, int tile, int palette);
extern void func_ov010_021b2cb8(int bg, int value, int size);
extern int func_ov010_021b2cdc(int bg);
extern void func_ov010_021b31ac(int state, int alt, int kind);
extern void func_ov010_021b33dc(int a, int b, int c);
extern void func_ov010_021b3464(void **cellsTask, void **tilesTask, Cells **cells, int **tiles);
extern void func_ov010_021b34a4(void **cellsTask, void **tilesTask, Cells **cells, int **tiles);
extern void func_ov010_021b34e4(int bg, Rect *rect, int tile, int palette);
extern void func_ov010_021b3560(Cursor *cursor);
extern void func_ov010_021b2760(Button *button);
extern void func_ov010_021b3564(Cursor *cursor, Cells *cells, int *tiles);
extern void func_ov010_021b35e4(Cursor *cursor, Rect *area);
extern void func_ov010_021b3634(Cursor *cursor, int min, int max);
extern int func_ov010_021b3674(Cursor *cursor, int step, Sprites *s, SpriteEntry **out);
extern int func_ov010_021b3898(Cursor *cursor);
extern int func_ov010_021b38c0(Cursor *cursor);
extern void func_ov010_021b3914(Cursor *cursor, int index);

#endif
