/* The first list screen (the tutorial texts in /DataRoom): its set-up, its two
 * fades, the list, the text page and the exit.
 *
 * The four variables below belong to this file. The set-up clears the screen
 * object in one call of size 0x224, which ends where the sprite buffer begins,
 * and one destructor (func_ov010_021b66ec) covers it. The functions here reach
 * its members by an offset from data_ov010_021b90b4, which mwccarm does only
 * for variables defined in the same file. */
#include "ov010_screens.h"

/* The text page: only the rows that come into view are copied to the screen. */
typedef struct {
    char *pixels;
    u16 width, height;
    short row[32];              /* which text row each of the 32 map rows holds */
    short scroll, previous;
    u16 step, count;            /* scroll speed while a key is held */
} Page;

typedef struct {
    int wanted;                 /* entry to select once the list is redrawn */
    int mode;
    int fade, fadeLength;
    Sprites sprites;
    ScrollBar *scroll;
    int savedPosition;
    Button back, next;
    Layout *layout;
    List *list;
    Cursor cursor;
    int unkfc[22];
    void *cellsTask, *tilesTask;
    Cells *cells;
    int *tiles;
    char *titles;
    int *labelOffset;
    char *labels;
    Page page;
    int frames[3];
    Animation icon;
    struct { u32 redraw:1, reselect:1, back:1, next:1, confirm:1, cardLoading:1, cardShown:1, rest:25; } flags;
} Screen;

typedef struct { u16 priority:2, base:4, mosaic:1, colours:1, screen:5, slot:1, size:2; } BgLayout;
typedef struct { u16 v[32]; } Palette;     /* pairs: the colour, then its shadow */
typedef struct { int offset, size; char text[1]; } Record;

extern int data_021023bc;
extern int data_020c3e74;
extern char *data_ov010_021b8ab4[3];
extern char data_ov010_021b8b14[];
extern signed char data_ov010_021b8800[];

static const Rect titleArea = {0, 1, 0x1c, 2};
static const Cells6 scrollCells = {{2, 3, 4, 5, 6, 7}};
static const Cells2 nextCells = {{0x33, 0x34}};
static const Cells2 backCells = {{0, 1}};
static const Rect listArea = {0xc, 0x24, 0xdc, 0xbb};
static const Rect cursorArea = {7, 0x24, 0xe0, 0xbb};
/* One row for each language; the last column is the animated icon. */
static const u16 frameCells[6][3] = {
    {15, 16, 1}, {15, 16, 1}, {15, 16, 2}, {15, 16, 3}, {15, 16, 4}, {15, 16, 5},
};
static const Palette textColours = {{
    0x229f, 0x2108, 0x03ff, 0x2108, 0x7fe0, 0x2108, 0x03e0, 0x2108,
    0x7c1f, 0x1084, 0x319f, 0x210a, 0x7e10, 0x2000, 0x7fff, 0x1084,
}};

/* The record the runtime keeps to destroy the screen object at exit. */
int data_ov010_021b90b4[3] = {0};
int data_ov010_021b90c0[40] = {0};      /* where each title begins */
Screen data_ov010_021b9160 = {0};
SpriteEntry data_ov010_021b9384[128] = {0};

extern char *func_ov010_021b466c(int key, int *colour, int *icon);

/* The height that can be scrolled: the rows less the 151 lines on show, rounded
 * up to a whole row. */
int func_ov010_021b3f3c(void) {
    int row = func_ov005_021ac8c0(data_ov010_021b9160.list);
    int height = row * func_ov005_021ab028(data_ov010_021b9160.layout, 4) - 151;
    if (height < 0) height = 0;
    else height += row - height % row;
    return height;
}

/* Opens or closes one entry; a negative key stands for the one at index. */
int func_ov010_021b3f90(int index, int key) {
    Screen *s = &data_ov010_021b9160;
    int wanted = key;
    int opened;
    if (key < 0) wanted = func_ov005_021ac8c8(s->list, index);
    if (func_ov005_021ab2a4(s->layout, wanted, 2) != 0) {
        func_ov005_021ab274(s->layout, wanted, 2);
        s->flags.reselect = 1;
        opened = 0;
    } else {
        func_ov005_021ab24c(s->layout, wanted, 2);
        opened = 1;
    }
    s->flags.redraw = 1;
    func_020371b8(86, -1, 0, 1);
    func_ov010_021b2350(s->scroll, 0, func_ov010_021b3f3c());
    func_ov005_021ab5cc(s->list);
    s->wanted = wanted;
    return opened;
}

/* The name of one of the three text files, with the language's letter in it. */
void func_ov010_021b4044(char *name, int file) {
    STD_CopyString(name, data_ov010_021b8ab4[file]);
    *STD_SearchString(name, data_ov010_021b8b14) = data_ov010_021b8800[data_02104e6c.language];
}

/* The size of a title (kind 0) or of a text. */
int func_ov010_021b4094(int kind, int id) {
    Stream stream;
    char name[0x20];
    int size;
    int offset;
    if (kind == 0) offset = (id << 4) + 4;
    else offset = (id << 4) + 0xc;
    FS_InitFile(&stream);
    MI_CpuFill8(name, 0, 0x20);
    func_ov010_021b4044(name, 0);
    FS_OpenFile(&stream, name);
    FS_SeekFile(&stream, offset, 0);
    DC_FlushRange(&size, 4);
    func_02038a84(&stream, &size, 4);
    FS_CloseFile(&stream);
    return size;
}

