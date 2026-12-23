/* The second list screen: its set-up, its two fades, the list, the detail page
 * and the exit.
 *
 * The three variables below belong to this file. The set-up clears the screen
 * object in one call of size 0x35c, which ends where the sprite buffer begins,
 * and one destructor (func_ov010_021b8748) covers it. The functions here reach
 * its members by an offset from data_ov010_021b9784, which mwccarm does only
 * for variables defined in the same file. */
#include "ov010_screens.h"

extern struct { char pad[0xb8c]; int card; char padb90[0xc]; int jump; } data_02103fcc;
extern int data_020c3e6c;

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
    struct { u32 redraw:1, reselect:1, back:1, next:1, confirm:1, rest:27; } flags;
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
int data_ov010_021b9784[3] = {0};
Screen data_ov010_021b9790 = {0};
SpriteEntry data_ov010_021b9aec[128] = {0};

/* The height that can be scrolled: the rows less the 151 lines on show, rounded
 * up to a whole row. */
int func_ov010_021b6714(void) {
    int row = func_ov005_021ac8c0(data_ov010_021b9790.list);
    int height = row * func_ov005_021ab028(data_ov010_021b9790.layout, 2) - 151;
    if (height < 0) height = 0;
    else height += row - height % row;
    return height;
}

/* Opens or closes one entry; a negative key stands for the one at index. */
int func_ov010_021b6768(int index, int key) {
    Screen *s = &data_ov010_021b9790;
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
    func_ov010_021b2350(s->scroll, 0, func_ov010_021b6714());
    func_ov005_021ab5cc(s->list);
    s->wanted = wanted;
    return opened;
}

/* Counts the entries with flag 1 from the first one down to last. */
int func_ov010_021b681c(Layout *layout, int last) {
    Cursor3 child;
    int count;
    int key = func_ov005_021ab194(layout, func_ov005_021ab238(layout, last), &child);
    count = 0;
    if (func_ov005_021ab2a4(layout, key, 1) != 0) count++;
    while (key != last) {
        key = func_ov005_021ab200(layout, &child);
        if (key == 0) { count = 0; break; }
        if (func_ov005_021ab2a4(layout, key, 1) != 0) count++;
    }
    return count;
}

int func_ov010_021b68b4(int key) {
    int parent = func_ov005_021ab238(data_ov010_021b9790.layout, key);
    if (func_ov005_021ab2c0(data_ov010_021b9790.layout, parent) != 0) return -1;
    return func_ov005_021ab2d4(data_ov010_021b9790.layout, parent);
}

/* The text of an entry, with the colour and the icon to draw it in. */
char *func_ov010_021b6900(int key, int *colour, int *icon) {
    Screen *s = &data_ov010_021b9790;
    int kind = func_ov005_021ab2c0(data_ov010_021b9790.layout, key);
    int index = func_ov005_021ab2d4(data_ov010_021b9790.layout, key);
    int id = (u16)func_ov005_021ab2d4(data_ov010_021b9790.layout, key);
    char *text;
    if (kind != 0) text = s->titles + s->titleOffset[kind - 0x7e4];
    else text = s->labels + s->labelOffset[index];
    if (colour != 0) {
        if (func_ov005_021ab2a4(s->layout, key, 8) != 0) *colour = 4;
        else *colour = 0x3fff;
    }
    if (icon != 0) {
        if (func_ov005_021ab180(s->layout, key) == 0) {
            if (func_ov005_021ab2a4(s->layout, key, 8) == 0) {
                int open = 1;
                if (!(data_02104e6c.open2[id >> 5] & (1U << (id & 31)))) open = 0;
                if (open == 1) *icon = 2;
                else *icon = 3;
            } else *icon = 0x3fff;
        } else {
            if (func_ov005_021ab2a4(s->layout, key, 2) != 0) *icon = 0;
            else *icon = 1;
        }
    }
    return text;
}

