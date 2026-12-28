/* Ov008_InitCopiesPage..Ov008_UpdateCopiesPage: the card list page.
 *
 * One file because the page state is defined here, with an initialiser: mwcc
 * 2.0 then reads its fields through .bss+0 and forms its address through the
 * symbol, which is where the two pool words for one address come from. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[4]; u16 page:8, cursor:8; u16 count:8, selected:8; u16 delta; char pada[2]; u32 bits[2]; int flags; u32 total; } State;
typedef struct { char pad[4]; u16 f4:8, f5:8; u16 index:8, other:8; } Selection;
typedef struct { char pad[0x55c]; int cancel, confirm; char pad2[0xd0]; int flags, changed; } Context;
typedef struct { u16 count; char pad[50]; } Entry;
typedef struct { int value; char pad[0x30]; } EntryBits;
typedef struct { char pad[0x58]; u16 repeat; } Input;
typedef struct { char pad[0xa60]; u32 limit; } Global;
typedef struct { char pad[0x54]; u16 pressed, repeat; } Keys;
typedef struct { int f0; int f4; short next; short f0a; } Node;

State gOv008_CopiesPage = {0};
extern Selection gOv008_PackList;
extern Context gOv008_Shop;
extern Entry data_ov008_021b267c[];
extern EntryBits data_ov008_021b2680[], data_ov008_021b2684[];
extern Input data_ov008_021b2b60;
extern Global gSave;
extern Keys gKeys;

extern Node *SpriteList_Add(int which, int slot_i);
extern void Touch_GetPoint(int *, int *);
extern u32 Touch_IsPressed(void);
extern u32 Touch_IsReleased(void);
extern u32 Touch_IsHeld(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int, int, int, int);
extern void MIi_CpuCopy16(int unused0, int unused1, int unused2);
extern void MIi_CpuClearFast(int value, void *dest, int size);
extern int Ov008_IsTouched(int, int, int, int);
extern void Ov008_AddSprites(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
extern void Ov008_DrawPackCursor(int, int);
extern void Ov008_DrawFrame(void);
extern void Ov008_GetTouchedScroll(int x, int *out, int a2);
extern void Ov008_DrawScrollBar(int a0, int a1, int a2);
extern void Ov008_UpdateInfoForPack(void);
extern void Ov008_UpdateTotalPrice(void);
extern int Ov008_HasMorePackText(void);

void Ov008_InitCopiesPage(int keep)
{
    u32 total = gOv008_CopiesPage.total;
    int index;
    u16 count;

    MIi_CpuClearFast(0, &gOv008_CopiesPage, sizeof(State));
    if (keep != 0) return;
    index = gOv008_PackList.index;
    count = data_ov008_021b267c[index].count;
    gOv008_CopiesPage.count = count / 5;
    if (count % 5 != 0) gOv008_CopiesPage.count++;
    gOv008_CopiesPage.selected = count;
    gOv008_CopiesPage.bits[0] = data_ov008_021b2680[index].value;
    gOv008_CopiesPage.bits[1] = data_ov008_021b2684[index].value;
    gOv008_CopiesPage.total = total;
}

void Ov008_ScrollCopiesPage(int x) { int v = gOv008_CopiesPage.page; Ov008_GetTouchedScroll(x, &v, gOv008_CopiesPage.count - 2);if (v != gOv008_CopiesPage.page) { if (gOv008_CopiesPage.page < v) gOv008_CopiesPage.delta = 4; else gOv008_CopiesPage.delta = -4;gOv008_CopiesPage.page = v; } }

void Ov008_TouchCopiesPage(void) {
    int x, y, i, rows, spacing, n, old, left, top; unsigned short index;
    Touch_GetPoint(&x, &y);
    if (Ov008_IsTouched(2, 0xa4, 0x2c, 0xbe)) {
        if (Touch_IsPressed()) gOv008_Shop.confirm = 1;
        gOv008_Shop.flags |= 2;
    } else gOv008_Shop.confirm = 0;
    if (Ov008_IsTouched(0xe3, 0xa4, 0xfd, 0xbe)) {
        if (Touch_IsPressed()) gOv008_Shop.cancel = 1;
        gOv008_Shop.flags |= 1;
    } else gOv008_Shop.cancel = 0;
    if (gOv008_CopiesPage.count > 2) {
        if (Ov008_IsTouched(0xdc, 0x19, 0xf4, 0x2e)) {
            gOv008_Shop.flags |= 0x40;
            gOv008_CopiesPage.flags = gOv008_Shop.flags;
            if (data_ov008_021b2b60.repeat == 0) {
                if (gOv008_CopiesPage.page != 0) {
                    gOv008_CopiesPage.page = (unsigned short)(gOv008_CopiesPage.page + 0xffff);
                    gOv008_CopiesPage.delta = 0xfffc;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (Ov008_IsTouched(0xc, 0xc, 0xd4, 0x14)) {
            if (data_ov008_021b2b60.repeat == 0) {
                if (gOv008_CopiesPage.page != 0) {
                    gOv008_CopiesPage.page = (unsigned short)(gOv008_CopiesPage.page + 0xffff);
                    gOv008_CopiesPage.delta = 0xfffc;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (Ov008_IsTouched(0xdc, 0x85, 0xf4, 0x9a)) {
            gOv008_Shop.flags |= 0x80;
            gOv008_CopiesPage.flags = gOv008_Shop.flags;
            if (data_ov008_021b2b60.repeat == 0) {
                if (gOv008_CopiesPage.count - 2 > gOv008_CopiesPage.page) {
                    gOv008_CopiesPage.page = (unsigned short)(gOv008_CopiesPage.page + 1);
                    gOv008_CopiesPage.delta = 4;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (Ov008_IsTouched(0xc, 0x9c, 0xd4, 0xa4)) {
            if (data_ov008_021b2b60.repeat == 0) {
                if (gOv008_CopiesPage.count - 2 > gOv008_CopiesPage.page) {
                    gOv008_CopiesPage.page = (unsigned short)(gOv008_CopiesPage.page + 1);
                    gOv008_CopiesPage.delta = 4;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (Ov008_IsTouched(0xdc, 0x2e, 0xf4, 0x85)) {
            Ov008_ScrollCopiesPage(y);
            gOv008_Shop.flags |= 0x100;
            gOv008_CopiesPage.flags = gOv008_Shop.flags;
        }
    }
    n = data_ov008_021b267c[gOv008_PackList.index].count;
    rows = n > 5 ? 0x16 : 0x38;
    n -= gOv008_CopiesPage.page * 5;
    if (n > 10) n = 10;
    if (data_ov008_021b267c[gOv008_PackList.index].count > 10)
        spacing = 0xc8 / ((n > 5 ? 5 : n) * 2);
    else spacing = 0xe8 / ((n > 5 ? 5 : n) * 2);
    for (i = 0; i < n; i++) {
        left = spacing * (i % 5 * 2 + 1) - 4; top = rows + i / 5 * 0x46;
        if (Ov008_IsTouched(left, top, left + 0x20, top + 0x40)) {
            old = gOv008_CopiesPage.cursor;
            gOv008_CopiesPage.cursor = (unsigned short)i;
            if (Touch_IsPressed()) {
                gOv008_CopiesPage.selected = (unsigned short)(gOv008_CopiesPage.page * 5 + gOv008_CopiesPage.cursor);
                index = gOv008_CopiesPage.selected;
                if (gOv008_CopiesPage.bits[index / 32] & (1 << (index % 32))) {
                    gOv008_CopiesPage.bits[index / 32] &= ~(1 << (index % 32));
                    Ov008_UpdateTotalPrice();
                    Sound_PlayEffect(0x43, -1, 0, 1);
                } else {
                    gOv008_CopiesPage.bits[index / 32] |= 1 << (index % 32);
                    Ov008_UpdateTotalPrice();
                    if (gOv008_Shop.changed == 0) gOv008_Shop.changed++;
                    Sound_PlayEffect(0x3a, -1, 0, 1);
                }
            } else if (old != gOv008_CopiesPage.cursor) Sound_PlayEffect(0x38, -1, 0, 1);
            break;
        }
    }
    if (Ov008_IsTouched(0x2e, 0xa4, 0x48, 0xbe)) {
        gOv008_Shop.flags |= 4;
        if (Touch_IsPressed()) {
            n = data_ov008_021b267c[gOv008_PackList.index].count;
            for (i = 0; i < n; i++) gOv008_CopiesPage.bits[i / 32] |= 1 << (i % 32);
            Ov008_UpdateTotalPrice();
            if (gOv008_Shop.changed == 0) gOv008_Shop.changed++;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
    }
    if (Ov008_IsTouched(0x4a, 0xa4, 0x64, 0xbe)) {
        gOv008_Shop.flags |= 8;
        if (Touch_IsPressed()) {
            n = data_ov008_021b267c[gOv008_PackList.index].count;
            for (i = 0; i < n; i++) gOv008_CopiesPage.bits[i / 32] &= ~(1 << (i % 32));
            Ov008_UpdateTotalPrice();
            Sound_PlayEffect(0x43, -1, 0, 1);
        }
    }
    if (Ov008_HasMorePackText() && Ov008_IsTouched(0xe3, 0, 0x100, 0x14)) gOv008_Shop.flags |= 0x400;
}

void Ov008_DrawCopies(int a) {
    int n = data_ov008_021b267c[gOv008_PackList.index].count;
    int i, count = n, offset = 0, tile, x, y, index, spacing, ybase, page;
    page = gOv008_CopiesPage.page;
    ybase = n > 5 ? 23 : 56;
    tile = gOv008_PackList.f4 % 8 + gOv008_PackList.f5;
    struct { unsigned int attr; unsigned short tile; unsigned short pad; } obj;
    if (a != 0) {
        if (a > 0) { offset = (4-a)*18; page--; }
        else offset = a * -18;
        index = page * 5;
        count -= index;
        if (count > 15) count = 15;
        if (gOv008_CopiesPage.cursor > count - 6) gOv008_CopiesPage.cursor = (unsigned short)(count-6);
    } else {
        index = page * 5;
        count -= index;
        if (count > 10) count = 10;
        if (gOv008_CopiesPage.cursor > count - 1) gOv008_CopiesPage.cursor = (unsigned short)(count-1);
    }
    if ((unsigned int)n > 10) spacing = 200 / ((count > 5 ? 5 : count)*2);
    else spacing = 232 / ((count > 5 ? 5 : count)*2);
    if (tile > 7) tile -= 8;
    for (i=0; i<count; i++) {
        obj.tile = (unsigned short)((tile*16 + 659) | 0xc00);
        x = spacing * ((i%5)*2+1)-4;
        y = (i/5)*70+ybase;
        obj.attr = ((y-offset)&255) | 0xc000a000 | ((x & 0x1ff) << 16);
        MIi_CpuCopy16((int)&obj, (int)SpriteList_Add(2,0), 8);
        if (i == gOv008_CopiesPage.cursor && a == 0) Ov008_DrawPackCursor(x-2,y-2);
        if (gOv008_CopiesPage.bits[index/32] & (1 << (index%32))) Ov008_AddSprites(x+4,y+16-offset,0,0,28,2,1024,3);
        index++;
    }
}

void Ov008_DrawCopiesPage(void) {
    Ov008_DrawCopies((signed char)gOv008_CopiesPage.delta);
    if (gOv008_CopiesPage.delta != 0) {
        gOv008_Shop.flags = gOv008_CopiesPage.flags;
        if ((signed char)gOv008_CopiesPage.delta > 0)
            gOv008_CopiesPage.delta--;
        else if ((signed char)gOv008_CopiesPage.delta < 0)
            gOv008_CopiesPage.delta++;
    }
    if (gOv008_CopiesPage.count > 2)
        Ov008_DrawScrollBar(gOv008_CopiesPage.page, gOv008_CopiesPage.count - 2, 1);
    Ov008_DrawFrame();
}

int Ov008_UpdateCopiesPage(void) {
    if (gOv008_CopiesPage.delta == 0) {
        if (Touch_IsReleased()) {
            if (gOv008_Shop.cancel) {
                data_ov008_021b2680[gOv008_PackList.index].value = gOv008_CopiesPage.bits[0];
                data_ov008_021b2684[gOv008_PackList.index].value = gOv008_CopiesPage.bits[1];
                Sound_PlayEffect(0x42,-1,0,1); return 4;
            } else if (gOv008_Shop.confirm) {
                if (gOv008_CopiesPage.total > gSave.limit) { Sound_PlayEffect(0x43,-1,0,1); return 6; } else if ((int)gOv008_CopiesPage.total > 0 && gOv008_CopiesPage.total <= gSave.limit) {
                    data_ov008_021b2680[gOv008_PackList.index].value = gOv008_CopiesPage.bits[0];
                    data_ov008_021b2684[gOv008_PackList.index].value = gOv008_CopiesPage.bits[1];
                    Sound_PlayEffect(0x3a,-1,0,1); return 5;
                }
            }
        } else if (Touch_IsHeld()) { Ov008_TouchCopiesPage(); }
        else {
            gOv008_CopiesPage.flags = 0;

            if (gKeys.pressed & 1) {
                int i = gOv008_CopiesPage.page * 5 + gOv008_CopiesPage.cursor;
                if (gOv008_CopiesPage.bits[i / 32] & (1u << (i % 32))) {
                    gOv008_CopiesPage.bits[i / 32] &= ~(1u << (i % 32));
                    Ov008_UpdateTotalPrice(); Sound_PlayEffect(0x43,-1,0,1);
                } else {
                    gOv008_CopiesPage.bits[i / 32] |= 1u << (i % 32);
                    Ov008_UpdateTotalPrice();
                    if (!gOv008_Shop.changed) gOv008_Shop.changed++;
                    Sound_PlayEffect(0x3a,-1,0,1);
                }
            } else if (gKeys.repeat & 0x20) {
                if (gOv008_CopiesPage.cursor < 5) {
                    if (gOv008_CopiesPage.cursor == 0) gOv008_CopiesPage.cursor = 4;
                    else gOv008_CopiesPage.cursor--;
                    Sound_PlayEffect(0x38,-1,0,1);
                } else {
                    if (gOv008_CopiesPage.cursor == 5) gOv008_CopiesPage.cursor = 9;
                    else gOv008_CopiesPage.cursor--;
                    Sound_PlayEffect(0x38,-1,0,1);
                }
            } else if (gKeys.repeat & 0x10) {
                if (gOv008_CopiesPage.cursor < 5) { gOv008_CopiesPage.cursor = (gOv008_CopiesPage.cursor + 1) % 5; Sound_PlayEffect(0x38,-1,0,1); }
                else { gOv008_CopiesPage.cursor = (gOv008_CopiesPage.cursor + 1) % 5 + 5; Sound_PlayEffect(0x38,-1,0,1); }
            } else if (gKeys.repeat & 0x40) {
                if (gOv008_CopiesPage.cursor >= 5) { gOv008_CopiesPage.cursor -= 5; Sound_PlayEffect(0x38,-1,0,1); }
                else if (gOv008_CopiesPage.page) { gOv008_CopiesPage.page--; Sound_PlayEffect(0x38,-1,0,1); gOv008_CopiesPage.delta = 0xfffc; }
            } else if (gKeys.repeat & 0x80) {
                if (gOv008_CopiesPage.cursor < 5) { gOv008_CopiesPage.cursor += 5; Sound_PlayEffect(0x38,-1,0,1); }
                else if (gOv008_CopiesPage.count - 2 > gOv008_CopiesPage.page) { gOv008_CopiesPage.page++; gOv008_CopiesPage.delta = 4; Sound_PlayEffect(0x38,-1,0,1); }
            } else if (gKeys.pressed & 2) {
                data_ov008_021b2680[gOv008_PackList.index].value = gOv008_CopiesPage.bits[0];
                data_ov008_021b2684[gOv008_PackList.index].value = gOv008_CopiesPage.bits[1];
                Sound_PlayEffect(0x42,-1,0,1); return 4;
            } else if (gKeys.pressed & 0x200) {
                int i;
                int n = data_ov008_021b267c[gOv008_PackList.index].count;
                for (i = 0; i < n; i++) gOv008_CopiesPage.bits[i / 32] |= 1u << (i%32);
                Ov008_UpdateTotalPrice();
                if (!gOv008_Shop.changed) gOv008_Shop.changed++;
                Sound_PlayEffect(0x3a,-1,0,1);
            } else if (gKeys.pressed & 0x100) {
                int i;
                int n = data_ov008_021b267c[gOv008_PackList.index].count;
                for (i = 0; i < n; i++) gOv008_CopiesPage.bits[i / 32] &= ~(1u << (i%32));
                Ov008_UpdateTotalPrice(); Sound_PlayEffect(0x43,-1,0,1);
            } else if (gKeys.pressed & 0x400) {
                if (gOv008_CopiesPage.total > gSave.limit) { Sound_PlayEffect(0x43,-1,0,1); return 6; } else if ((int)gOv008_CopiesPage.total > 0 && gOv008_CopiesPage.total <= gSave.limit) {
                    data_ov008_021b2680[gOv008_PackList.index].value = gOv008_CopiesPage.bits[0];
                    data_ov008_021b2684[gOv008_PackList.index].value = gOv008_CopiesPage.bits[1];
                    Sound_PlayEffect(0x3a,-1,0,1); return 5;
                }
            }
        }
    }
    Ov008_UpdateInfoForPack(); return 0;
}