/* Reads a title (kind 0) or a text. Returns its size. */
int func_ov010_021b411c(int kind, Record *dest, int id) {
    Stream stream;
    char name[0x20];
    int index;
    int offset;
    int size;
    if (kind == 0) index = id << 4;
    else index = (id << 4) + 8;
    FS_InitFile(&stream);
    MI_CpuFill8(name, 0, 0x20);
    func_ov010_021b4044(name, 0);
    FS_OpenFile(&stream, name);
    FS_SeekFile(&stream, index, 0);
    DC_FlushRange(dest, 0x200);
    func_02038a84(&stream, dest, 8);
    FS_CloseFile(&stream);
    offset = dest->offset;
    size = dest->size;
    if (size == 0) return 0;
    FS_InitFile(&stream);
    MI_CpuFill8(name, 0, 0x20);
    func_ov010_021b4044(name, kind + 1);
    FS_OpenFile(&stream, name);
    FS_SeekFile(&stream, offset, 0);
    DC_FlushRange(dest, 0x200);
    func_02038a84(&stream, dest, size);
    FS_CloseFile(&stream);
    return size;
}

static inline void freePage(Page *page) {
    if (!page->pixels) return;
    Task_InvokeLocked(page->pixels);
    page->pixels = 0;
}

/* Draws the text page of one entry. */
void func_ov010_021b4220(int key, char **pixels) {
    Screen *s = &data_ov010_021b9160;
    Page *page = &data_ov010_021b9160.page;
    char *vram, *title, *text;
    u16 *map;
    int x, y, bottom, size, id;
    u16 count, tile;
    id = (u16)(func_ov005_021ab2d4(data_ov010_021b9160.layout, key) >> 16);
    vram = Vram_GetBankBaseCD();
    title = func_ov010_021b466c(key, 0, 0);
    text = Task_PostLocked(func_ov010_021b4094(1, id), 4, 0);
    page->width = 26;
    func_ov010_021b411c(1, (Record *)text, id);
    func_02001cec(&data_02102bb0, page->width, 256);
    func_02001d48(data_02104e6c.language);
    func_02004f9c(&data_02102bb0, title, 4, 1, 14);
    func_02001e20(&data_02102bb0, &x, &y);
    func_02004f9c(&data_02102bb0, text, 4, y + 17, 12);
    func_02001e20(&data_02102bb0, &x, &y);
    page->height = (y + 19) >> 3;
    freePage(page);
    size = page->width * page->height << 6;
    *pixels = Task_PostLocked(size, 4, 0);
    Fill32(0, *pixels, size);
    func_02001cec(&data_02102bb0, page->width, page->height);
    func_02001c78(11, 1);
    func_020051f4(&data_02102bb0, title, *pixels, 4, 1, 14);
    func_02001e20(&data_02102bb0, &x, &y);
    func_02001c78(15, 1);
    func_020051f4(&data_02102bb0, text, *pixels, 4, y + 17, 12);
    func_02001e20(&data_02102bb0, &x, &y);
    if (x <= 4) bottom = y;
    else bottom = y + 12;
    Fill32(0, vram, 64);
    Copy32(*pixels, vram + 64, page->width << 11);
    for (y = 0; y < 32; y++) page->row[y] = -1;
    func_ov010_021b2cdc(4);
    map = G2S_GetBG0ScrPtr();
    tile = 1;
    count = page->height < 32 ? page->height : 32;
    map++;
    for (y = 0; y < count; y++) {
        page->row[y] = y;
        for (x = 0; x < page->width; x++) *map++ = tile++;
        map += 32 - page->width;
    }
    Task_InvokeLocked(text);
    page->scroll = 0;
    page->previous = 0;
    y = bottom - 151;
    if (y > 0) func_ov010_021b2350(s->scroll, 0, y);
    else func_ov010_021b2350(s->scroll, 0, 0);
    func_ov010_021b22f4(s->scroll, 0);
    page->step = 1;
    page->count = 0;
}

void func_ov010_021b4578(void) { data_ov010_021b9160.flags.back = 1; }

void func_ov010_021b4590(void) { data_ov010_021b9160.flags.next = 1; }

/* The list calls this when an entry is touched. */
void func_ov010_021b45a8(int key, Rect *touched) {
    Screen *s = &data_ov010_021b9160;
    int row = func_ov005_021ac8c0(data_ov010_021b9160.list);
    int index = 0;
    if (row > 0) index = (touched->top - 0x24) / row;
    if (s->mode != 2) return;
    if (touched->bottom - touched->top < row) return;
    if (index == s->cursor.index) {
        s->flags.confirm = 1;
        return;
    }
    func_ov010_021b3914(&s->cursor, index);
    s->wanted = key;
    func_020371b8(0x38, -1, 0, 1);
}

int func_ov010_021b4650(void) { return func_020371b8(0x38, -1, 0, 1); }

static inline int isOpen(u32 *bits, int id) {
    return (bits[id >> 5] & (1 << (id & 31))) ? 1 : 0;
}

