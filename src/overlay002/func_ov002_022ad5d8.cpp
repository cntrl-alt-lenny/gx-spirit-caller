/* The duel menu's card strip and its slider.
 * The static constructor __sinit_func_ov002_022ad5d8.cpp stores the slider's vtable (022cc4ec, its
 * functions from 022cc4f4) in gOv002_Dialog, the vtable holds 022ad5d8, and
 * Ov002_DrawCardListStrip draws the slider through it. Slider, Control and Menu are our names. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

enum { HAND = 11 };             /* as in game/ov002_areas.h */

union Sprite {
    struct { u32 attr; u16 tile, pad; };
    u32 raw[2];
};
struct Pair { int x, y; };
struct CardTiles { int cards[53], tiles[53]; };

/* This base is inferred from the match, not seen in the original: only with a virtual function in
 * a base does the slider's constructor load the object before the vtable, as the original does.
 * The original has no vtable of a base in this overlay. */
struct Control {
    virtual void draw();
    int x, y;
};
struct Slider : Control {
    virtual void draw();
    int hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown, pad25[3];
    int width;
    int border, thumbSize, trackLength;
    u8 horizontal, pad39[3];
    int top, min, max, pageSize;
};
struct Menu {
    int active, mode, bits, mask, choice, selection, invalid, cancel;
    int index, count, scroll, unk2C, row, height, fade;
    int showResultScroll, cycleChoices, closing, opening, total;
    int unk50, unk54, pad58[2], cursor, sort;
    int *cards;
    int unk6c, *ids, unk74[0x61];
    Slider slider;
};

extern "C" u32 Card_GetType(int id);
extern "C" u32 Card_GetAttribute(int id);
extern "C" u32 Card_GetIcon(int id);
extern "C" int Card_IsMonster(int id);
extern "C" int NNS_G2dEntryOamManagerOam(void *manager, const void *entries, int count);
extern "C" int Ov002_GetListSelectionLimit(void);
extern "C" int Ov002_GetCardListCount(void);
extern "C" int Ov002_AcquireSmallCardTiles(CardTiles *cache, int cardId);
extern "C" int Ov002_GetDialogTop(Menu *dialog);
extern "C" Pair Ov002_GetDialogChoicePosition(Menu *dialog, int index);
extern "C" int Ov002_GetDisplayedListCardId(Menu *dialog, int index);
extern "C" int Ov002_GetDisplayedListCardFlags(Menu *dialog, int index);
extern "C" int Ov002_GetDisplayedListCardArea(Menu *dialog, int index);
extern "C" int Ov002_GetDisplayedListSelectionOrder(Menu *dialog, int index);
extern "C" void Ov002_LoadCardListSprites(Menu *menu);

extern "C" int gSharedState[]; /* [14] counts frames */
extern "C" u8 gOv002_BoardOamManager[];
extern "C" CardTiles gOv002_SmallCardCache;

/* Up to the next symbol, gOv002_DuelBanner. Nothing in the original clears the menu in one go,
 * so that its last word (slider.pageSize) belongs to it is an assumption. */
Menu gOv002_Dialog;

static inline void setPosition(Sprite *s, int x, int y) {
    s->attr = (s->attr & 0xfe00ff00) | (y & 255) | ((u32)(x & 511) << 16);
}
static inline void setTile(Sprite *s, int offset) { s->tile = (s->tile & ~0x3ff) | (offset / 128); }
static inline void setAttr(Sprite *s, int x, int y, u32 attr) {
    s->attr = attr | (y & 255) | ((u32)(x & 511) << 16);
}
static inline void setSprite(Sprite *s, int x, int y, u32 attr, int palette, int offset) {
    s->attr = attr | (y & 255) | ((u32)(x & 511) << 16);
    s->tile = palette | (offset / 128);
}
static inline void drawSprite(Sprite *s) { NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, s, 1); }

