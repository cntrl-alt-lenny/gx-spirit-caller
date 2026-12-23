/* The second list screen: its set-up, its two fades, the list, the detail page
 * and the exit.
 *
 * The three variables below belong to this file. The set-up clears the screen
 * object in one call of size 0x35c, which ends where the sprite buffer begins,
 * and one destructor (func_ov010_021b8848) covers it. The functions here reach
 * its members by an offset from data_ov010_021b9884, which mwccarm does only
 * for variables defined in the same file. */
#include "ov010_screens.h"

extern struct { char pad[0xb8c]; int card; char padb90[0xc]; int jump; } data_021040ac;
extern int data_020c3f4c;
extern u32 data_021067f4[2];    /* data_02104f4c.owned2 */
extern u32 data_02106804[2];    /* data_02104f4c.open2 */

typedef struct {
    int mode;
    int wanted;                 /* entry to select once the list is redrawn */
    int fadeLength, fade;
    int choice, count;
    Sprites sprites;
    ScrollBar *scroll;
    int unk38;
    Button back, next;
    Layout *layout;
    List *list;
    Cursor cursor;
    int unk104[22];
    void *cellsTask, *tilesTask;
    Cells *cells;
    int *tiles;
    int frames[5];
    Animation icon;
    int text[15];               /* text[0] holds the language */
    int titleOffset[77];
    char *titles;
    int labelOffset[3];
    char *labels;
    union {
        u32 all;
        struct { u32 redraw:1, reselect:1, back:1, next:1, confirm:1, rest:27; } bit;
    } flags;
} Screen;

static const Rect titleArea = {0, 1, 0x1c, 2};
static const Ids3 labelIds = {{0x291, 0x292, 0x293}};
static const Cells6 scrollCells = {{2, 3, 4, 5, 6, 7}};
static const Cells2 nextCells = {{8, 14}};
static const Cells2 backCells = {{0, 1}};
static const Rect listArea = {0xc, 0x24, 0xdc, 0xbb};
static const Rect cursorArea = {7, 0x24, 0xe0, 0xbb};
/* One row for each language; the last column is the animated icon. */
static const u16 frameCells[6][5] = {
    {15, 16, 17, 18, 1}, {15, 16, 17, 18, 1}, {15, 16, 17, 18, 2},
    {15, 16, 17, 18, 3}, {15, 16, 17, 18, 4}, {15, 16, 17, 18, 5},
};

/* The record the runtime keeps to destroy the screen object at exit. */
int data_ov010_021b9884[3] = {0};
Screen data_ov010_021b9890 = {0};
SpriteEntry data_ov010_021b9bec[128] = {0};

/* The height that can be scrolled: the rows less the 151 lines on show, rounded
 * up to a whole row. */
int func_ov010_021b6814(void) {
    int row = func_ov005_021ac9c8(data_ov010_021b9890.list);
    int height = row * func_ov005_021ab108(data_ov010_021b9890.layout, 2) - 151;
    if (height < 0) height = 0;
    else height += row - (int)(func_020b3870(height, row) >> 32);
    return height;
}

/* Opens or closes one entry; a negative key stands for the one at index. */
int func_ov010_021b6868(int index, int key) {
    Screen *s = &data_ov010_021b9890;
    int wanted = key;
    int opened;
    if (key < 0) wanted = func_ov005_021ac9d0(s->list, index);
    if (func_ov005_021ab384(s->layout, wanted, 2) != 0) {
        func_ov005_021ab354(s->layout, wanted, 2);
        s->flags.all |= 2;
        opened = 0;
    } else {
        func_ov005_021ab32c(s->layout, wanted, 2);
        opened = 1;
    }
    s->flags.all = (s->flags.all & ~1) | 1;
    func_02037208(86, -1, 0, 1);
    func_ov010_021b2450(s->scroll, 0, func_ov010_021b6814());
    func_ov005_021ab6ac(s->list);
    s->wanted = wanted;
    return opened;
}