/* The text of an entry, with the colour and the icon to draw it in. */
char *func_ov010_021b466c(int key, int *colour, int *icon) {
    Screen *s = &data_ov010_021b9160;
    char *text;
    int kind = func_ov005_021ab2c0(data_ov010_021b9160.layout, key);
    u16 index = func_ov005_021ab2d4(data_ov010_021b9160.layout, key) >> 16;
    if (kind != 0) text = s->titles + data_ov010_021b90c0[kind - 0x28a];
    else text = s->labels + s->labelOffset[index];
    if (colour != 0) {
        int open = isOpen(data_02104e6c.open1, key);
        if (open == 0) *colour = 2;
        else *colour = 0x3fff;
    }
    if (icon != 0) {
        if (func_ov005_021ab180(s->layout, key) == 0) *icon = 0x3fff;
        else if (func_ov005_021ab2a4(s->layout, key, 2) != 0) *icon = 0;
        else *icon = 1;
    }
    return text;
}

static inline int isShown(Cursor *cursor) { return !(cursor->disabled == 1); }

/* Moves and draws the list. Returns how many sprites it used. */
int func_ov010_021b4784(SpriteEntry **out) {
    Screen *s = &data_ov010_021b9160;
    int total = 0, position, count, rest, moved;
    int x, y;
    func_ov005_021aba20(data_ov010_021b9160.list);
    total += func_ov010_021b2530(data_ov010_021b9160.scroll, &data_ov010_021b9160.sprites, out);
    position = func_ov010_021b228c(data_ov010_021b9160.scroll);
    if (data_ov010_021b9160.scroll->active) {
        s->flags.redraw = 1;
    } else if (s->list->state == 0) {
        count = func_ov005_021ac8c0(s->list);
        if (count > 0) {
            rest = position % count;
            if (rest >= (count >> 1)) {
                position += count;
                s->flags.redraw = 1;
                position -= rest;
            } else if (rest > 0) {
                position -= rest;
                s->flags.redraw = 1;
            }
            func_ov010_021b22f4(s->scroll, position);
        }
    }
    func_ov005_021abb88(s->list, 0, position);
    if (s->flags.redraw == 1) {
        s->flags.redraw = 0;
        func_ov005_021abd7c(s->list);
        func_ov005_021ac814(s->list);
    }
    moved = func_ov005_021ab778(s->list, 0x1000, &s->sprites, out);
    total += s->list->used;
    if (moved == 1) {
        func_ov005_021abb94(s->list, &x, &y);
        func_ov010_021b22f4(s->scroll, y);
        s->flags.redraw = 1;
    }
    if (s->flags.reselect == 1 && !s->flags.redraw) {
        count = func_ov005_021ac87c(s->list);
        for (position = 0; position < count; position++) {
            if (s->wanted == func_ov005_021ac8c8(s->list, position)) {
                func_ov010_021b3914(&s->cursor, position);
                break;
            }
        }
        s->flags.reselect = 0;
    }
    count = func_ov005_021ab028(s->layout, 4);
    count--;
    func_ov010_021b3634(&s->cursor, 0, count);
    if (isShown(&s->cursor) == 1) total += func_ov010_021b3674(&s->cursor, 0x1000, &s->sprites, out);
    return total;
}

/* The buttons while the list is shown. */
int func_ov010_021b49e0(void) {
    Screen *s = &data_ov010_021b9160;
    int mode = data_ov010_021b9160.mode;
    int key, index, parent, count, i;
    if (data_ov010_021b9160.cursor.state == 1 && s->list->state == 0) {
        index = s->cursor.index;
        key = func_ov005_021ac8c8(s->list, index);
        if (data_02104acc.pressed & 2) s->flags.back = 1;
        else if (data_02104acc.pressed & 1) s->flags.confirm = 1;
        else if ((data_02104acc.held & 0x40) && index >= 0) {
            if (!func_ov010_021b3898(&s->cursor)) func_ov005_021ac928(s->list, 0x8000);
        } else if ((data_02104acc.held & 0x80) && index < func_ov005_021ab028(s->layout, 4) - 1) {
            if (!func_ov010_021b38c0(&s->cursor)) func_ov005_021ac95c(s->list, 0x8000);
        } else if (data_02104acc.held & 0x10) {
            if (func_ov005_021ab180(s->layout, key) > 0) {
                if (!func_ov005_021ab2a4(s->layout, key, 2)) func_ov010_021b3f90(index, -1);
                else if (index == func_ov005_021ac87c(s->list) - 1) func_ov005_021ac95c(s->list, 0x8000);
                else func_ov010_021b38c0(&s->cursor);
            }
        } else if (data_02104acc.held & 0x20) {
            if (func_ov005_021ab180(s->layout, key) > 0 && func_ov005_021ab2a4(s->layout, key, 2)) {
                func_ov010_021b3f90(index, -1);
            } else {
                parent = func_ov005_021ab238(s->layout, key);
                count = func_ov005_021ac87c(s->list);
                if (parent != 0) {
                    for (i = 0; i < count; i++) {
                        if (parent == func_ov005_021ac8c8(s->list, i)) {
                            func_ov010_021b3914(&s->cursor, i);
                            break;
                        }
                    }
                    if (i == count) {
                        s->wanted = parent;
                        parent = func_ov005_021ac8d4(s->list, parent);
                        func_ov010_021b22f4(s->scroll, parent * func_ov005_021ac8c0(s->list));
                        s->flags.redraw = 1;
                        func_ov010_021b3914(&s->cursor, 0);
                    }
                    func_020371b8(0x38, -1, 0, 1);
                }
            }
        }
    }
    return mode;
}

