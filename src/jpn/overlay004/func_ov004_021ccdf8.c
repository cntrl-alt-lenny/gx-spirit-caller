/* func_ov004_021ccdf8: draw one row of the first list: its picture, its two lines of text and its button.
 * The texts and the picture are made again only when the entry is not the one already on screen. */
#include "../game/ov004_core.h"
#include <nitro/os_format.h>
#include <runtime/string.h>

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
extern struct { u32 unk0; u32 language : 3; u32 unk4 : 29; } data_02104e6c;
extern char data_ov004_02209a10[], data_ov004_02209a2c[], data_ov004_02209a48[], data_ov004_02209a68[], data_ov004_02209a88[];
extern void func_02001d48(int language);
extern Node *func_02005d90(int which, int slot);
extern int func_02006af4(void *path);
extern void *func_02006bf0(void *path, int align, int flags);
extern void Task_Invoke(void *task);
extern int func_0201d428(Picture *picture);
extern int func_0201e564(Picture *picture);
extern void func_ov004_021c9fc4(Ov004SpriteSheet *sheet, int a, int x, int y, int priority, int index);
extern void func_ov004_021cb488(int x, int y, int w, int h);
extern void func_ov004_021cb55c(int index, char *text, int width);
extern void func_ov004_021cb698(int x, int y, int tile, int pal, int width);
extern void func_ov004_021cb754(int a, int b);
extern void func_ov004_021cb860(int index);

void func_ov004_021ccdf8(int index) {
    int row = index % 5;
    Ov004Scene *s = &data_ov004_0220b2a0;
    Ov004ListEntry *entry = &s->list[row];
    u32 kind = entry->kind;
    char path[32];
    Picture picture;
    Sprite sprite;
    int y, top, icon;
    void *file;
    if (kind) {
        if (memcmp((u8 *)&s->drawn[row], (u8 *)entry, 32) != 0) {
            if (kind >= 4000) {
                func_02001d48(entry->lang);
                func_ov004_021cb55c(row + 1, (char *)entry->name.chars, 128);
                s->showAlias[row] = 0;
            } else if (kind == 1) {
                func_02001d48(entry->word.s.lang);
                func_ov004_021cb55c(row + 1, (char *)entry->word.s.text, 128);
                s->showAlias[row] = 1;
            } else if (kind == 3) {
                if (s->showAlias[row]) {
                    func_02001d48(entry->word.s.lang);
                    func_ov004_021cb55c(row + 1, (char *)entry->word.s.text, 128);
                } else {
                    func_02001d48(entry->lang);
                    func_ov004_021cb55c(row + 1, (char *)entry->name.chars, 128);
                    s->showAlias[row] = 0;
                }
            } else {
                func_02001d48(entry->lang);
                func_ov004_021cb55c(row + 1, (char *)entry->name.chars, 128);
                s->showAlias[row] = 0;
            }
            icon = 1;
            if (entry->kind == 5) icon = 0;
            if (s->showAlias[row]) icon = 2;
            if (entry->kind >= 4000) icon = 3;
            func_ov004_021cb754(index, icon + 4);
            if (s->showAlias[row]) {
                if (entry->word.s.lang == 0) OS_SPrintf(path, data_ov004_02209a10);
                else OS_SPrintf(path, data_ov004_02209a2c);
            } else if (entry->kind >= 4000) {
                OS_SPrintf(path, data_ov004_02209a48);
            } else {
                OS_SPrintf(path, data_ov004_02209a68, (((entry->word.packed & 0x3e0) >> 5) - 1) * 10 + (entry->word.packed & 31));
                if (func_02006af4(path) == 0) OS_SPrintf(path, data_ov004_02209a88);
            }
            file = func_02006bf0(path, 4, 0);
            func_0201d428(&picture);
            picture.resource = file;
            picture.kind = 9;
            picture.offset = (row << 12) + 0x3080;
            picture.enabled = 1;
            picture.size = -1;
            func_0201e564(&picture);
            Task_Invoke(file);
        }
        func_02001d48(data_02104e6c.language);
        top = index * 48;
        y = top + 36;
        sprite.attr = ((y - s->scroll) & 255) | 0xc0002000 | ((u32)((s->slide + 9) & 511) << 16);
        sprite.tile = (((row << 12) + 0x3080) / 128) | 0x2800;
        *(Sprite *)func_02005d90(2, 0) = sprite;
        func_ov004_021cb698(s->slide + 64, y - s->scroll, row + 1, 2, 128);
        icon = 26 + (entry->kind >= 4000) + ((entry->kind == 1) << 1);
        if (s->showAlias[row]) icon = 28;
        func_ov004_021c9fc4(&s->sprites, 2, s->slide + 196, top + 45 - s->scroll, 2, icon);
        y = top + 59;
        func_ov004_021cb698(s->slide + 64, y - s->scroll, 6 + (entry->kind >= 4000) + ((entry->kind == 5) << 1), 3, 128);
        if (s->slide == 512) icon = 21;
        else icon = (index == s->unka8) + 12;
        y = top + 53;
        func_ov004_021c9fc4(&s->sprites, 2, s->slide + 61, y - s->scroll, 3, icon);
        if (s->slide == 0 && s->busy == 0 && index == s->selection)
            func_ov004_021cb488(s->slide + 61, y - s->scroll, 133, 24);
        s->drawn[row].kind = entry->kind;
        s->drawn[row].word = entry->word;
        s->drawn[row].lang = entry->lang;
        s->drawn[row].name = entry->name;
    } else {
        if (s->drawn[row].kind == 0) return;
        s->drawn[row].kind = 0;
        func_ov004_021cb860(index);
    }
}