/* Counts the entries with flag 1 from the first one down to last. */
int func_ov010_021b691c(Layout *layout, int last) {
    Cursor3 child;
    int count;
    int key = func_ov005_021ab274(layout, func_ov005_021ab318(layout, last), &child);
    count = 0;
    if (func_ov005_021ab384(layout, key, 1) != 0) count++;
    while (key != last) {
        key = func_ov005_021ab2e0(layout, &child);
        if (key == 0) { count = 0; break; }
        if (func_ov005_021ab384(layout, key, 1) != 0) count++;
    }
    return count;
}

int func_ov010_021b69b4(int key) {
    int parent = func_ov005_021ab318(data_ov010_021b9890.layout, key);
    if (func_ov005_021ab3a0(data_ov010_021b9890.layout, parent) != 0) return -1;
    return func_ov005_021ab3b4(data_ov010_021b9890.layout, parent);
}

/* The text of an entry, with the colour and the icon to draw it in. */
char *func_ov010_021b6a00(int key, int *colour, int *icon) {
    Screen *s = &data_ov010_021b9890;
    int kind = func_ov005_021ab3a0(data_ov010_021b9890.layout, key);
    int index = func_ov005_021ab3b4(data_ov010_021b9890.layout, key);
    int id = (u16)func_ov005_021ab3b4(data_ov010_021b9890.layout, key);
    char *text;
    if (kind != 0) text = s->titles + s->titleOffset[kind - 0x7e4];
    else text = s->labels + s->labelOffset[index];
    if (colour != 0) {
        if (func_ov005_021ab384(s->layout, key, 8) != 0) *colour = 4;
        else *colour = 0x3fff;
    }
    if (icon != 0) {
        if (func_ov005_021ab260(s->layout, key) == 0) {
            if (func_ov005_021ab384(s->layout, key, 8) == 0) {
                int open = 1;
                if (!(data_02106804[id >> 5] & (1U << (id & 31)))) open = 0;
                if (open == 1) *icon = 2;
                else *icon = 3;
            } else *icon = 0x3fff;
        } else {
            if (func_ov005_021ab384(s->layout, key, 2) != 0) *icon = 0;
            else *icon = 1;
        }
    }
    return text;
}

/* The list calls this when an entry is touched. */
void func_ov010_021b6b58(int key, Rect *touched) {
    Screen *s = &data_ov010_021b9890;
    int row = func_ov005_021ac9c8(data_ov010_021b9890.list);
    int index = 0;
    if (row > 0) index = func_020b3870(touched->top - 0x24, row);
    if (s->mode != 2) return;
    if (touched->bottom - touched->top < row) return;
    if (index == s->cursor.index) {
        s->flags.all |= 0x10;
        return;
    }
    func_ov010_021b3a14(&s->cursor, index);
    s->wanted = key;
    func_02037208(0x38, -1, 0, 1);
}

int func_ov010_021b6c00(void) { return func_02037208(0x38, -1, 0, 1); }

void func_ov010_021b6c1c(void) { data_ov010_021b9890.flags.all |= 4; }

void func_ov010_021b6c34(void) { data_ov010_021b9890.flags.all |= 8; }