/* The text row that belongs in map row i. */
/* The unsigned cast is needed: without it the additions come out in another order. */
#define LINE ((int)((u32)i + (scroll >> 3)))

/* Scrolls and draws the text page. Returns how many sprites it used. */
int func_ov010_021b4c58(SpriteEntry **out) {
    Page *page = &data_ov010_021b9160.page;
    Screen *s = &data_ov010_021b9160;
    int total = 0;
    int old, i, scroll, slot;
    char *source;
    char *vram;
    *(volatile u32 *)0x04001010 = ((page->scroll - 0x24) << 16) & 0x01ff0000;
    if (func_ov010_021b23f4(data_ov010_021b9160.scroll) == 1) {
        total += func_ov010_021b2530(s->scroll, &s->sprites, out);
        old = page->scroll;
        if (old != func_ov010_021b228c(s->scroll)) {
            page->previous = old;
            page->scroll = func_ov010_021b228c(s->scroll);
        }
    }
    scroll = page->scroll;
    if (page->previous != scroll) {
        for (i = 0; i < 20; i++) {
            if (LINE > page->height) break;
            slot = (u32)LINE & 31;
            if (LINE != page->row[slot]) {
                source = page->pixels;
                vram = Vram_GetBankBaseCD();
                Copy32(source + (page->width * LINE << 6),
                       vram + ((page->width * (LINE & 31) << 6) + 0x40),
                       page->width << 6);
                page->row[slot] = LINE;
            }
        }
    }
    return total;
}

/* The buttons while the text page is shown. */
int func_ov010_021b4d6c(void) {
    Screen *s = &data_ov010_021b9160;
    Page *page = &data_ov010_021b9160.page;
    int mode = data_ov010_021b9160.mode;
    int min = func_ov010_021b2380(data_ov010_021b9160.scroll);
    int max = func_ov010_021b2388(data_ov010_021b9160.scroll);
    int changed = 0;
    if (max < 0) max = 0;
    if (data_02104acc.pressed & 2) {
        s->flags.back = 1;
    } else if ((data_02104acc.repeat & 0x40) && page->scroll > min) {
        page->scroll -= page->step;
        changed = 1;
        if (page->scroll < min) page->scroll = min;
        page->count++;
    } else if ((data_02104acc.repeat & 0x80) && page->scroll < max) {
        page->scroll += page->step;
        if (page->scroll > max) page->scroll = max;
        page->count++;
        changed = 1;
    } else {
        page->step = 1;
        page->count = 0;
    }
    if (page->count > 10) {
        u32 step = page->step;
        page->count = 0;
        page->step = step + 1;
        if (page->step > 12) page->step = 12;
    }
    if (changed == 1) func_ov010_021b22f4(s->scroll, page->scroll);
    if (s->flags.cardShown == 1) {
        if (data_02104acc.pressed & 0x800) s->flags.next = 1;
    }
    return mode;
}