/* The list calls this when an entry is touched. */
void func_ov010_021b6a58(int key, Rect *touched) {
    Screen *s = &data_ov010_021b9790;
    int row = func_ov005_021ac8c0(data_ov010_021b9790.list);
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

int func_ov010_021b6b00(void) { return func_020371b8(0x38, -1, 0, 1); }

void func_ov010_021b6b1c(void) { data_ov010_021b9790.flags.back = 1; }

void func_ov010_021b6b34(void) { data_ov010_021b9790.flags.next = 1; }

/* Moves and draws the list. Returns how many sprites it used. */
int func_ov010_021b6b4c(SpriteEntry **out) {
    Screen *s = &data_ov010_021b9790;
    int total, position, count;
    int x, y;
    func_ov005_021aba20(data_ov010_021b9790.list);
    total = 0;
    total += func_ov010_021b2530(data_ov010_021b9790.scroll, &data_ov010_021b9790.sprites, out);
    position = func_ov010_021b228c(data_ov010_021b9790.scroll);
    if (data_ov010_021b9790.scroll->active != 0) s->flags.redraw = 1;
    else if (s->list->state == 0) {
        count = func_ov005_021ac8c0(s->list);
        if (count > 0) {
            int rest = position % count;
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
    {
        int moved = func_ov005_021ab778(s->list, 0x1000, &s->sprites, out);
        total += s->list->used;
        if (moved == 1) {
            func_ov005_021abb94(s->list, &x, &y);
            func_ov010_021b22f4(s->scroll, y);
            s->flags.redraw = 1;
        }
    }
    if (s->flags.reselect == 1 && s->flags.redraw == 0) {
        count = func_ov005_021ac87c(s->list);
        for (position = 0; position < count; position++) {
            if (s->wanted == func_ov005_021ac8c8(s->list, position)) {
                func_ov010_021b3914(&s->cursor, position);
                break;
            }
        }
        s->flags.reselect = 0;
    }
    func_ov010_021b3634(&s->cursor, 0, func_ov005_021ab028(s->layout, 2) - 1);
    return total + func_ov010_021b3674(&s->cursor, 0x1000, &s->sprites, out);
}

/* The buttons while the list is shown. */
int func_ov010_021b6d84(void) {
    Screen *s = &data_ov010_021b9790;
    int mode = data_ov010_021b9790.mode;
    if (data_ov010_021b9790.cursor.state == 1 && s->list->state == 0) {
        int key, index, i;
        index = s->cursor.index;
        key = func_ov005_021ac8c8(s->list, index);
        if (data_02104acc.pressed & 2) {
            s->flags.back = 1;
        } else if (data_02104acc.pressed & 1) {
            s->flags.confirm = 1;
        } else if ((data_02104acc.held & 0x40) && s->cursor.index >= 0) {
            if (func_ov010_021b3898(&s->cursor) == 0) func_ov005_021ac928(s->list, 0x8000);
        } else if ((data_02104acc.held & 0x80) &&
                   (i = s->cursor.index, i < func_ov005_021ab028(s->layout, 2) - 1)) {
            if (func_ov010_021b38c0(&s->cursor) == 0) func_ov005_021ac95c(s->list, 0x8000);
        } else if (data_02104acc.held & 0x10) {
            if (func_ov005_021ab180(s->layout, key) > 0) {
                if (func_ov005_021ab2a4(s->layout, key, 2) == 0) func_ov010_021b6768(index, -1);
                else if (index == func_ov005_021ac87c(s->list) - 1) func_ov005_021ac95c(s->list, 0x8000);
                else func_ov010_021b38c0(&s->cursor);
            }
        } else if (data_02104acc.held & 0x20) {
            if (func_ov005_021ab180(s->layout, key) > 0 && func_ov005_021ab2a4(s->layout, key, 2) != 0) {
                func_ov010_021b6768(index, -1);
            } else {
                int parent, count;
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

int func_ov010_021b7004(SpriteEntry **out) {
    int total = 0;
    total += func_ov010_021b2824(&data_ov010_021b9790.next, &data_ov010_021b9790.sprites, out);
    return total;
}

/* The buttons while the detail page is shown. */
int func_ov010_021b7028(void) {
    u16 pressed = data_02104acc.pressed;
    int mode = data_ov010_021b9790.mode;
    Screen *s = &data_ov010_021b9790;
    if (pressed & 2) s->flags.back = 1;
    else if (pressed & 1) s->flags.confirm = 1;
    if (s->flags.next == 1) s->flags.confirm = 1;
    return mode;
}

/* Closes the window over the list; returns 1 once it is shut. */
int func_ov010_021b708c(int step) {
    Screen *s = &data_ov010_021b9790;
    int half;
    data_ov010_021b9790.fade -= step;
    if (data_ov010_021b9790.fade < 0) s->fade = 0;
    half = 151 * s->fade / s->fadeLength / 2;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = (((111 - half) << 8) & 0xff00) | ((111 + half) & 0xff);
    if (s->fade == 0) {
        s->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* Opens the window over the list; returns 1 once it is fully open. */
int func_ov010_021b7118(int step) {
    Screen *s = &data_ov010_021b9790;
    int half;
    data_ov010_021b9790.fade -= step;
    if (data_ov010_021b9790.fade < 0) s->fade = 0;
    half = 151 * (s->fadeLength - s->fade) / s->fadeLength / 2;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = (((111 - half) << 8) & 0xff00) | ((111 + half) & 0xff);
    if (s->fade != 0) return 0;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = 0x24bb;
    s->fadeLength = 0;
    return 1;
}

int func_ov010_021b71c0(void) {
    u32 bits[2];
    Cursor3 child;
    Screen *s = &data_ov010_021b9790;
    int i, total;
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u16 *)0x04001050 = 0;
    Fill32(0, s, sizeof(Screen));
    data_ov010_021b9790.choice = -1;
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0xd10;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0xf00;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x1f88;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x1f88;
    func_02001ba8((u16 *)0x05000420, 0x1fff, 0xff);
    func_02001ba8((u16 *)0x050005a0, 0x1fff, 0x100);
    func_0202ada4(data_ov010_021b9790.text);
    data_ov010_021b9790.text[0] = data_02104e6c.language;
    func_02005be0(2);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G2dInitOamManagerModule();
    func_0207f050(&data_ov010_021b9790.sprites, 0, 0x80, 1);
    *(volatile u16 *)0x04001008 &= ~0x40;
    *(volatile unsigned char *)0x0400104c = 0;
    *(volatile unsigned char *)0x0400104d = 0;
    data_ov010_021b9790.scroll = &data_ov010_021b8b2c;
    func_ov010_021b225c(&data_ov010_021b8b2c);
    func_ov010_021b2764(&data_ov010_021b9790.back);
    data_ov010_021b9790.layout = &data_ov005_021b1cb4;
    data_ov010_021b9790.list = &data_ov005_021b1cdc;
    {
        Rect area = listArea;
        Ids3 ids;
        func_ov005_021aae28(&data_ov005_021b1cb4);
        func_ov005_021aae8c(data_ov010_021b9790.layout, data_020c3e6c);
        func_0200a788(bits);
        Copy32(bits, data_02104e6c.owned2, 8);
        for (i = 1; i <= func_ov005_021ab01c(s->layout); i++) {
            int id;
            func_ov005_021ab2c0(s->layout, i);
            func_ov005_021ab2d4(s->layout, i);
            id = (u16)func_ov005_021ab2d4(data_ov010_021b9790.layout, i);
            if (func_ov005_021ab180(s->layout, i) == 0) {
                int parent;
                int owned = (bits[id >> 5] & (1u << (id & 31))) ? 1 : 0;
                parent = func_ov005_021ab238(s->layout, i);
                if (owned == 1) {
                    func_ov005_021ab24c(s->layout, i, 1);
                    while (parent != 0) {
                        func_ov005_021ab24c(s->layout, parent, 1);
                        parent = func_ov005_021ab238(s->layout, parent);
                    }
                    {
                        int found, key, above;
                        int seen;
                        above = func_ov005_021ab238(s->layout, i);
                        seen = (data_02104e6c.seen2[id >> 5] & (1u << (id & 31))) ? 1 : 0;
                        if (seen == 0) func_ov005_021ab24c(s->layout, i, 8);
                        else func_ov005_021ab274(s->layout, i, 8);
                        while (above != 0) {
                            found = 0;
                            key = func_ov005_021ab194(s->layout, above, &child);
                            while (key != 0) {
                                if (func_ov005_021ab2a4(s->layout, key, 8) != 0) {
                                    if (func_ov005_021ab2a4(s->layout, key, 1) != 0) { found = 1; break; }
                                }
                                key = func_ov005_021ab200(s->layout, &child);
                            }
                            if (found == 1) func_ov005_021ab24c(s->layout, above, 8);
                            else func_ov005_021ab274(s->layout, above, 8);
                            above = func_ov005_021ab238(s->layout, above);
                        }
                    }
                }
            }
            if (func_ov005_021ab180(s->layout, i) > 0) func_ov005_021ab274(s->layout, i, 2);
        }
        total = 0;
        for (i = 0; i < 77; i++) {
            s->titleOffset[i] = total;
            total = (total + Strlen(func_0202c06c(i + 0x7e4)) + 4) & ~3;
        }
        s->titles = Task_PostLocked(total, 4, 0);
        Fill32(0, s->titles, total);
        ids = labelIds;
        total = 0;
        for (i = 0; i < 3; i++) {
            s->labelOffset[i] = total;
            total = (total + Strlen(func_0202c06c(ids.v[i])) + 4) & ~3;
        }
        s->labels = Task_PostLocked(total, 4, 0);
        Fill32(0, s->labels, total);
        for (i = 0; i < 77; i++) STD_CopyString(s->titles + s->titleOffset[i], func_0202c06c(i + 0x7e4));
        for (i = 0; i < 3; i++) STD_CopyString(s->labels + s->labelOffset[i], func_0202c06c(ids.v[i]));
        func_ov005_021ab308(s->list, s->layout, &area, 0, 15, func_ov010_021b6900);
        s->list->columns = 2;
        func_ov005_021ac9c4(s->list, func_ov010_021b6a58);
        func_ov005_021ac9cc(s->list, func_ov010_021b6b00);
        if (data_02103fcc.jump != 0) {
            int i, count, kind, id, key;
            count = 0;
            for (i = 1; i <= func_ov005_021ab01c(s->layout); i++) {
                kind = func_ov005_021ab2c0(s->layout, i);
                func_ov005_021ab2d4(s->layout, i);
                id = (u16)func_ov005_021ab2d4(data_ov010_021b9790.layout, i);
                if (kind != 0 && id == data_02103fcc.card) {
                    count += func_ov010_021b681c(s->layout, i);
                    break;
                }
            }
            if (i <= func_ov005_021ab01c(s->layout)) {
                key = func_ov005_021ab238(s->layout, i);
                while (key != 0) {
                    func_ov005_021ab24c(s->layout, key, 2);
                    count += func_ov010_021b681c(s->layout, key);
                    key = func_ov005_021ab238(s->layout, key);
                }
            }
            data_02103fcc.jump = 0;
        }
        s->mode = 0;
        return 1;
    }
}

/* Loads the pictures and places the parts of the screen. */
int func_ov010_021b789c(void) {
    Screen *s = &data_ov010_021b9790;
    int i;
    func_ov010_021b33dc(2, 0, 0);
    func_ov010_021b3464(&data_ov010_021b9790.cellsTask, &data_ov010_021b9790.tilesTask,
                        &data_ov010_021b9790.cells, &data_ov010_021b9790.tiles);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 4:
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
        func_ov010_021b2350(s->scroll, 0, func_ov010_021b6714());
        func_ov010_021b2390(s->scroll, 151);
        func_ov010_021b24f8(s->scroll, s->tiles, cells.v);
    }
    {
        Cells2 cells = backCells;
        func_ov010_021b27f0(&s->back, s->tiles, cells.v);
        func_ov010_021b2790(&s->back, 0xe4, 4, 0x18, 0x18);
        func_ov010_021b277c(&s->back, func_ov010_021b6b1c, 1);
        func_ov010_021b2788(&s->back, 0);
    }
    {
        Cells2 cells = nextCells;
        func_ov010_021b27f0(&s->next, s->tiles, cells.v);
        func_ov010_021b2790(&s->next, 7, 0x90, 0xda, 0x10);
        func_ov010_021b277c(&s->next, func_ov010_021b6b34, 1);
        func_ov010_021b2788(&s->next, 0);
    }
    {
        Rect area = cursorArea;
        func_ov010_021b3564(&s->cursor, s->cells, s->tiles);
        func_ov010_021b35e4(&s->cursor, &area);
        s->cursor.disabled = 0;
        func_ov005_021ab5cc(s->list);
        func_ov005_021abd7c(s->list);
        func_ov005_021ac814(s->list);
    }
    {
        Rect area = titleArea;
        func_ov010_021b2b18(2, 5, &area, 1, 1);
    }
    func_ov010_021b31ac(6, 1, 2);
    func_ov010_021b31ac(7, 1, 2);
    *(volatile u16 *)0x04001048 = (*(volatile u16 *)0x04001048 & ~0x3f) | 0x3b;
    *(volatile u16 *)0x0400104a = (*(volatile u16 *)0x0400104a & ~0x3f) | 0x1f;
    *(volatile u16 *)0x04001040 = 0x4e4;
    *(volatile u16 *)0x04001044 = 0x24bb;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0xe000) | 0x2000;
    s->scroll->disabled = 1;
    s->cursor.disabled = 1;
    func_0203737c(func_02013980() + 15, 1, 0, -1);
    return 1;
}

/* One frame of the fade that brings the screen in. */
int func_ov010_021b7c60(void) {
    int total = 0;
    SpriteEntry *out = data_ov010_021b9aec;
    Screen *s = &data_ov010_021b9790;
    int brightness = GXx_GetMasterBrightness_((volatile u16 *)0x0400006c);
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
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9790.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9790.sprites);
    total += func_ov010_021b6b4c(&out);
    total += func_ov010_021b2824(&data_ov010_021b9790.back, &data_ov010_021b9790.sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9aec, (u16)total);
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
    data_ov010_021b9790.fade = data_ov010_021b9790.fadeLength = length;
}

/* One frame of the screen. Returns 1 when it is time to leave it. */
int func_ov010_021b7dac(void) {
    Screen *s = &data_ov010_021b9790;
    int total = 0;
    SpriteEntry *out = data_ov010_021b9aec;
    int result = total;
    int mode = data_ov010_021b9790.mode;
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9790.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9790.sprites);
    switch (data_ov010_021b9790.mode) {
    case 2:
        total += func_ov010_021b6b4c(&out);
        break;
    case 3:
        if (func_ov010_021b708c(0x1000) == 0) total += func_ov010_021b6b4c(&out);
        else {
            int key = func_ov005_021ac8c8(s->list, s->cursor.index);
            int kind = func_ov005_021ab2c0(s->layout, key);
            char *text;
            char *vram;
            Rect area;
            func_ov005_021ab2d4(s->layout, key);
            func_ov005_021ab2d4(data_ov010_021b9790.layout, key);
            text = s->titles + s->titleOffset[kind - 0x7e4];
            vram = Vram_GetBankBaseCD();
            func_02005488(text, 14);
            func_ov010_021b2cb8(4, 0, 0x400);
            func_ov010_021b2cdc(4);
            func_02001cec(&data_02102bb0, 26, 19);
            func_02001d48(data_02104e6c.language);
            data_02102bb0.flags &= ~0x800000;
            func_02001da4(&data_02102bb0, 4);
            func_02001dbc(&data_02102bb0, text, vram + 32, 4, 20, 14, func_0200506c);
            area.left = 1; area.top = 4; area.right = 26; area.bottom = 6;
            func_ov010_021b34e4(4, &area, 1, 13);
            area.left = 1; area.top = 10; area.right = 26; area.bottom = 13;
            func_ov010_021b34e4(4, &area, 157, 15);
            *(volatile u32 *)0x04001010 = 0;
            mode = 4;
        }
        break;
    case 4:
        startFade(0x1000);
        while (func_ov010_021b7118(0x1000) == 0) {}
        if (func_02005598(&data_02102bb0) == 1) {
            char *vram = Vram_GetBankBaseCD();
            char *text;
            int x;
            func_02001cec(&data_02102bb0, 26, 19);
            func_02001d48(data_02104e6c.language);
            data_02102bb0.flags &= ~0x800000;
            text = s->titles + s->titleOffset[68];
            func_02004f3c(&data_02102bb0, text, vram + 32, 4, 60, 12);
            func_0202ada4(s->text);
            s->text[0] = data_02104e6c.language;
            text = func_0202c06c(31);
            x = ((218 - func_02005488(text, 14)) >> 1) - 5;
            func_02004fcc(&data_02102bb0, text, vram + 32, x, 112, 14);
            mode = 5;
        }
        break;
    case 5:
        total += func_ov010_021b7004(&out);
        break;
    case 6:
        if (func_ov010_021b708c(0x1000) == 0) total += func_ov010_021b7004(&out);
        else if (s->choice == -1) {
            func_ov010_021b2cdc(4);
            s->flags.redraw = 1;
            func_ov005_021ab5cc(s->list);
            s->scroll->disabled = 0;
            s->cursor.disabled = 0;
            mode = 1;
            startFade(0x10000);
        } else {
            func_ov005_021ac8c8(s->list, s->cursor.index);
            func_0201252c(s->choice, s->count);
            data_ov010_021b8c44.next = func_020125e8;
            mode = 7;
            result = 1;
        }
        break;
    case 1:
        total += func_ov010_021b6b4c(&out);
        if (func_ov010_021b7118(0x1000) == 1) mode = 2;
        break;
    }
    total += func_ov010_021b2824(&s->back, &s->sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9aec, (u16)total);
    if (func_02006178() == 0) {
        switch (s->mode) {
        case 2: mode = func_ov010_021b6d84(); break;
        case 5: mode = func_ov010_021b7028(); break;
        }
    }
    if (s->flags.back == 1) {
        func_020371b8(66, -1, 0, 1);
        s->flags.back = 0;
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
    if (s->flags.confirm == 1) {
        int key, index, id;
        index = s->cursor.index;
        key = func_ov005_021ac8c8(s->list, index);
        func_ov005_021ab2c0(s->layout, key);
        func_ov005_021ab2d4(s->layout, key);
        id = (u16)func_ov005_021ab2d4(data_ov010_021b9790.layout, key);
        s->flags.confirm = 0;
        switch (s->mode) {
        case 2:
            if (func_ov005_021ab180(s->layout, key) == 0) {
                startFade(0x10000);
                s->scroll->disabled = 1;
                s->cursor.disabled = 1;
                func_020371b8(58, -1, 0, 1);
                mode = 3;
            } else func_ov010_021b6768(index, -1);
            break;
        case 5: {
            int open = 1;
            if (!(data_02104e6c.open2[id >> 5] & (1u << (id & 31)))) open = 0;
            s->choice = id;
            if (open != 0) s->count = 0;
            else s->count = func_ov010_021b68b4(key) + 1;
            startFade(0x10000);
            func_020371b8(58, -1, 0, 1);
            mode = 6;
        } break;
        }
    }
    NNS_G2dTickCellAnimation(&s->icon, 0x1000);
    s->frames[4] = s->icon.frame;
    s->mode = mode;
    return result;
}

/* One frame of the fade that takes the screen out. */
int func_ov010_021b8414(void) {
    int brightness;
    Screen *s = &data_ov010_021b9790;
    SpriteEntry *out;
    int total;
    brightness = GXx_GetMasterBrightness_((volatile u16 *)0x0400006c);
    out = data_ov010_021b9aec;
    total = 0;
    NNS_G2dApplyOamManagerToHW(&data_ov010_021b9790.sprites);
    NNS_G2dResetOamManagerBuffer(&data_ov010_021b9790.sprites);
    switch (data_ov010_021b9790.mode) {
    case 3: total += func_ov010_021b6b4c(&out); break;
    case 7: total += func_ov010_021b7004(&out); break;
    }
    total += func_ov010_021b2824(&s->back, &s->sprites, &out);
    if (total > 0) NNS_G2dEntryOamManagerOam(&s->sprites, data_ov010_021b9aec, (u16)total);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, brightness);
    if (data_ov010_021b8c44.fade == 0) *(volatile u32 *)0x04001000 &= ~0x1f00;
    return 1;
}

static inline int isOpen(u32 *bits, int id) {
    return (bits[id >> 5] & (1 << (id & 31))) ? 1 : 0;
}

/* Works out which top entries are complete, then releases the screen's work. */
int func_ov010_021b8508(void) {
    Cursor3 child;
    u16 top[4];
    Screen *s = &data_ov010_021b9790;
    Save *save = &data_02104e6c;
    int count, i, key, j, ok;
    u16 id;
    func_ov010_021b34a4(&data_ov010_021b9790.cellsTask, &data_ov010_021b9790.tilesTask,
                        &data_ov010_021b9790.cells, &data_ov010_021b9790.tiles);
    count = 0;
    top[0] = func_ov005_021ab194(data_ov010_021b9790.layout, count, &child);
    do {
        count++;
        top[count] = func_ov005_021ab200(s->layout, &child);
        if (top[count] == 0) break;
    } while (count < 4);
    save->complete2 |= -1;
    for (i = 1; i <= func_ov005_021ab01c(s->layout); i++) {
        func_ov005_021ab2d4(s->layout, i);
        id = func_ov005_021ab2d4(data_ov010_021b9790.layout, i);
        ok = 1;
        if (func_ov005_021ab180(s->layout, i) > 0) continue;
        if (func_ov005_021ab2a4(s->layout, i, 8) != 0) ok = 0;
        if (isOpen(data_02104e6c.open2, id) == 0) ok = 0;
        if (ok) continue;
        key = func_ov005_021ab238(s->layout, i);
        while (func_ov005_021ab238(s->layout, key) > 0) key = func_ov005_021ab238(s->layout, key);
        for (j = 0; j < count; j++) {
            if (key == top[j]) {
                save->complete2 &= ~(1 << j);
                break;
            }
        }
    }
    func_ov005_021abb1c(s->list);
    func_ov005_021aae60(s->layout);
    Task_InvokeLocked(s->titles);
    Task_InvokeLocked(s->labels);
    return 1;
}

Screen *func_ov010_021b8748(Screen *s) {
    func_ov010_021b3560(&s->cursor);
    func_ov010_021b2760(&s->next);
    func_ov010_021b2760(&s->back);
    return s;
}
