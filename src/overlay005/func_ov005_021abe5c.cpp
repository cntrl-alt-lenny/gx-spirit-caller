/* Draws the visible rows of a scrolling list: icons, texts cut off with an ellipsis, the touch
 * area of each row, and the swap of the list's two background pages.
 * C++ like the original: 021b173c, this part of the overlay's static constructor, constructs
 * data_ov005_021b1ddc with 021ab3e0 and registers its destructor. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

struct Tile { u16 tile : 14, mode : 2; };
struct Entry { char *text; int key; short y; u16 x; u16 icons[2]; };
struct Rect { int key; short x0, y0, x1, y1; };
struct Sprite { Tile tile; short x, y; short unk6; int unk8; char unkc[0x54]; };
struct List {
    char unk0[0xc];
    short x0, y0, x1, y1;
    u16 width, height;
    int buffers[2];
    char unk20[8];
    Rect *rects;
    int *keys;
    int unk30;
    int scroll;
    short unk38;
    u16 spacing;
    Sprite *sprites;
    char unk40[0x1c];
    u16 background : 2, dirty : 1, page : 1, icons : 2, levels : 4, rest : 6;
    short unk5e;
    Entry *entries;
};
struct Settings { int unk0; u32 language : 3; };
struct TextState {
    u32 unk0[8];
    u32 unk20 : 23, unk22 : 1, unk23 : 8;
    u32 unk24 : 8, unk25 : 4, unk25b : 4, unk26 : 16;
    int unk28[3];
};

enum ScreenSize { SCREEN_256x256, SCREEN_512x256, SCREEN_256x512, SCREEN_512x512 };
enum ColorMode { COLOR_16, COLOR_256 };
enum ScreenBase { SCREEN_BASE_0000, SCREEN_BASE_F800 = 31 };
enum CharBase { CHAR_BASE_00000, CHAR_BASE_3C000 = 15 };
enum ExtPalette { EXT_PALETTE_01, EXT_PALETTE_23 };
union BgControl {
    u16 raw;
    struct {
        u16 priority : 2;
        u16 charBase : 4;
        u16 mosaic : 1;
        u16 colorMode : 1;
        u16 screenBase : 5;
        u16 extPalette : 1;
        u16 screenSize : 2;
    };
};

static inline BgControl getSubBg0Control(void) { return *(volatile BgControl *)0x04001008; }
static inline BgControl getSubBg1Control(void) { return *(volatile BgControl *)0x0400100a; }
/* Only this one reads its register twice in the original; the named pointer gives that. */
static inline BgControl getSubBg2Control(void) {
    volatile BgControl *control = (volatile BgControl *)0x0400100c;
    return *control;
}
static inline BgControl getSubBg3Control(void) { return *(volatile BgControl *)0x0400100e; }
static inline void setSubBg0Control(ScreenSize size, ColorMode color, ScreenBase screen, CharBase chars, ExtPalette ext) {
    *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (ext << 13));
}
static inline void setSubBg1Control(ScreenSize size, ColorMode color, ScreenBase screen, CharBase chars, ExtPalette ext) {
    *(vu16 *)0x0400100a = (u16)((*(vu16 *)0x0400100a & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (ext << 13));
}
static inline void setSubBg2Control(ScreenSize size, ColorMode color, ScreenBase screen, CharBase chars) {
    *(vu16 *)0x0400100c = (u16)((*(vu16 *)0x0400100c & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2));
}
static inline void setSubBg3Control(ScreenSize size, ColorMode color, ScreenBase screen, CharBase chars) {
    *(vu16 *)0x0400100e = (u16)((*(vu16 *)0x0400100e & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2));
}

extern "C" {
extern Settings data_02104f4c;
extern TextState data_02102c90;
extern char data_ov005_021b17e0[], data_ov005_021b17e4[]; /* the ellipsis: Shift-JIS and ASCII */
void Task_InvokeLocked(void *p);
int Task_PostLocked(void *size, int align, int flags);
int Strlen(char *s);
void func_02001c98(unsigned int a, unsigned int b);
void func_02001d0c(TextState *p, int a, int b);
void func_02001d68(int language);
void func_02001e40(void *p, int *out1, int *out2);
int func_02001e54(void *p);
int func_02004fb8(TextState *a, char *text, int x, int y, int font);
void func_02004fe8(TextState *a, char *text, int buffer, int x, int y, int font);
int func_020054a4(char *text, int font);
void func_020945f4(void *p, int value, int size);
char *func_020a6afc(char *dst, volatile signed char *src);
void func_ov005_021abdb8(int list, int page, int y, int height);
void func_ov005_021abe04(void *list, int y, int key, int height);
void func_ov005_021abe5c(List *s);
}

void func_ov005_021abe5c(List *s) {
    int *keys;
    int xoff;
    int py;
    int y = 0, n = 0;
    Rect *rect;
    Sprite *sprite;
    Entry *entry;
    char *ellipsis;
    int ew;

    xoff = s->x0 & 7;
    keys = s->keys;
    rect = s->rects;
    entry = s->entries;
    sprite = s->sprites;
    ellipsis = data_02104f4c.language == 0 ? data_ov005_021b17e0 : data_ov005_021b17e4;
    ew = func_020054a4(ellipsis, 14);
    if (s->levels < 1) return;
    func_02001d0c(&data_02102c90, s->width, 32);
    func_02001d68(data_02104f4c.language);
    func_02001c98(15, 1);
    func_020945f4(rect, 0, (s->height * 8 / 16 + 2) * 12);
    if (s->icons) {
        int i;
        for (i = 0; i < s->icons * (s->height * 8 / 16 + 2); i++) {
            s->sprites[i].tile.tile = 0x3fff;
        }
    }
    func_020945f4(s->keys, 0, (s->height * 8 / 16 + 2) * 4);

    for (; entry->key != 0; entry++, y += 16) {
        if (y > s->scroll + (s->y1 - s->y0)) break;
        if (n >= s->height * 8 / 16 + 2) break;
        if (y > s->scroll - 16) {
            int tx;
            int x = 0;

            if (s->icons) {
                sprite->tile.tile = (u16)(entry->icons[0] & 0x3fff);
                sprite->tile.mode = (entry->icons[0] & 0xc000) >> 12;
                sprite->x = s->x0 + entry->x * 16;
                sprite->y = s->y0 + y - s->scroll + 1;
                sprite->unk8 = 0;
                sprite++;
                x += s->spacing;
            }
            if (s->icons > 1) {
                sprite->tile.tile = (u16)(entry->icons[1] & 0x3fff);
                sprite->tile.mode = (entry->icons[1] & 0xc000) >> 12;
                sprite->x = s->x0 + x + entry->x * 16;
                sprite->y = s->y0 + y - s->scroll + 1;
                sprite->unk8 = 0;
                sprite++;
                x += s->spacing;
            }
            tx = xoff + x + entry->x * 16;
            py = y & 0xff;
            func_020054a4(entry->text, 14);
            if (entry->y < 0) {
                int continuation = 0;
                int len = Strlen(entry->text);
                char *buf = (char *)Task_PostLocked((void *)(len + 4), 4, 0);
                char *p;
                int endx, endy;

                data_02102c90.unk22 = 1;
                func_020945f4(buf, 0, len + 4);
                func_020a6afc(buf, (signed char *)entry->text);
                endx = tx + func_020054a4(buf, 14) + 1;
                if (endx >= s->x1 - s->x0) {
                    data_02102c90.unk25 = 1;
                    data_02102c90.unk25b = 1;
                    func_02004fb8(&data_02102c90, buf, tx, py + 1, 14);
                    func_02001e40(&data_02102c90, &endx, &endy);
                    data_02102c90.unk25 = 0;
                    data_02102c90.unk25b = 0;
                    p = (char *)func_02001e54(&data_02102c90);
                    if (data_02104f4c.language == 0) {
                        *p = 0;
                        if (p - buf > 3) {
                            if (p[-2] & 0x80) {
                                func_020a6afc(p - 2, (signed char *)ellipsis);
                            } else if (p[-3] & 0x80) {
                                func_020a6afc(p - 3, (signed char *)ellipsis);
                                *(u16 *)(p - 1) = 0;
                            } else {
                                func_020a6afc(p - 2, (signed char *)ellipsis);
                            }
                        }
                    } else {
                        char saved = *p;
                        *p = 0;
                        endx += func_020054a4(buf, 14);
                        *p = saved;
                        if (endx + ew + 1 < s->width * 8) {
                            continuation = 1;
                        } else {
                            *p = 0;
                            do {
                                p--;
                                if (p[-1] & 0x80) p--;
                                *p = 0;
                            } while (tx + func_020054a4(buf, 14) + 2 + ew >= s->x1 - s->x0 && (int)p > (int)buf);
                            func_020a6afc(p, (signed char *)ellipsis);
                            p[3] = 0;
                        }
                    }
                }
                func_ov005_021abdb8((int)s, s->page, py, 16);
                func_ov005_021abe04(s, py, entry->key, 16);
                func_02004fe8(&data_02102c90, buf, s->buffers[s->page], tx, py + 1, 14);
                if (continuation == 1) {
                    int cx, cy;
                    char chars[4];
                    char *q;
                    int step;

                    func_02001e40(&data_02102c90, &cx, &cy);
                    q = (char *)func_02001e54(&data_02102c90);
                    chars[0] = *q;
                    *q = 0;
                    cx += func_020054a4(buf, 14) + 1;
                    *q = chars[0];
                    tx = cx;
                    while (tx < s->x1 - s->x0) {
                        chars[0] = *q;
                        step = (chars[0] & 0x80) ? 2 : 1;
                        if (step != 2) {
                            chars[1] = 0;
                        } else {
                            chars[1] = q[1];
                            chars[2] = 0;
                        }
                        if (tx + func_020054a4(chars, 14) + 1 >= s->x1 - s->x0 - (ew + 1)) break;
                        func_02004fe8(&data_02102c90, chars, s->buffers[s->page], tx, py + 1, 14);
                        func_02001e40(&data_02102c90, &cx, &cy);
                        q += step;
                        if (*q == 0) break;
                        tx = cx;
                    }
                    func_02004fe8(&data_02102c90, ellipsis, s->buffers[s->page], cx, py + 1, 14);
                }
                entry->y = py;
                Task_InvokeLocked(buf);
            }
            rect->key = entry->key;
            rect->x0 = s->x0;
            rect->y0 = s->y0 + y - s->scroll;
            rect->x1 = s->x1;
            rect->y1 = rect->y0 + 16;
            if (rect->y0 >= s->y0 && rect->y1 < s->y1) {
                *keys = entry->key;
                keys++;
            }
            if (rect->x0 < s->x0) rect->x0 = s->x0;
            if (rect->y0 < s->y0) rect->y0 = s->y0;
            if (rect->x1 > s->x1) rect->x1 = s->x1;
            if (rect->y1 > s->y1) rect->y1 = s->y1;
            n++;
            rect++;
        }
    }

    if (y < s->scroll + (s->y1 - s->y0)) {
        int left = s->scroll + (s->y1 - s->y0) - y;
        func_ov005_021abdb8((int)s, s->page, y, left + 1);
        func_ov005_021abe04(s, y & 0xff, 0, left + 1);
    }
    if (s->dirty == 1) {
        int delta = s->page == 0 ? -1 : 1;
        switch (s->background) {
        case 0: {
            BgControl control = getSubBg0Control();
            setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                             (CharBase)(control.charBase + delta), (ExtPalette)control.extPalette);
            break;
        }
        case 1: {
            BgControl control = getSubBg1Control();
            setSubBg1Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                             (CharBase)(control.charBase + delta), (ExtPalette)control.extPalette);
            break;
        }
        case 2: {
            BgControl control = getSubBg2Control();
            setSubBg2Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                             (CharBase)(control.charBase + delta));
            break;
        }
        case 3: {
            BgControl control = getSubBg3Control();
            setSubBg3Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                             (CharBase)(control.charBase + delta));
            break;
        }
        }
        s->page ^= 1;
    }
}