/* One frame of the fade from the list to the text page or back. */
int func_ov010_021b4edc(int step) {
    Screen *s = &data_ov010_021b9160;
    int total, current, shade, blend, inverse;
    data_ov010_021b9160.fade -= step;
    if (data_ov010_021b9160.fade < 0) s->fade = 0;
    total = s->fadeLength;
    current = s->fade;
    shade = (total - current) * 15 / total;
    blend = current * 16 / total;
    *(volatile u16 *)0x04001008 |= 0x40;
    inverse = 16 - blend;
    G2x_SetBlendAlpha_((int *)0x04001050, 17, 8, blend, inverse);
    *(volatile u16 *)0x0400000a |= 0x40;
    *(volatile u16 *)0x0400000c |= 0x40;
    G2x_SetBlendAlpha_((int *)0x04000050, 6, 8, blend, inverse);
    if (s->flags.cardShown == 0 && s->flags.cardLoading == 0) {
        data_ov010_021b8c44.blend = 0;
    } else {
        u32 layers = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        data_ov010_021b8c44.blend = blend;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((layers & ~1) << 8);
    }
    if (!((s->fade >> 12) & 1)) {
        unsigned char mosaic = shade;
        *(volatile unsigned char *)0x0400104c = mosaic;
        *(volatile unsigned char *)0x0400104d = mosaic;
        *(volatile unsigned char *)0x0400004c = mosaic;
        *(volatile unsigned char *)0x0400004d = mosaic;
    } else {
        unsigned char mosaic = shade << 4;
        *(volatile unsigned char *)0x0400104c = mosaic;
        *(volatile unsigned char *)0x0400104d = mosaic;
        *(volatile unsigned char *)0x0400004c = mosaic;
        *(volatile unsigned char *)0x0400004d = mosaic;
    }
    if (s->fade == 0) {
        s->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* One frame of the fade that brings the new contents in. */
int func_ov010_021b5068(int step) {
    Screen *s = &data_ov010_021b9160;
    int current, total, shade, blend, inverse;
    data_ov010_021b9160.fade -= step;
    if (data_ov010_021b9160.fade < 0) s->fade = 0;
    current = s->fade;
    total = s->fadeLength;
    shade = current * 15 / total;
    blend = current * 16 / total;
    *(volatile u16 *)0x04001008 |= 0x40;
    inverse = 16 - blend;
    G2x_SetBlendAlpha_((int *)0x04001050, 17, 8, inverse, blend);
    *(volatile u16 *)0x0400000a |= 0x40;
    *(volatile u16 *)0x0400000c |= 0x40;
    G2x_SetBlendAlpha_((int *)0x04000050, 6, 8, inverse, blend);
    if (s->flags.cardShown == 0 && s->flags.cardLoading == 0) {
        data_ov010_021b8c44.blend = 0;
    } else {
        u32 layers = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        data_ov010_021b8c44.blend = inverse;
        if (s->fade == 0) *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((layers | 1) << 8);
    }
    if (!((s->fade >> 12) & 1)) {
        unsigned char mosaic = shade;
        *(volatile unsigned char *)0x0400104c = mosaic;
        *(volatile unsigned char *)0x0400104d = mosaic;
        *(volatile unsigned char *)0x0400004c = mosaic;
        *(volatile unsigned char *)0x0400004d = mosaic;
    } else {
        unsigned char mosaic = shade << 4;
        *(volatile unsigned char *)0x0400104c = mosaic;
        *(volatile unsigned char *)0x0400104d = mosaic;
        *(volatile unsigned char *)0x0400004c = mosaic;
        *(volatile unsigned char *)0x0400004d = mosaic;
    }
    if (s->fade == 0) {
        (void)*(volatile u32 *)0x04000000;
        *(volatile u16 *)0x04001008 &= ~0x40;
        *(volatile unsigned char *)0x0400104c = 0;
        *(volatile unsigned char *)0x0400104d = 0;
        *(volatile u16 *)0x04001050 = 0;
        *(volatile u16 *)0x0400000a &= ~0x40;
        *(volatile u16 *)0x0400000c &= ~0x40;
        *(volatile unsigned char *)0x0400004c = 0;
        *(volatile unsigned char *)0x0400004d = 0;
        *(volatile u16 *)0x04000050 = 0;
        s->fadeLength = 0;
        return 1;
    }
    return 0;
}

static inline void showLayers(int layers) {
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | (layers << 8);
}

/* Sets the screen up: the text files, the tree of entries and their titles. */
int func_ov010_021b524c(void) {
    u16 ramp[16];
    Palette colours;
    u32 owned[8], open[8];
    Rect area;
    int saved;
    Screen *s = &data_ov010_021b9160;
    Save *save = &data_02104e6c;
    int key, last, i, titlesSize, labelsSize;
    u16 id;
    showLayers(0);
    Fill32(0, s, sizeof(Screen));
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0xd10;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0xf00;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x1f88;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x1f88;
    func_02001ba8((u16 *)0x05000420, 0x3ff, 0x1f);
    func_02001ba8((u16 *)0x050005c0, 0x7c1f, 0x1f);
    colours = textColours;
    saved = data_021023bc;
    data_021023bc = -1;
    func_0208f280();
    for (i = 0; i < 8; i++) {
        func_02001ba8(ramp, colours.v[i * 2], colours.v[i * 2 + 1]);
        DC_FlushRange(ramp, 0x20);
        GXS_LoadBGExtPltt(ramp, 0x100 + i * 0x20, 0x20);
    }
    func_0208f1c0();
    data_021023bc = saved;
    func_02005be0(2);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G2dInitOamManagerModule();
    func_0207f050(&s->sprites, 0, 0x80, 1);
    *(volatile u16 *)0x04001008 &= ~0x40;
    *(volatile unsigned char *)0x0400104c = 0;
    *(volatile unsigned char *)0x0400104d = 0;
    s->scroll = &data_ov010_021b8b2c;
    func_ov010_021b225c(s->scroll);
    s->scroll->position = 0;
    func_ov010_021b2764(&s->back);
    func_ov010_021b2764(&s->next);
    s->list = &data_ov005_021b1cdc;
    s->layout = &data_ov005_021b1cb4;
    area = listArea;
    func_ov005_021aae28(s->layout);
    func_ov005_021aae8c(s->layout, data_020c3e74);
    func_0200a46c(owned, open);
    Copy32(owned, save->owned1, 0x20);
    Copy32(open, save->open1, 0x20);
    last = 0;
    for (key = 1; key <= func_ov005_021ab01c(s->layout); key++) {
        id = func_ov005_021ab2d4(s->layout, key) >> 16;
        if (isOpen(owned, key) == 1) func_ov005_021ab24c(s->layout, key, 1);
        if (func_ov005_021ab180(s->layout, key) > 0) func_ov005_021ab274(s->layout, key, 2);
        if (last < id) last = id;
    }
    titlesSize = 0;
    for (i = 0; i < 40; i++) {
        data_ov010_021b90c0[i] = titlesSize;
        titlesSize = (titlesSize + Strlen(func_0202c06c(i + 0x28a)) + 4) & ~3;
    }
    s->labelOffset = Task_PostLocked((last + 1) * 4, 4, 0);
    Fill32(0, s->labelOffset, last * 4);
    labelsSize = 0;
    for (i = 0; i <= last; i++) {
        s->labelOffset[i] = labelsSize;
        labelsSize = (labelsSize + func_ov010_021b4094(0, i) + 4) & ~3;
    }
    s->titles = Task_PostLocked(titlesSize, 4, 0);
    Fill32(0, s->titles, titlesSize);
    s->labels = Task_PostLocked(labelsSize, 4, 0);
    Fill32(0, s->labels, labelsSize);
    for (i = 0; i < 40; i++) STD_CopyString(s->titles + data_ov010_021b90c0[i], func_0202c06c(i + 0x28a));
    for (i = 0; i <= last; i++) func_ov010_021b411c(0, (Record *)(s->labels + s->labelOffset[i]), i);
    func_ov005_021ab308(s->list, s->layout, &area, 0, 15, func_ov010_021b466c);
    s->list->columns = 4;
    func_ov005_021ac9c4(s->list, func_ov010_021b45a8);
    func_ov005_021ac9cc(s->list, func_ov010_021b4650);
    s->mode = 0;
    return 1;
}

static inline void setInsideWindow(int layers, int effects) {
    u32 value = (*(volatile u16 *)0x04001048 & ~0x3f) | layers;
    if (effects) value |= 0x20;
    *(volatile u16 *)0x04001048 = value;
}

/* Loads the pictures and places the parts of the screen. */
int func_ov010_021b5798(void) {
    Screen *s = &data_ov010_021b9160;
    int i;
    Rect title = titleArea;
    func_ov010_021b33dc(2, 0, 0);
    func_ov010_021b3464(&data_ov010_021b9160.cellsTask, &data_ov010_021b9160.tilesTask,
                        &data_ov010_021b9160.cells, &data_ov010_021b9160.tiles);
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 2:
            NNS_G2dInitCellAnimation(&s->icon, NNS_G2dGetAnimSequenceByIdx(s->cells, frameCells[data_02104e6c.language][i]), s->tiles);
            NNS_G2dSetCellAnimationSpeed(&s->icon, 0x1000);
            s->icon.visible = 1;
            s->frames[i] = s->icon.frame;
            break;
        default:
            s->frames[i] = NNS_G2dGetCellDataByIdx(s->tiles, frameCells[data_02104e6c.language][i]);
            break;
        }
    }
    func_ov005_021ac9d4(s->list, 2, s->frames, s->cells, s->tiles);
    {
        Cells6 cells = scrollCells;
        func_ov010_021b2414(s->scroll, 0, 0xe4, 0x23);
        func_ov010_021b2414(s->scroll, 1, 0xe4, 0xa4);
        func_ov010_021b2414(s->scroll, 2, 0xe4, 0x23);
        func_ov010_021b2350(s->scroll, 0, func_ov010_021b3f3c());
        func_ov010_021b2390(s->scroll, 151);
        func_ov010_021b24f8(s->scroll, s->tiles, cells.v);
    }
    {
        Cells2 cells = backCells;
        func_ov010_021b27f0(&s->back, s->tiles, cells.v);
        func_ov010_021b2790(&s->back, 0xe4, 4, 0x18, 0x18);
        func_ov010_021b277c(&s->back, func_ov010_021b4578, 1);
        func_ov010_021b2788(&s->back, 0);
    }
    {
        Cells2 cells = nextCells;
        func_ov010_021b27f0(&s->next, s->tiles, cells.v);
        func_ov010_021b2790(&s->next, 0xbd, 3, 0x22, 0x1a);
        func_ov010_021b277c(&s->next, func_ov010_021b4590, 1);
        func_ov010_021b2788(&s->next, 0);
    }
    {
        Rect area = cursorArea;
        func_ov010_021b3564(&s->cursor, s->cells, s->tiles);
        func_ov010_021b35e4(&s->cursor, &area);
    }
    func_ov005_021ab5cc(s->list);
    func_ov005_021abd7c(s->list);
    func_ov005_021ac814(s->list);
    func_ov010_021b2b18(1, 5, &title, 1, 1);
    func_ov010_021b31ac(6, 1, 1);
    func_ov010_021b31ac(7, 1, 1);
    setInsideWindow(0x1b, 1);
    *(volatile u16 *)0x0400104a = (*(volatile u16 *)0x0400104a & ~0x3f) | 0x1f;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = 0x24bb;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0xe000) | 0x2000;
    s->scroll->disabled = 1;
    s->cursor.disabled = 1;
    return 1;
}