/* Draw the knob and the two arrows. */
void Slider::draw() {
    Sprite s;
    int moved, knob;
    if (!shown) {
        return;
    }
    s.attr = 0x80006400;
    s.tile = 0x5000;
    if (dragPart == 3) {
        moved = thumbOffset;
    } else {
        moved = ((trackLength - thumbSize) * (top - min) + (max - min) / 2) / (max - min);
    }
    knob = x + border;
    knob += moved;
    setPosition(&s, knob, y + 3);
    setTile(&s, 0x11200 + ((grabOffset != -1) << 9));
    drawSprite(&s);
    setPosition(&s, x, y + 3);
    setTile(&s, 0x11600 + ((pressed == -1) << 9));
    drawSprite(&s);
    setPosition(&s, x + border + trackLength, y + 3);
    setTile(&s, 0x11a00 + ((pressed == 1) << 9));
    drawSprite(&s);
}

/* Draw the sort buttons, the visible cards with their marks, and the slider. */
extern "C" void Ov002_DrawCardListStrip(Menu *menu) {
    int c[6], icons[6];
    Sprite s;
    int i, row;
    int selected, count, a;
    if (menu->fade < 8) {
        return;
    }
    if (menu->opening) {
        Ov002_LoadCardListSprites(menu);
    }
    s.attr = 0x40002400;
    s.tile = 0x1000;
    for (i = 0, row = 0; i < 7; i++) {
        setPosition(&s, row + 60, Ov002_GetDialogTop(menu) + 24);
        setTile(&s, 0xc380 + i * 256);
        drawSprite(&s);
        row += 24;
    }
    s.attr = 0x80006400;
    s.tile = 0x3183;
    selected = -1;
    if (menu->cursor >= 2) {
        selected = menu->cursor - 2;
        if (gSharedState[14] & 4) {
            setPosition(&s, selected * 24 + 32, Ov002_GetDialogTop(menu) + 24);
            drawSprite(&s);
        }
    }
    if (selected != menu->sort) {
        setPosition(&s, menu->sort * 24 + 32, Ov002_GetDialogTop(menu) + 24);
        drawSprite(&s);
    }
    s.attr = 0x80002400;
    s.tile = 0;
    count = Ov002_GetCardListCount() > 6 ? 6 : Ov002_GetCardListCount();
    for (a = 0; a < count; a++) {
        Pair pos = Ov002_GetDialogChoicePosition(menu,a);
        int index, y, id, flags, special, area;
        index = menu->scroll + a;
        y = pos.y + Ov002_GetDialogTop(menu);
        id = Ov002_GetDisplayedListCardId(menu,index);
        flags = Ov002_GetDisplayedListCardFlags(menu,index);
        special = (flags & 0x8000) != 0;
        area = Ov002_GetDisplayedListCardArea(menu,index);
        /* selection order, digit by digit from the right */
        if ((Ov002_GetListSelectionLimit() > 1 || menu->mode == -72) &&
                Ov002_GetDisplayedListSelectionOrder(menu,index)) {
            Sprite n;
            int x = pos.x + 2;
            int value = Ov002_GetDisplayedListSelectionOrder(menu,index) % 100;
            int ny = y + 5;
            setSprite(&n, pos.x + 2, ny, 0x400, 0x5000, 0x3600 + ((value % 10) << 7));
            drawSprite(&n);
            while (value >= 10) {
                value /= 10;
                x -= 4;
                setPosition(&n, x, ny);
                setTile(&n, 0x3600 + ((value % 10) << 7));
                drawSprite(&n);
            }
            setAttr(&n, pos.x - 16, y - 16, 0x80000400);
            n.tile = 0x3000 | ((0xda80 + (((gSharedState[14] & 16) > 0) << 9)) / 128);
            drawSprite(&n);
        }
        /* the frame round the chosen card, its two colours pulsing */
        if (index == menu->index && menu->invalid == 0) {
            int j, fade;
            Sprite h;
            setAttr(&h, pos.x - 16, y - 16, 0x80000400);
            h.tile = 0xb000;
            drawSprite(&h);
            if (special) {
                c[0] = 31; c[1] = 24; c[2] = 28;
                c[3] = 31; c[4] = 3; c[5] = 18;
            } else {
                c[0] = 0; c[1] = 31; c[2] = 30;
                c[3] = 0; c[4] = 14; c[5] = 31;
            }
            if (menu->cursor == 0) {
                int delta = (gSharedState[14] & 31) - 8;
                fade = (delta < 0 ? -delta : delta) << 5;
                if (fade >= 256) {
                    fade = 256;
                }
                for (j = 0; j < 6; j++) {
                    c[j] = 31 + (((c[j] - 31) * fade) >> 8);
                }
            }
            *(u16 *)0x0500077e = c[0] | (c[1] << 5) | (c[2] << 10);
            *(u16 *)0x0500077c = c[3] | (c[4] << 5) | (c[5] << 10);
        }
        setPosition(&s, pos.x - 16, y - 16);
        s.tile = (s.tile & ~0x3ff) | ((u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, id) >>
                7);
        drawSprite(&s);
        /* the property the list is sorted by */
        {
            int by = y + 15;
            Sprite b;
            switch (menu->sort) {
            case 0: case 1: case 5:
                b.attr = 0x80006400 | (by & 255) | ((u32)((pos.x - 16) & 511) << 16);
                b.tile = 0x6000 | ((0xde80 + a * 512) / 128);
                drawSprite(&b);
                break;
            case 2: case 3: case 4:
                if (Card_IsMonster(id)) {
                    b.attr = 0x80006400 | (by & 255) | ((u32)((pos.x - 16) & 511) << 16);
                    b.tile = 0x1000 | ((0xde80 + a * 512) / 128);
                    drawSprite(&b);
                }
                break;
            case 6: case 7:
                setSprite(&b, pos.x - 8, by, 0x40002400, 0x1000, 0);
                if (menu->sort == 6) {
                    if (Card_GetAttribute(id)) {
                        int tile = (((int)(Card_GetAttribute(id) - 1) << 8) + 0xea80) / 128;
                        b.tile = (b.tile & ~0x3ff) | tile;
                        drawSprite(&b);
                    }
                } else if (Card_IsMonster(id)) {
                    int tile = (((int)(Card_GetType(id) - 1) << 8) + 0xf380) / 128;
                    b.tile = (b.tile & ~0x3ff) | tile;
                    drawSprite(&b);
                } else if (Card_GetIcon(id)) {
                    int tile = (((int)(Card_GetIcon(id) - 1) << 8) + 0x10880) / 128;
                    b.tile = (b.tile & ~0x3ff) | tile;
                    drawSprite(&b);
                }
                break;
            }
        }
        /* its marks: the first one stays, the others take turns */
        {
            int by = y - 30, n, j;
            Sprite b;
            b.attr = 0x40002400;
            b.tile = 0x1000;
            if (flags & 63) {
                n = 0;
                if (flags & 1) {
                    icons[n++] = 0xd380;
                } else {
                    icons[n++] = ((area - HAND) << 8) + 0xce80;
                }
                if (flags & 0x80) {
                    icons[n++] = 0xd480;
                }
                if (flags & 0x40) {
                    icons[n++] = 0xd580;
                }
                if (flags & 0x300) {
                    icons[n++] = 0xd680;
                }
                if (flags & 0x400) {
                    icons[n++] = 0xd780;
                }
                if (flags & 0x800) {
                    icons[n++] = 0xd880;
                }
                if (flags & 0x1000) {
                    icons[n++] = 0xd980;
                }
                if (n > 2) {
                    int pick = (gSharedState[14] >> 5) % (n - 1);
                    icons[1] = icons[pick + 1];
                    n = 2;
                }
                for (j = 0; j < n; j++) {
                    int x = pos.x - (n << 3) + j * 15;
                    setPosition(&b, x + 1, by);
                    setTile(&b, icons[j]);
                    drawSprite(&b);
                }
            }
            b.attr = (b.attr & 0x3fff3fff) | 0x80004000;
            setPosition(&b, pos.x - 16, by);
            setTile(&b, 0xca80 + (special << 9));
            drawSprite(&b);
        }
    }
    menu->slider.draw();
}
