/* func_ov004_021cced8: draw one row of the first list: its picture, its two lines of text and its button.
 * The texts and the picture are made again only when the entry is not the one already on screen.
 * C++: the entry is copied member by member at the end, which is how C++ copies a structure like this. */
#include "game/ov004_core.h"

extern "C" {
typedef struct { int unk0, unk4; short next, unka; } Node;
typedef struct {
    void *resource;
    int unk4;
    void *dest;
    int offset;
    short size, unk12;
    u16 kind : 4, enabled : 1, unk14 : 11;
    char unk16[18];
} Picture;
/* A union, like the SDK's type for a sprite's attributes: it is copied as whole words. */
typedef union { struct { u32 attr; u16 tile, unused; }; u32 raw[2]; } Sprite;
extern struct { u32 unk0; u32 language : 3; u32 unk4 : 29; } data_02104f4c;
extern char data_ov004_02209c70[], data_ov004_02209c8c[], data_ov004_02209ca8[], data_ov004_02209cc8[], data_ov004_02209ce8[];
extern void func_02001d68(int language);
extern Node *func_02005dac(int which, int slot);
extern int func_02006b10(void *path);
extern void *func_02006c0c(void *path, int align, int flags);
extern void Task_Invoke(void *task);
extern int func_0201d47c(Picture *picture);
extern int func_0201e5b8(Picture *picture);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern int func_020a7440(u8 *a, u8 *b, int count);
extern void func_ov004_021ca0a4(Ov004SpriteSheet *sheet, int a, int x, int y, int priority, int index);
extern void func_ov004_021cb568(int x, int y, int w, int h);
extern void func_ov004_021cb63c(int index, int text, int width);
extern void func_ov004_021cb778(int x, int y, int tile, int pal, int width);
extern void func_ov004_021cb834(int a, int b);
extern void func_ov004_021cb940(int index);
void func_ov004_021cced8(int index);
}

void func_ov004_021cced8(int index) {
    int row = index % 5;
    Ov004Scene *s = &data_ov004_0220b500;
    Ov004ListEntry *entry = &s->list[row];
    u32 kind = entry->kind;
    char path[32];
    Picture picture;
    Sprite sprite;
    int y, top, icon;
    void *file;
    if (kind) {
        if (func_020a7440((u8 *)&s->drawn[row], (u8 *)entry, 32) != 0) {
            if (kind >= 4000) {
                func_02001d68(entry->lang);
                func_ov004_021cb63c(row + 1, (int)entry->name.chars, 128);
                s->showAlias[row] = 0;
            } else if (kind == 1) {
                func_02001d68(entry->word.s.lang);
                func_ov004_021cb63c(row + 1, (int)entry->word.s.text, 128);
                s->showAlias[row] = 1;
            } else if (kind == 3) {
                if (s->showAlias[row]) {
                    func_02001d68(entry->word.s.lang);
                    func_ov004_021cb63c(row + 1, (int)entry->word.s.text, 128);
                } else {
                    func_02001d68(entry->lang);
                    func_ov004_021cb63c(row + 1, (int)entry->name.chars, 128);
                    s->showAlias[row] = 0;
                }
            } else {
                func_02001d68(entry->lang);
                func_ov004_021cb63c(row + 1, (int)entry->name.chars, 128);
                s->showAlias[row] = 0;
            }
            icon = 1;
            if (entry->kind == 5) icon = 0;
            if (s->showAlias[row]) icon = 2;
            if (entry->kind >= 4000) icon = 3;
            func_ov004_021cb834(index, icon + 4);
            if (s->showAlias[row]) {
                if (entry->word.s.lang == 0) OS_SPrintf(path, data_ov004_02209c70);
                else OS_SPrintf(path, data_ov004_02209c8c);
            } else if (entry->kind >= 4000) {
                OS_SPrintf(path, data_ov004_02209ca8);
            } else {
                OS_SPrintf(path, data_ov004_02209cc8, (((entry->word.packed & 0x3e0) >> 5) - 1) * 10 + (entry->word.packed & 31));
                if (func_02006b10(path) == 0) OS_SPrintf(path, data_ov004_02209ce8);
            }
            file = func_02006c0c(path, 4, 0);
            func_0201d47c(&picture);
            picture.resource = file;
            picture.kind = 9;
            picture.offset = (row << 12) + 0x3080;
            picture.enabled = 1;
            picture.size = -1;
            func_0201e5b8(&picture);
            Task_Invoke(file);
        }
        func_02001d68(data_02104f4c.language);
        top = index * 48;
        y = top + 36;
        sprite.attr = ((y - s->scroll) & 255) | 0xc0002000 | ((u32)((s->slide + 9) & 511) << 16);
        sprite.tile = (((row << 12) + 0x3080) / 128) | 0x2800;
        *(Sprite *)func_02005dac(2, 0) = sprite;
        func_ov004_021cb778(s->slide + 64, y - s->scroll, row + 1, 2, 128);
        icon = 26 + (entry->kind >= 4000) + ((entry->kind == 1) << 1);
        if (s->showAlias[row]) icon = 28;
        func_ov004_021ca0a4(&s->sprites, 2, s->slide + 196, top + 45 - s->scroll, 2, icon);
        y = top + 59;
        func_ov004_021cb778(s->slide + 64, y - s->scroll, 6 + (entry->kind >= 4000) + ((entry->kind == 5) << 1), 3, 128);
        if (s->slide == 512) icon = 21;
        else icon = (index == s->unka8) + 12;
        y = top + 53;
        func_ov004_021ca0a4(&s->sprites, 2, s->slide + 61, y - s->scroll, 3, icon);
        if (s->slide == 0 && s->busy == 0 && index == s->selection)
            func_ov004_021cb568(s->slide + 61, y - s->scroll, 133, 24);
        s->drawn[row] = *entry;
    } else {
        if (s->drawn[row].kind == 0) return;
        s->drawn[row].kind = 0;
        func_ov004_021cb940(index);
    }
}