/* One frame of the fade that brings the screen in. */
int func_ov010_021b5b3c(void) {
    SpriteEntry *out = data_ov010_021b9384;
    Screen *s = &data_ov010_021b9160;
    int brightness = GXx_GetMasterBrightness_((volatile u16 *)0x0400006c);
    int total;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1f00;
    ((volatile BgControl *)0x04001008)->priority = 2;
    ((volatile BgControl *)0x0400100a)->priority = 0;
    ((volatile BgControl *)0x0400100c)->priority = 1;
    ((volatile BgControl *)0x0400100e)->priority = 3;
    *(volatile u32 *)0x04001010 = 0x1dc0000;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u32 *)0x04001000 |= 0x10000;
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9160.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9160.sprites);
    total = 0;
    total += func_ov010_021b4784(&out);
    total += func_ov010_021b2824(&data_ov010_021b9160.back, &data_ov010_021b9160.sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9384, (u16)total);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, brightness);
    if (data_ov010_021b8c44.fade == 0) {
        int mode = 2;
        s->scroll->disabled = 0;
        s->cursor.disabled = 0;
        s->mode = mode;
    }
    return 1;
}

static inline void startFade(int length) {
    data_ov010_021b9160.fade = data_ov010_021b9160.fadeLength = length;
}

static inline volatile BgLayout getBackground(void) {
    return *(volatile BgLayout *)0x04001008;
}