/* Moves and draws the list. Returns how many sprites it used. */
int func_ov010_021b6c4c(SpriteEntry **out) {
    Screen *s = &data_ov010_021b9890;
    int total, position, count;
    int x, y;
    func_ov005_021abb00(data_ov010_021b9890.list);
    total = 0;
    total += func_ov010_021b2630(data_ov010_021b9890.scroll, &data_ov010_021b9890.sprites, out);
    position = func_ov010_021b238c(data_ov010_021b9890.scroll);
    if (data_ov010_021b9890.scroll->active != 0) s->flags.bit.redraw = 1;
    else if (s->list->state == 0) {
        count = func_ov005_021ac9c8(s->list);
        if (count > 0) {
            int rest = (int)(func_020b3870(position, count) >> 32);
            if (rest >= (count >> 1)) {
                position += count;
                s->flags.bit.redraw = 1;
                position -= rest;
            } else if (rest > 0) {
                position -= rest;
                s->flags.bit.redraw = 1;
            }
            func_ov010_021b23f4(s->scroll, position);
        }
    }
    func_ov005_021abc68(s->list, 0, position);
    if (s->flags.bit.redraw == 1) {
        s->flags.bit.redraw = 0;
        func_ov005_021abe5c(s->list);
        func_ov005_021ac91c(s->list);
    }
    {
        int moved = func_ov005_021ab858(s->list, 0x1000, &s->sprites, out);
        total += s->list->used;
        if (moved == 1) {
            func_ov005_021abc74(s->list, &x, &y);
            func_ov010_021b23f4(s->scroll, y);
            s->flags.bit.redraw = 1;
        }
    }
    if (s->flags.bit.reselect == 1 && s->flags.bit.redraw == 0) {
        count = func_ov005_021ac984(s->list);
        for (position = 0; position < count; position++) {
            if (s->wanted == func_ov005_021ac9d0(s->list, position)) {
                func_ov010_021b3a14(&s->cursor, position);
                break;
            }
        }
        s->flags.bit.reselect = 0;
    }
    func_ov010_021b3734(&s->cursor, 0, func_ov005_021ab108(s->layout, 2) - 1);
    return total + func_ov010_021b3774(&s->cursor, 0x1000, &s->sprites, out);
}