static inline void setBackground(int size, int colours, int screen, int base, int slot) {
    *(volatile u16 *)0x04001008 = (size << 14) | (*(volatile u16 *)0x04001008 & 0x43) | (colours << 7) |
                                  (screen << 8) | (base << 2) | (slot << 13);
}

static inline void setBackgroundOffset(int x, int y) {
    *(volatile u32 *)0x04001010 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

/* One frame of the screen: 2 is the list, 5 the text page, and the other modes
 * are the fades between them. Returns 1 when the player leaves. */
int func_ov010_021b5c88(void) {
    Cursor3 child;
    int leave;
    int total;
    SpriteEntry *out;
    int closed;
    int mode;
    Screen *s;
    leave = 0;
    total = leave;
    out = data_ov010_021b9384;
    mode = data_ov010_021b9160.mode;
    s = &data_ov010_021b9160;
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9160.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9160.sprites);
    switch (data_ov010_021b9160.mode) {
    case 2:
        total += func_ov010_021b4784(&out);
        break;
    case 3:
        if (func_ov010_021b4edc(0x1000) == 1) {
            int key = func_ov005_021ac8c8(s->list, s->cursor.index);
            int parent = func_ov005_021ab238(s->layout, key);
            s->savedPosition = func_ov010_021b228c(s->scroll);
            data_02104e6c.open1[key >> 5] |= 1U << (key & 31);
            while (parent != 0) {
                int entry;
                closed = 0;
                entry = func_ov005_021ab194(s->layout, parent, &child);
                if (entry != 0) {
                    do {
                        if (func_ov005_021ab2a4(s->layout, entry, 1) != 0) {
                            if (isOpen(data_02104e6c.open1, entry) == 0) {
                                closed = 1;
                                break;
                            }
                        }
                        entry = func_ov005_021ab200(s->layout, &child);
                    } while (entry != 0);
                }
                if (closed == 0) data_02104e6c.open1[parent >> 5] |= 1U << (parent & 31);
                parent = func_ov005_021ab238(s->layout, parent);
            }
            func_ov010_021b2cb8(4, 0, 0x800);
            startFade(0x10000);
            total += func_ov010_021b2530(s->scroll, &s->sprites, &out);
            mode = 4;
        } else {
            total += func_ov010_021b4784(&out);
        }
        break;
    case 4:
        if (s->fade == s->fadeLength) {
            int key = func_ov005_021ac8c8(s->list, s->cursor.index);
            int card = func_ov005_021ab2d4(s->layout, key);
            BgLayout layer = getBackground();
            layer.colours = 1;
            setBackground(layer.size, layer.colours, layer.screen, layer.base, layer.slot);
            setBackgroundOffset(0, -0x24);
            func_ov010_021b4220(key, &s->page.pixels);
            if ((int)(u16)card >= 0xfa0) s->flags.cardLoading = 1;
            else s->flags.cardLoading = 0;
        }
        if (s->flags.cardLoading == 1) {
            int key = func_ov005_021ac8c8(s->list, s->cursor.index);
            int card;
            func_ov005_021ab238(s->layout, key);
            card = (u16)func_ov005_021ab2d4(s->layout, key);
            if (s->fadeLength == s->fade) func_ov010_021b2cf8(card);
            func_0202d9a4();
            if (func_0202c8e8()->phase == 0) {
                s->flags.cardLoading = 0;
                s->flags.cardShown = 1;
            }
        }
        total += func_ov010_021b4c58(&out);
        if (func_ov010_021b5068(0x1000) == 1) {
            if (s->flags.cardLoading == 0) {
                mode = 5;
                s->scroll->disabled = 0;
            }
        }
        break;
    case 5:
        if (s->flags.cardShown == 1) {
            if (s->flags.next == 1) {
                s->flags.next = 0;
                func_0202cdd0();
            }
            func_0202d94c();
            func_0202d9a4();
            if (func_0202cda4() == 1) total += func_ov010_021b2824(&s->next, &s->sprites, &out);
        }
        total += func_ov010_021b4c58(&out);
        break;
    case 6:
        if (func_ov010_021b4edc(0x1000) == 0) {
            total += func_ov010_021b4c58(&out);
        } else {
            BgLayout layer = getBackground();
            Task_InvokeLocked(s->page.pixels);
            s->page.pixels = 0;
            func_ov010_021b2350(s->scroll, 0, func_ov010_021b3f3c());
            func_ov010_021b22f4(s->scroll, s->savedPosition);
            total += func_ov010_021b4784(&out);
            startFade(0x10000);
            func_ov010_021b2cb8(4, 0, 0x800);
            func_ov010_021b2cdc(4);
            layer.colours = 0;
            setBackground(layer.size, layer.colours, layer.screen, layer.base, layer.slot);
            s->flags.redraw = 1;
            func_ov005_021ab5cc(s->list);
            if (s->flags.cardShown == 1) {
                func_0202c96c(0);
                s->flags.cardShown = 0;
            }
            mode = 1;
        }
        break;
    case 1:
        total += func_ov010_021b4784(&out);
        if (func_ov010_021b5068(0x1000) == 1) {
            mode = 2;
            s->scroll->disabled = 0;
            s->cursor.disabled = 0;
        }
        break;
    }
    total += func_ov010_021b2824(&s->back, &s->sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9384, (u16)total);
    if (func_02006178() == 0) {
        switch (s->mode) {
        case 2:
            mode = func_ov010_021b49e0();
            break;
        case 5:
            mode = func_ov010_021b4d6c();
            break;
        }
    }
    if (s->flags.back == 1) {
        func_020371b8(0x42, -1, 0, 1);
        switch (s->mode) {
        case 2:
            mode = 6;
            s->scroll->disabled = 1;
            s->cursor.disabled = 1;
            leave = 1;
            break;
        case 5:
            startFade(0x10000);
            s->flags.back = 0;
            mode = 6;
            break;
        }
    }
    if (s->flags.confirm == 1) {
        s->flags.confirm = 0;
        if (s->mode == 2) {
            int index = s->cursor.index;
            int key = func_ov005_021ac8c8(s->list, index);
            if (func_ov005_021ab180(s->layout, key) == 0) {
                startFade(0x10000);
                s->scroll->disabled = 1;
                s->cursor.disabled = 1;
                func_020371b8(0x3a, -1, 0, 1);
                mode = 3;
            } else {
                func_ov010_021b3f90(index, -1);
            }
        }
    }
    NNS_G2dTickCellAnimation(&s->icon, 0x1000);
    s->frames[2] = s->icon.frame;
    s->mode = mode;
    return leave;
}