/* The buttons while the list is shown. */
int func_ov010_021b6e84(void) {
    Screen *s = &data_ov010_021b9890;
    int mode = data_ov010_021b9890.mode;
    if (data_ov010_021b9890.cursor.state == 1 && s->list->state == 0) {
        int key, index, i;
        index = s->cursor.index;
        key = func_ov005_021ac9d0(s->list, index);
        if (data_02104bac.pressed & 2) {
            s->flags.all |= 4;
        } else if (data_02104bac.pressed & 1) {
            s->flags.all |= 0x10;
        } else if ((data_02104bac.held & 0x40) && s->cursor.index >= 0) {
            if (func_ov010_021b3998(&s->cursor) == 0) func_ov005_021aca30(s->list, 0x8000);
        } else if ((data_02104bac.held & 0x80) &&
                   (i = s->cursor.index, i < func_ov005_021ab108(s->layout, 2) - 1)) {
            if (func_ov010_021b39c0(&s->cursor) == 0) func_ov005_021aca64(s->list, 0x8000);
        } else if (data_02104bac.held & 0x10) {
            if (func_ov005_021ab260(s->layout, key) > 0) {
                if (func_ov005_021ab384(s->layout, key, 2) == 0) func_ov010_021b6868(index, -1);
                else if (index == func_ov005_021ac984(s->list) - 1) func_ov005_021aca64(s->list, 0x8000);
                else func_ov010_021b39c0(&s->cursor);
            }
        } else if (data_02104bac.held & 0x20) {
            if (func_ov005_021ab260(s->layout, key) > 0 && func_ov005_021ab384(s->layout, key, 2) != 0) {
                func_ov010_021b6868(index, -1);
            } else {
                int parent, count;
                parent = func_ov005_021ab318(s->layout, key);
                count = func_ov005_021ac984(s->list);
                if (parent != 0) {
                    for (i = 0; i < count; i++) {
                        if (parent == func_ov005_021ac9d0(s->list, i)) {
                            func_ov010_021b3a14(&s->cursor, i);
                            break;
                        }
                    }
                    if (i == count) {
                        s->wanted = parent;
                        parent = func_ov005_021ac9dc(s->list, parent);
                        func_ov010_021b23f4(s->scroll, parent * func_ov005_021ac9c8(s->list));
                        s->flags.bit.redraw = 1;
                        func_ov010_021b3a14(&s->cursor, 0);
                    }
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        }
    }
    return mode;
}

int func_ov010_021b7104(SpriteEntry **out) {
    int total = 0;
    total += func_ov010_021b2924(&data_ov010_021b9890.next, &data_ov010_021b9890.sprites, out);
    return total;
}

/* The buttons while the detail page is shown. */
int func_ov010_021b7128(void) {
    u16 pressed = data_02104bac.pressed;
    int mode = data_ov010_021b9890.mode;
    Screen *s = &data_ov010_021b9890;
    if (pressed & 2) s->flags.all |= 4;
    else if (pressed & 1) s->flags.all |= 0x10;
    if (s->flags.bit.next == 1) s->flags.all |= 0x10;
    return mode;
}

/* Closes the window over the list; returns 1 once it is shut. */
int func_ov010_021b718c(int step) {
    Screen *s = &data_ov010_021b9890;
    int half;
    data_ov010_021b9890.fade -= step;
    if (data_ov010_021b9890.fade < 0) s->fade = 0;
    half = (int)func_020b3870(151 * s->fade, s->fadeLength) / 2;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = (((111 - half) << 8) & 0xff00) | ((111 + half) & 0xff);
    if (s->fade == 0) {
        s->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* Opens the window over the list; returns 1 once it is fully open. */
int func_ov010_021b7218(int step) {
    Screen *s = &data_ov010_021b9890;
    int half;
    data_ov010_021b9890.fade -= step;
    if (data_ov010_021b9890.fade < 0) s->fade = 0;
    half = (int)func_020b3870(151 * (s->fadeLength - s->fade), s->fadeLength) / 2;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = (((111 - half) << 8) & 0xff00) | ((111 + half) & 0xff);
    if (s->fade != 0) return 0;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = 0x24bb;
    s->fadeLength = 0;
    return 1;
}

int func_ov010_021b72c0(void) {
    u32 bits[2];
    Cursor3 child;
    Screen *s = &data_ov010_021b9890;
    int i, total;
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u16 *)0x04001050 = 0;
    Fill32(0, s, sizeof(Screen));
    data_ov010_021b9890.choice = -1;
    func_02094504(0x200, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    func_0208d138(4);
    func_0208d0bc(8);
    func_0208d030(0x80);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0xd10;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0xf00;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x1f88;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x1f88;
    func_02001bc8((u16 *)0x05000420, 0x1fff, 0xff);
    func_02001bc8((u16 *)0x050005a0, 0x1fff, 0x100);
    func_0202adf8(data_ov010_021b9890.text);
    data_ov010_021b9890.text[0] = data_02104f4c.language;
    func_02005bfc(2);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_0207f420();
    func_0207f138(&data_ov010_021b9890.sprites, 0, 0x80, 1);
    *(volatile u16 *)0x04001008 &= ~0x40;
    *(volatile unsigned char *)0x0400104c = 0;
    *(volatile unsigned char *)0x0400104d = 0;
    data_ov010_021b9890.scroll = &data_ov010_021b8c2c;
    func_ov010_021b235c(&data_ov010_021b8c2c);
    func_ov010_021b2864(&data_ov010_021b9890.back);
    data_ov010_021b9890.layout = &data_ov005_021b1db4;
    data_ov010_021b9890.list = &data_ov005_021b1ddc;
    {
        Rect area = listArea;
        Ids3 ids;
        func_ov005_021aaf08(&data_ov005_021b1db4);
        func_ov005_021aaf6c(data_ov010_021b9890.layout, data_020c3f4c);
        func_0200a7a4(bits);
        Copy32(bits, data_021067f4, 8);
        for (i = 1; i <= func_ov005_021ab0fc(s->layout); i++) {
            int id;
            func_ov005_021ab3a0(s->layout, i);
            func_ov005_021ab3b4(s->layout, i);
            id = (u16)func_ov005_021ab3b4(data_ov010_021b9890.layout, i);
            if (func_ov005_021ab260(s->layout, i) == 0) {
                int parent;
                int owned = (bits[id >> 5] & (1u << (id & 31))) ? 1 : 0;
                parent = func_ov005_021ab318(s->layout, i);
                if (owned == 1) {
                    func_ov005_021ab32c(s->layout, i, 1);
                    while (parent != 0) {
                        func_ov005_021ab32c(s->layout, parent, 1);
                        parent = func_ov005_021ab318(s->layout, parent);
                    }
                    {
                        int found, key, above;
                        int seen;
                        above = func_ov005_021ab318(s->layout, i);
                        seen = (data_02104f4c.seen2[id >> 5] & (1u << (id & 31))) ? 1 : 0;
                        if (seen == 0) func_ov005_021ab32c(s->layout, i, 8);
                        else func_ov005_021ab354(s->layout, i, 8);
                        while (above != 0) {
                            found = 0;
                            key = func_ov005_021ab274(s->layout, above, &child);
                            while (key != 0) {
                                if (func_ov005_021ab384(s->layout, key, 8) != 0) {
                                    if (func_ov005_021ab384(s->layout, key, 1) != 0) { found = 1; break; }
                                }
                                key = func_ov005_021ab2e0(s->layout, &child);
                            }
                            if (found == 1) func_ov005_021ab32c(s->layout, above, 8);
                            else func_ov005_021ab354(s->layout, above, 8);
                            above = func_ov005_021ab318(s->layout, above);
                        }
                    }
                }
            }
            if (func_ov005_021ab260(s->layout, i) > 0) func_ov005_021ab354(s->layout, i, 2);
        }
        total = 0;
        for (i = 0; i < 77; i++) {
            s->titleOffset[i] = total;
            total = (total + Strlen(func_0202c0c0(i + 0x7e4)) + 4) & ~3;
        }
        s->titles = Task_PostLocked(total, 4, 0);
        Fill32(0, s->titles, total);
        ids = labelIds;
        total = 0;
        for (i = 0; i < 3; i++) {
            s->labelOffset[i] = total;
            total = (total + Strlen(func_0202c0c0(ids.v[i])) + 4) & ~3;
        }
        s->labels = Task_PostLocked(total, 4, 0);
        Fill32(0, s->labels, total);
        for (i = 0; i < 77; i++) func_020a6afc(s->titles + s->titleOffset[i], func_0202c0c0(i + 0x7e4));
        for (i = 0; i < 3; i++) func_020a6afc(s->labels + s->labelOffset[i], func_0202c0c0(ids.v[i]));
        func_ov005_021ab3e8(s->list, s->layout, &area, 0, 15, func_ov010_021b6a00);
        s->list->columns = 2;
        func_ov005_021acacc(s->list, func_ov010_021b6b58);
        func_ov005_021acad4(s->list, func_ov010_021b6c00);
        if (data_021040ac.jump != 0) {
            int i, count, kind, id, key;
            count = 0;
            for (i = 1; i <= func_ov005_021ab0fc(s->layout); i++) {
                kind = func_ov005_021ab3a0(s->layout, i);
                func_ov005_021ab3b4(s->layout, i);
                id = (u16)func_ov005_021ab3b4(data_ov010_021b9890.layout, i);
                if (kind != 0 && id == data_021040ac.card) {
                    count += func_ov010_021b691c(s->layout, i);
                    break;
                }
            }
            if (i <= func_ov005_021ab0fc(s->layout)) {
                key = func_ov005_021ab318(s->layout, i);
                while (key != 0) {
                    func_ov005_021ab32c(s->layout, key, 2);
                    count += func_ov010_021b691c(s->layout, key);
                    key = func_ov005_021ab318(s->layout, key);
                }
            }
            data_021040ac.jump = 0;
        }
        s->mode = 0;
        return 1;
    }
}

/* Loads the pictures and places the parts of the screen. */
int func_ov010_021b799c(void) {
    Screen *s = &data_ov010_021b9890;
    int i;
    func_ov010_021b34dc(2, 0, 0);
    func_ov010_021b3564(&data_ov010_021b9890.cellsTask, &data_ov010_021b9890.tilesTask,
                        &data_ov010_021b9890.cells, &data_ov010_021b9890.tiles);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 4:
            func_0207fd60(&s->icon, func_0207e3bc(s->cells, frameCells[data_02104f4c.language][i]), s->tiles);
            func_0207fce0(&s->icon, 0x1000);
            s->icon.visible = 1;
            s->frames[i] = s->icon.frame;
            break;
        default:
            s->frames[i] = func_0207e638(s->tiles, frameCells[data_02104f4c.language][i]);
            break;
        }
    }
    func_ov005_021acadc(s->list, 2, s->frames, s->cells, s->tiles);
    {
        Cells6 cells = scrollCells;
        func_ov010_021b2514(s->scroll, 0, 0xe4, 0x23);
        func_ov010_021b2514(s->scroll, 1, 0xe4, 0xa4);
        func_ov010_021b2514(s->scroll, 2, 0xe4, 0x23);
        func_ov010_021b2450(s->scroll, 0, func_ov010_021b6814());
        func_ov010_021b2490(s->scroll, 151);
        func_ov010_021b25f8(s->scroll, s->tiles, cells.v);
    }
    {
        Cells2 cells = backCells;
        func_ov010_021b28f0(&s->back, s->tiles, cells.v);
        func_ov010_021b2890(&s->back, 0xe4, 4, 0x18, 0x18);
        func_ov010_021b287c(&s->back, func_ov010_021b6c1c, 1);
        func_ov010_021b2888(&s->back, 0);
    }
    {
        Cells2 cells = nextCells;
        func_ov010_021b28f0(&s->next, s->tiles, cells.v);
        func_ov010_021b2890(&s->next, 7, 0x90, 0xda, 0x10);
        func_ov010_021b287c(&s->next, func_ov010_021b6c34, 1);
        func_ov010_021b2888(&s->next, 0);
    }
    {
        Rect area = cursorArea;
        func_ov010_021b3664(&s->cursor, s->cells, s->tiles);
        func_ov010_021b36e4(&s->cursor, &area);
        s->cursor.disabled = 0;
        func_ov005_021ab6ac(s->list);
        func_ov005_021abe5c(s->list);
        func_ov005_021ac91c(s->list);
    }
    {
        Rect area = titleArea;
        func_ov010_021b2c18(2, 5, &area, 1, 1);
    }
    func_ov010_021b32ac(6, 1, 2);
    func_ov010_021b32ac(7, 1, 2);
    *(volatile u16 *)0x04001048 = (*(volatile u16 *)0x04001048 & ~0x3f) | 0x3b;
    *(volatile u16 *)0x0400104a = (*(volatile u16 *)0x0400104a & ~0x3f) | 0x1f;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = 0x24bb;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0xe000) | 0x2000;
    s->scroll->disabled = 1;
    s->cursor.disabled = 1;
    func_020373cc(func_020139b4() + 15, 1, 0, -1);
    return 1;
}

/* One frame of the fade that brings the screen in. */
int func_ov010_021b7d60(void) {
    int total = 0;
    SpriteEntry *out = data_ov010_021b9bec;
    Screen *s = &data_ov010_021b9890;
    int brightness = func_0208c844((volatile u16 *)0x0400006c);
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
    func_0207ed94(&data_ov010_021b9890.sprites);
    func_0207ec68(&data_ov010_021b9890.sprites);
    total += func_ov010_021b6c4c(&out);
    total += func_ov010_021b2924(&data_ov010_021b9890.back, &data_ov010_021b9890.sprites, &out);
    if (total > 0) func_0207f05c(&s->sprites, data_ov010_021b9bec, (u16)total);
    func_0208c884((u16 *)0x0400106c, brightness);
    if (data_ov010_021b8d44.fade == 0) {
        int mode = 2;
        s->scroll->disabled = 0;
        s->cursor.disabled = 0;
        s->mode = mode;
    }
    return 1;
}

static inline void startFade(int length) {
    data_ov010_021b9890.fade = data_ov010_021b9890.fadeLength = length;
}

/* One frame of the screen. Returns 1 when it is time to leave it. */
int func_ov010_021b7eac(void) {
    Screen *s = &data_ov010_021b9890;
    int total = 0;
    SpriteEntry *out = data_ov010_021b9bec;
    int result = total;
    int mode = data_ov010_021b9890.mode;
    func_0207ed94(&data_ov010_021b9890.sprites);
    func_0207ec68(&data_ov010_021b9890.sprites);
    switch (data_ov010_021b9890.mode) {
    case 2:
        total += func_ov010_021b6c4c(&out);
        break;
    case 3:
        if (func_ov010_021b718c(0x1000) == 0) total += func_ov010_021b6c4c(&out);
        else {
            int key = func_ov005_021ac9d0(s->list, s->cursor.index);
            int kind = func_ov005_021ab3a0(s->layout, key);
            char *text;
            char *vram;
            Rect area;
            func_ov005_021ab3b4(s->layout, key);
            func_ov005_021ab3b4(data_ov010_021b9890.layout, key);
            text = s->titles + s->titleOffset[kind - 0x7e4];
            vram = Vram_GetBankBaseCD();
            func_020054a4(text, 14);
            func_ov010_021b2db8(4, 0, 0x400);
            func_ov010_021b2ddc(4);
            func_02001d0c(&data_02102c90, 26, 19);
            func_02001d68(data_02104f4c.language);
            data_02102c90.flags &= ~0x800000;
            func_02001dc4(&data_02102c90, 4);
            func_02001ddc(&data_02102c90, text, vram + 32, 4, 20, 14, func_02005088);
            area.left = 1; area.top = 4; area.right = 26; area.bottom = 6;
            func_ov010_021b35e4(4, &area, 1, 13);
            area.left = 1; area.top = 10; area.right = 26; area.bottom = 13;
            func_ov010_021b35e4(4, &area, 157, 15);
            *(volatile u32 *)0x04001010 = 0;
            mode = 4;
        }
        break;
    case 4:
        startFade(0x1000);
        while (func_ov010_021b7218(0x1000) == 0) {}
        if (func_020055b4(&data_02102c90) == 1) {
            char *vram = Vram_GetBankBaseCD();
            char *text;
            int x;
            func_02001d0c(&data_02102c90, 26, 19);
            func_02001d68(data_02104f4c.language);
            data_02102c90.flags &= ~0x800000;
            text = s->titles + s->titleOffset[68];
            func_02004f58(&data_02102c90, text, vram + 32, 4, 60, 12);
            func_0202adf8(s->text);
            s->text[0] = data_02104f4c.language;
            text = func_0202c0c0(31);
            x = ((218 - func_020054a4(text, 14)) >> 1) - 5;
            func_02004fe8(&data_02102c90, text, vram + 32, x, 112, 14);
            mode = 5;
        }
        break;
    case 5:
        total += func_ov010_021b7104(&out);
        break;
    case 6:
        if (func_ov010_021b718c(0x1000) == 0) total += func_ov010_021b7104(&out);
        else if (s->choice == -1) {
            func_ov010_021b2ddc(4);
            s->flags.bit.redraw = 1;
            func_ov005_021ab6ac(s->list);
            s->scroll->disabled = 0;
            s->cursor.disabled = 0;
            mode = 1;
            startFade(0x10000);
        } else {
            func_ov005_021ac9d0(s->list, s->cursor.index);
            func_02012560(s->choice, s->count);
            data_ov010_021b8d44.next = func_0201261c;
            mode = 7;
            result = 1;
        }
        break;
    case 1:
        total += func_ov010_021b6c4c(&out);
        if (func_ov010_021b7218(0x1000) == 1) mode = 2;
        break;
    }
    total += func_ov010_021b2924(&s->back, &s->sprites, &out);
    if (total > 0) func_0207f05c(&s->sprites, data_ov010_021b9bec, (u16)total);
    if (func_02006194() == 0) {
        switch (s->mode) {
        case 2: mode = func_ov010_021b6e84(); break;
        case 5: mode = func_ov010_021b7128(); break;
        }
    }
    if (s->flags.bit.back == 1) {
        func_02037208(66, -1, 0, 1);
        s->flags.bit.back = 0;
        switch (s->mode) {
        case 2:
            s->scroll->disabled = 1;
            result = 1;
            s->cursor.disabled = 1;
            s->mode = 3;
            break;
        case 5:
            s->choice = -1;
            startFade(0x10000);
            mode = 6;
            break;
        }
    }
    if (s->flags.bit.confirm == 1) {
        int key, index, id;
        index = s->cursor.index;
        key = func_ov005_021ac9d0(s->list, index);
        func_ov005_021ab3a0(s->layout, key);
        func_ov005_021ab3b4(s->layout, key);
        id = (u16)func_ov005_021ab3b4(data_ov010_021b9890.layout, key);
        s->flags.bit.confirm = 0;
        switch (s->mode) {
        case 2:
            if (func_ov005_021ab260(s->layout, key) == 0) {
                startFade(0x10000);
                s->scroll->disabled = 1;
                s->cursor.disabled = 1;
                func_02037208(58, -1, 0, 1);
                mode = 3;
            } else func_ov010_021b6868(index, -1);
            break;
        case 5: {
            int open = 1;
            if (!(data_02106804[id >> 5] & (1u << (id & 31)))) open = 0;
            s->choice = id;
            if (open != 0) s->count = 0;
            else s->count = func_ov010_021b69b4(key) + 1;
            startFade(0x10000);
            func_02037208(58, -1, 0, 1);
            mode = 6;
        } break;
        }
    }
    func_0207fd28(&s->icon, 0x1000);
    s->frames[4] = s->icon.frame;
    s->mode = mode;
    return result;
}

/* One frame of the fade that takes the screen out. */
int func_ov010_021b8514(void) {
    int brightness;
    Screen *s = &data_ov010_021b9890;
    SpriteEntry *out;
    int total;
    brightness = func_0208c844((volatile u16 *)0x0400006c);
    out = data_ov010_021b9bec;
    total = 0;
    func_0207ed94(&data_ov010_021b9890.sprites);
    func_0207ec68(&data_ov010_021b9890.sprites);
    switch (data_ov010_021b9890.mode) {
    case 3: total += func_ov010_021b6c4c(&out); break;
    case 7: total += func_ov010_021b7104(&out); break;
    }
    total += func_ov010_021b2924(&s->back, &s->sprites, &out);
    if (total > 0) func_0207f05c(&s->sprites, data_ov010_021b9bec, (u16)total);
    func_0208c884((u16 *)0x0400106c, brightness);
    if (data_ov010_021b8d44.fade == 0) *(volatile u32 *)0x04001000 &= ~0x1f00;
    return 1;
}

static inline int isOpen(u32 *bits, int id) {
    return (bits[id >> 5] & (1 << (id & 31))) ? 1 : 0;
}

/* Works out which top entries are complete, then releases the screen's work. */
int func_ov010_021b8608(void) {
    Cursor3 child;
    u16 top[4];
    Screen *s = &data_ov010_021b9890;
    Save *save = &data_02104f4c;
    int count, i, key, j, ok;
    u16 id;
    func_ov010_021b35a4(&data_ov010_021b9890.cellsTask, &data_ov010_021b9890.tilesTask,
                        &data_ov010_021b9890.cells, &data_ov010_021b9890.tiles);
    count = 0;
    top[0] = func_ov005_021ab274(data_ov010_021b9890.layout, count, &child);
    do {
        count++;
        top[count] = func_ov005_021ab2e0(s->layout, &child);
        if (top[count] == 0) break;
    } while (count < 4);
    save->complete2 |= -1;
    for (i = 1; i <= func_ov005_021ab0fc(s->layout); i++) {
        func_ov005_021ab3b4(s->layout, i);
        id = func_ov005_021ab3b4(data_ov010_021b9890.layout, i);
        ok = 1;
        if (func_ov005_021ab260(s->layout, i) > 0) continue;
        if (func_ov005_021ab384(s->layout, i, 8) != 0) ok = 0;
        if (isOpen(data_02104f4c.open2, id) == 0) ok = 0;
        if (ok) continue;
        key = func_ov005_021ab318(s->layout, i);
        while (func_ov005_021ab318(s->layout, key) > 0) key = func_ov005_021ab318(s->layout, key);
        for (j = 0; j < count; j++) {
            if (key == top[j]) {
                save->complete2 &= ~(1 << j);
                break;
            }
        }
    }
    func_ov005_021abbfc(s->list);
    func_ov005_021aaf40(s->layout);
    Task_InvokeLocked(s->titles);
    Task_InvokeLocked(s->labels);
    return 1;
}

Screen *func_ov010_021b8848(Screen *s) {
    func_ov010_021b3660(&s->cursor);
    func_ov010_021b2860(&s->next);
    func_ov010_021b2860(&s->back);
    return s;
}