/* One frame of the fade that takes the screen out. */
int func_ov010_021b6414(void) {
    Screen *s = &data_ov010_021b9160;
    SpriteEntry *out = data_ov010_021b9384;
    int total = 0;
    int brightness = GXx_GetMasterBrightness_((volatile u16 *)0x0400006c);
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9160.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9160.sprites);
    total += func_ov010_021b4784(&out);
    total += func_ov010_021b2824(&data_ov010_021b9160.back, &data_ov010_021b9160.sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9384, (u16)total);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, brightness);
    if (data_ov010_021b8c44.fade == 0) {
        *(volatile u32 *)0x04001000 &= ~0x1f00;
        GXx_SetMasterBrightness_((u16 *)0x0400106c, -16);
    }
    return 1;
}

/* Marks the top entries that are complete. The tree is walked depth first: a
 * top entry is complete when every leaf below it is owned and the entry itself
 * is open. */
static inline void markCompleteEntries(void) {
    Screen *s = &data_ov010_021b9160;
    Save *save = &data_02104e6c;
    int complete, top, key, depth, index;
    Cursor3 stack[4];
    index = 0;
    depth = 0;
    key = func_ov005_021ab194(s->layout, 0, &stack[0]);
    top = key;
    complete = 1;
    do {
        if (func_ov005_021ab180(s->layout, key) > 0) {
            depth++;
            key = func_ov005_021ab194(s->layout, key, &stack[depth]);
        } else {
            if (func_ov005_021ab2a4(s->layout, key, 1) == 0) complete = 0;
            key = func_ov005_021ab200(s->layout, &stack[depth]);
            while (key == 0) {
                if (--depth < 0) break;
                key = func_ov005_021ab200(s->layout, &stack[depth]);
                if (depth == 0) {
                    if (complete == 1 && isOpen(save->open1, top) == 1) save->complete1 |= 1 << index;
                    else save->complete1 &= ~(1 << index);
                    top = key;
                    index++;
                    complete = 1;
                }
            }
        }
    } while (depth >= 0);
}

/* Records what is complete, then releases the screen's work. */
int func_ov010_021b64e4(void) {
    Screen *s = &data_ov010_021b9160;
    func_ov010_021b34a4(&data_ov010_021b9160.cellsTask, &data_ov010_021b9160.tilesTask,
                        &data_ov010_021b9160.cells, &data_ov010_021b9160.tiles);
    markCompleteEntries();
    func_ov005_021abb1c(s->list);
    func_ov005_021aae60(s->layout);
    Task_InvokeLocked(s->titles);
    Task_InvokeLocked(s->labels);
    Task_InvokeLocked(s->labelOffset);
    return 1;
}

Screen *func_ov010_021b66ec(Screen *s) {
    func_ov010_021b3560(&s->cursor);
    func_ov010_021b2760(&s->next);
    func_ov010_021b2760(&s->back);
    return s;
}
