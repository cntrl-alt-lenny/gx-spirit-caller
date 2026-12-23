/* The mail screen: the list of mails, the text of the chosen one, and the fades between them.
 * C++ like the original: 021b5b40 constructs data_ov015_021b5e44 and registers its destructor. */
#include <runtime/sinit.h>
#include <nitro/fs.h>
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>
#include <nitro/std.h>
#include <runtime/string_size.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

struct DestructorRecord { void *next; void (*destructor)(void *); void *object; };
struct Heap { void *vtable; int a, b, state; };
struct Rect { short left, top, right, bottom; };
struct Area { short x, y, w, h; };
struct Mail {
    u16 text : 8, group : 8;
    u16 unk2;
    u16 icon : 1, opened : 1, listed : 1, extra : 7, rest : 6;
};
struct Item { int id, parent, next, used, group, text, unk18; };
struct Items {
    void *file;
    int unk4;
    Item *items;
    int unkc;
    u16 *states;
    int unk14;
    u32 changed : 1, rest : 31;
};
struct ItemFile { char tag[4]; int count, size; Item first; Item items[1]; };
struct List {
    Items *items;
    int unk4, unk8;
    Rect window;
    u16 width, height;
    int tiles, unk1c, map;
    u16 palette, unk26;
    void *hits;
    int *ids;
    int x, y;
    u16 sprites, spacing;
    void *cells;
    int *images;
    void *archive;
    int *palettes;
    int remaining, duration, direction, start;
    u16 background : 2, dirty : 1, unk5c : 1, icons : 2, levels : 4, rest : 6;
    u16 unk5e;
    void *rows;
    void (*touched)(int, Rect *);
    int (*moved)(void);
    int (*text)(int, int *, int *);
};
struct ScrollBar {
    int unk0, offset, travel, half, top, unk14, dragging;
    char unk1c[0x18];
    Rect areas[5];
    int max, min, page, value, unk6c;
    u32 moved : 1, disabled : 1, rest : 30;
    int images[6];
    int held[6];
};
struct Button {
    int images[2];
    int mode, state, trigger;
    void (*callback)(int);
    int target;
    short x, y;
    u16 w, h;
};
struct Animation { int unk0, unk4, playing; int unk[8]; int image; int unk30[9]; };
struct Cursor {
    Animation animation;
    Rect window;
    int value, min, max, mode;
    short step, unk6e;
    int timer;
    u32 disabled : 1, rest : 31;
};
struct Sprites { int index; u16 first, last, previous, other, unkc, saved; int unk10, active; };
struct Oam { u32 attr01, attr2; };
struct Bank { Sprites sprites; int unk18; Oam entries[128]; };
struct Loader { int unk[7]; char unk1c[0x10]; };
struct Archive { u16 count; char unk2[2]; char *data; };
struct Picture {
    u16 width, height;
    short rows[32];
    short scroll, previous;
    u16 step, repeat;
    char *tiles;
};
struct Screen {
    int mode;           /* 1, 2: list; 4, 5: text; 3, 6: fades out of them */
    int chosen;
    int fadeLength, fade;
    Bank banks[2];
    ScrollBar *bar;
    int listScroll;
    Button button;
    Items *items;
    List *list;
    ItemFile *file;
    Cursor cursor;
    char unk8f8[0x58];
    Loader loader;
    int cellTask, imageTask;
    Archive *archive;
    int *layout;
    int images[3];
    Animation animation;
    Picture picture;
    int text[15];       /* text[0] holds the language */
    int *table;         /* four words a row: offset of the title, -, offset and size of the text */
    char *strings;
    int unka80;
    u32 redraw : 1, reselect : 1, back : 1, next : 1, rest : 28;
};

/* The destructor's record comes first, so mwccarm reaches the screen through it. */
DestructorRecord data_ov015_021b5e28;
Heap data_ov015_021b5e34;
/* One object: 021b47cc clears it with one size, and its destructor destroys cursor and button. */
Screen data_ov015_021b5e44;

enum ScreenSize { SCREEN_256x256, SCREEN_512x256, SCREEN_256x512, SCREEN_512x512 };
enum ColorMode { COLOR_16, COLOR_256 };
enum ScreenBase { SCREEN_BASE_0000, SCREEN_BASE_0800, SCREEN_BASE_F800 = 31 };
enum CharBase { CHAR_BASE_00000, CHAR_BASE_04000, CHAR_BASE_3C000 = 15 };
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
struct TextState { u32 a, b; char unk8[0x14]; u32 low1c : 8, rest1c : 24; char unk20[4]; u32 low24 : 17, mid24 : 4, high24 : 11; };
struct Settings { int unk0; u32 language : 3, rest : 29; };
struct Keys { char unk0[0x52]; u16 held, pressed, repeated; };
struct Game { char unk0[0xb6c]; int step; };
struct Options { char unk0[0x1c]; int heap; };
struct Records { char unk0[0xa4]; u16 count; };

extern "C" {
typedef int (*Step)(void);
extern TextState data_02102c90;
extern Settings data_02104f4c;
extern Keys data_02104bac;
extern Game data_021040ac;
extern Options data_02104f1c;
extern Records data_0210694c;
extern int data_0210249c;
extern char data_02105989[];
extern Items data_ov005_021b1db4;
extern List data_ov005_021b1ddc;
extern ScrollBar data_ov015_021b5d4c;
extern const char *data_ov015_021b5cbc[];
extern Step data_ov015_021b5cc8[];
extern const char data_ov015_021b5d30[];

void Fill32(int value, void *dest, int size);
void Copy32(const void *src, void *dest, int size);
void Task_Invoke(void *p);
void Task_InvokeLocked(void *p);
void *Task_PostLocked(int size, int align, int flags);
void *Vram_GetBankBaseCD(void);
void func_02001a34(int mask);
void func_02001bc8(u16 *dest, u16 first, u16 second);
void func_02001c98(u32 color, u32 shadow);
void func_02001d0c(TextState *text, int width, int height);
void func_02001d68(int language);
void func_02001e40(TextState *text, int *x, int *y);
int func_02004fb8(TextState *text, char *s, int x, int y, int size);
void func_02005088(TextState *text, char *s, char *dest, int x, int y, int size);
void func_02005210(TextState *text, char *s, char *dest, int x, int y, int size);
int func_020054a4(char *s, int size);
void func_0200592c(void);
void func_02005bfc(int flags);
u32 func_02006194(void);
Mail *func_0200a2f4(int index);
char *func_02019528(int id);
int func_0202adf8(int *text);
char *func_0202c0c0(int id);
int func_02037208(int id, int volume, int pan, int flag);
void func_02038ad4(void *file, void *dest, int size);
void NNS_FndInitAllocatorForExpHeap(Heap *heap, int a, int b);
int NNS_G2dGetAnimSequenceByIdx(Archive *archive, u32 index);
int NNS_G2dGetCellDataByIdx(int *layout, u32 index);
void NNS_G2dInitAnimCtrl(Loader *loader);
void NNS_G2dResetOamManagerBuffer(Sprites *sprites);
void NNS_G2dApplyOamManagerToHW(Sprites *sprites);
int NNS_G2dEntryOamManagerOam(Sprites *sprites, Oam *entries, u16 count);
int func_0207f138(Sprites *sprites, u16 first, u16 count, int side);
void NNS_G2dInitOamManagerModule(void);
void NNS_G2dSetCellAnimationSpeed(Animation *animation, int speed);
int NNS_G2dTickCellAnimation(Animation *animation, int time);
void NNS_G2dInitCellAnimation(Animation *animation, int cell, int *layout);
void GXx_SetMasterBrightness_(int reg, int level);
void GX_SetGraphicsMode(u32 a, u32 b, u32 c);
void GX_DispOn(void);
int func_0208cc90(void);
void GX_SetBankForSubBGExtPltt(u16 bank);
void GX_SetBankForSubOBJ(u16 bank);
void GX_SetBankForSubBG(u16 bank);
void GX_SetBankForLCDC(int banks);
void GX_SetBankForBGExtPltt(u16 bank);
void GX_SetBankForOBJ(u16 bank);
void GX_SetBankForBG(int mode);
void G2x_SetBlendAlpha_(int reg, int first, int second, int a, int b);
void func_0208f2a8(void);
void func_0208f368(void);
void MIi_CpuClearFast(int value, int dest, int size);
void MI_CpuFill8(void *dest, int value, int size);
char *STD_SearchString(char *s, const char *part);
void *func_02006c0c(const char *path, int align, int flags);
void func_ov005_021aaf08(Items *items);
void func_ov005_021aaf40(Items *items);
ItemFile *func_ov005_021ab00c(Items *items, int count);
int func_ov005_021ab108(Items *items, int level);
void func_ov005_021ab32c(Items *items, int id, int state);
int func_ov005_021ab3a0(Items *items, int id);
int func_ov005_021ab3b4(Items *items, int id);
void func_ov005_021ab3c8(Items *items, int id, int text, int group);
void func_ov005_021ab3e8(List *list, Items *items, const Rect *window, int background, int palette, int (*text)(int, int *, int *));
void func_ov005_021ab6ac(List *list);
int func_ov005_021ab858(List *list, int time, Sprites *sprites, Oam **out);
void func_ov005_021abb00(List *list);
void func_ov005_021abbfc(List *list);
void func_ov005_021abc68(List *list, int x, int y);
void func_ov005_021abc74(List *list, int *x, int *y);
void func_ov005_021abe5c(List *list);
void func_ov005_021ac91c(List *list);
int func_ov005_021ac984(List *list);
int func_ov005_021ac9c8(List *list);
int func_ov005_021ac9d0(List *list, int row);
void func_ov005_021aca30(List *list, int time);
void func_ov005_021aca64(List *list, int time);
void func_ov005_021acacc(List *list, void (*touched)(int, Rect *));
void func_ov005_021acad4(List *list, int (*moved)(void));
void func_ov005_021acadc(List *list, int icons, int *images, Archive *archive, int *palettes);
void func_ov015_021b235c(ScrollBar *bar);
int Ov015_UpdateScrollTarget(ScrollBar *bar);
void func_ov015_021b23f4(ScrollBar *bar, int value);
void func_ov015_021b2450(ScrollBar *bar, int min, int max);
int func_ov015_021b2480(ScrollBar *bar);
int func_ov015_021b2488(ScrollBar *bar);
void func_ov015_021b2490(ScrollBar *bar, int page);
int func_ov015_021b24f4(ScrollBar *bar);
void func_ov015_021b2514(ScrollBar *bar, int part, int x, int y);
void func_ov015_021b25f8(ScrollBar *bar, int *layout, u16 *ids);
int func_ov015_021b2630(ScrollBar *bar, Sprites *sprites, Oam **out);
void func_ov015_021b285c(Button *button);
void func_ov015_021b2860(Button *button);
void func_ov015_021b2864(Button *button);
void func_ov015_021b287c(Button *button, void (*callback)(int), int target);
void func_ov015_021b2888(Button *button, int mode);
void func_ov015_021b2890(Button *button, u16 x, u16 y, u16 w, u16 h);
void func_ov015_021b28f0(Button *button, int *layout, u16 *ids);
int func_ov015_021b2924(Button *button, Sprites *sprites, Oam **out);
void Ov015_RegisterCallbacks(void);
int func_ov015_021b2c18(int kind, int bank, const Area *area, int tile, int palette);
void func_ov015_021b2db8(int bank, int first, int count);
int func_ov015_021b2ddc(int bank);
void func_ov015_021b2df8(u32 layer, int side, u32 file);
void Ov015_DrawStatusFields(int side, int a, int b);
void func_ov015_021b30b0(int *cellTask, int *imageTask, Archive **archive, int **layout);
void func_ov015_021b30f0(int bank, const Area *area, int tile, int palette);
void func_ov015_021b3168(Cursor *cursor);
void func_ov015_021b316c(Cursor *cursor);
void Ov015_InitScroller(Cursor *cursor, Archive *archive, int *layout);
void func_ov015_021b31f0(Cursor *cursor, const Rect *window);
void func_ov015_021b3240(Cursor *cursor, int min, int max);
int func_ov015_021b3280(Cursor *cursor, int time, Sprites *sprites, Oam **out);
int func_ov015_021b34a4(Cursor *cursor);
int func_ov015_021b34cc(Cursor *cursor);
void func_ov015_021b3520(Cursor *cursor, int value);
void func_ov015_021b3528(char *path, int file);
void func_ov015_021b3578(int **table, char **strings);
char *func_ov015_021b35d0(int index);
int func_ov015_021b3614(int index, void *dest);
int func_ov015_021b36c4(void);
int func_ov015_021b3718(char *dest, char *src);
void func_ov015_021b37fc(int id, char **tiles);
void func_ov015_021b3d2c(void);
void func_ov015_021b3e14(char **tiles);
int func_ov015_021b3ecc(int id, int *icon, int *color);
void func_ov015_021b3f80(int state);
void func_ov015_021b3f98(int id, Rect *row);
int func_ov015_021b4040(void);
int func_ov015_021b405c(Sprites *sprites, Oam **out);
void func_ov015_021b429c(void);
int func_ov015_021b43a8(Sprites *sprites, Oam **out);
int func_ov015_021b4444(Sprites *sprites, Oam **out);
void func_ov015_021b4574(void);
int func_ov015_021b46c8(int time);
int func_ov015_021b4740(int time);
int func_ov015_021b47cc(void);
int func_ov015_021b4ba0(void);
int func_ov015_021b50b8(void);
int func_ov015_021b52c4(void);
int func_ov015_021b5818(void);
int func_ov015_021b59a4(void);
int func_ov015_021b5a14(void);
int func_ov015_021b5a64(void);
Screen *func_ov015_021b5a6c(Screen *screen);
void __sinit_ov015_021b5b40(void);
}

static inline BgControl getSubBg0Control(void) { return *(volatile BgControl *)0x04001008; }
static inline void setSubBg0Control(ScreenSize size, ColorMode color, ScreenBase screen, CharBase chars, ExtPalette ext) {
    *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (ext << 13));
}
static inline void setSubBg0Offset(int x, int y) { *(vu32 *)0x04001010 = (x & 0x1ff) | ((y << 16) & 0x1ff0000); }
static inline void setPlanes(int planes) { *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (planes << 8); }
static inline void setSubPlanes(int planes) { *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (planes << 8); }
static inline void setCharOffset(int offset) { *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x07000000) | (offset << 24); }
static inline void setScreenOffset(int offset) { *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x38000000) | (offset << 27); }

struct ButtonImages { u16 ids[2]; };
struct LanguageValues { u16 values[6]; };
struct BarImages { u16 ids[6]; };
struct Palette { u16 colors[16]; };
/* The file's constants, 021b5a8c..021b5b14; mwccarm sorts them by size. */
static const ButtonImages data_ov015_021b5a8c = { { 0, 1 } };
static const Rect cursorWindow = { 7, 36, 224, 187 };
static const Area wholeScreen = { 0, 0, 32, 24 };
static const Area titleArea = { 0, 1, 28, 2 };
static const Rect listWindow = { 12, 36, 220, 187 };
static const LanguageValues rowSpacing = { { 20, 20, 19, 20, 24, 24 } };
static const BarImages barImages = { { 2, 3, 4, 5, 6, 7 } };
/* The eight text colours. */
static const Palette data_ov015_021b5ac8 = { { 0x4210, 0x7c00, 0x001f, 0x7c1f, 0x03e0, 0x7fe0, 0x03ff, 0x7fff } };
/* The list's three pictures for each language. */
static const u16 data_ov015_021b5ae8[6][3] = {
    { 1, 50, 49 }, { 1, 50, 49 }, { 2, 50, 49 }, { 3, 50, 49 }, { 4, 50, 49 }, { 5, 50, 49 },
};
/* The language's letter in the names of the mail files. */
static const char data_ov015_021b5b0c[8] = "JEGFIS";

/* Write the name of mail file "file" in the current language to path. */
void func_ov015_021b3528(char *path, int file) {
    STD_CopyString(path, data_ov015_021b5cbc[file]);
    *STD_SearchString(path, data_ov015_021b5d30) = data_ov015_021b5b0c[data_02104f4c.language];
}

/* Load the text table and the titles. */
void func_ov015_021b3578(int **table, char **strings) {
    char path[0x40];
    func_ov015_021b3528(path, 0);
    *table = (int *)func_02006c0c(path, 4, 0);
    func_ov015_021b3528(path, 1);
    *strings = (char *)func_02006c0c(path, 4, 0);
}

/* The title in row "index" of the text table, or 0 while the two files are not loaded. */
char *func_ov015_021b35d0(int index) {
    Screen *screen = &data_ov015_021b5e44;
    if (data_ov015_021b5e44.table == 0) return 0;
    if (screen->strings == 0) return 0;
    return screen->strings + screen->table[index * 4];
}

/* Read the text of row "index" into dest; return its size. Without dest, only the size. */
int func_ov015_021b3614(int index, void *dest) {
    char path[0x40];
    char file[0x48];
    Screen *screen = &data_ov015_021b5e44;
    int *row;
    int offset, size;
    if (data_ov015_021b5e44.table == 0) return 0;
    row = &screen->table[index * 4];
    offset = row[2];
    size = row[3];
    if (dest == 0) return size;
    FS_InitFile(file);
    func_ov015_021b3528(path, 2);
    FS_OpenFile(file, path);
    FS_SeekFile(file, offset, 0);
    DC_FlushRange(dest, 0x200);
    func_02038ad4(file, dest, size);
    FS_CloseFile(file);
    return size;
}

/* How far the list scrolls: its height below the window, rounded up to whole rows. */
int func_ov015_021b36c4(void) {
    int row = func_ov005_021ac9c8(data_ov015_021b5e44.list);
    int rows = func_ov005_021ab108(data_ov015_021b5e44.items, 1);
    int max = row * rows - 151;
    if (max < 0) max = 0;
    else max += row - max % row;
    return max;
}

/* Copy src to dest and expand "^p" to the player's name; return the length. Without dest, only the length. */
int func_ov015_021b3718(char *dest, char *src) {
    int count = 0;
    char c = *src;
    while (c != 0) {
        if (data_02104f4c.language == 0 && (c & 0x80)) {
            if (dest != 0) {
                dest[0] = c;
                dest[1] = src[1];
                dest += 2;
            }
            src += 2;
            count += 2;
        } else if (c == '^') {
            if (src[1] == 'p') {
                int length = Strlen(data_02105989);
                if (dest != 0) {
                    STD_CopyString(dest, data_02105989);
                    dest += length;
                }
                count += length;
                src += 2;
            } else {
                if (dest != 0) *dest++ = c;
                src += 1;
                count += 1;
            }
        } else {
            if (dest != 0) *dest++ = c;
            src += 1;
            count += 1;
        }
        c = *src;
    }
    return count;
}

/* Lay out and draw mail "id" as the text picture of the sub screen. */
void func_ov015_021b37fc(int id, char **tiles) {
    Screen *screen = &data_ov015_021b5e44;
    Mail *mail;
    void *vram;
    char *source;
    char *text;
    int indent;
    char *title;
    int width, used, i;
    char *extra;
    int length, size;
    int x, y;
    Area area;
    mail = func_0200a2f4(id - 1);
    func_ov005_021ab3b4(data_ov015_021b5e44.items, id);
    vram = Vram_GetBankBaseCD();
    title = (char *)func_ov015_021b3ecc(id, 0, 0);
    length = func_ov015_021b3614(mail->text, 0);
    source = (char *)Task_PostLocked(length, 4, 0);
    Fill32(0, source, length);
    func_ov015_021b3614(mail->text, source);
    func_0202adf8(data_ov015_021b5e44.text);
    data_ov015_021b5e44.text[0] = data_02104f4c.language;
    data_ov015_021b5e44.picture.width = 26;
    size = func_ov015_021b3718(0, source);
    text = (char *)Task_PostLocked(size + 1, 4, 0);
    MI_CpuFill8(text, 0, size + 1);
    func_ov015_021b3718(text, source);
    {
        BgControl control = getSubBg0Control();
        func_ov015_021b2db8(4, 0, 0x800);
        control.colorMode = COLOR_256;
        setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                         (CharBase)control.charBase, (ExtPalette)control.extPalette);
    }
    setSubBg0Offset(0, -36);
    func_02001d0c(&data_02102c90, data_ov015_021b5e44.picture.width, 0x100);
    func_02001d68(data_02104f4c.language);
    func_02004fb8(&data_02102c90, title, 4, 1, 14);
    func_02001e40(&data_02102c90, &x, &y);
    func_02004fb8(&data_02102c90, text, 4, y + 17, 14);
    func_02001e40(&data_02102c90, &x, &y);
    if (mail->extra != 0) {
        extra = func_02019528(mail->extra);
        used = func_020054a4(extra, 12);
        width = screen->picture.width * 8;
        indent = used < width - 3 ? width - used - 2 : 4;
        func_02004fb8(&data_02102c90, extra, indent, y + 17, 12);
        func_02001e40(&data_02102c90, &x, &y);
    }
    screen->picture.height = (y + 21) >> 3;
    if (*tiles != 0) {
        Task_InvokeLocked(*tiles);
        *tiles = 0;
    }
    used = (screen->picture.width * screen->picture.height) << 6;
    *tiles = (char *)Task_PostLocked(used, 4, 0);
    Fill32(0, *tiles, used);
    func_02001d0c(&data_02102c90, screen->picture.width, screen->picture.height);
    func_02001c98(12, 1);
    func_02005210(&data_02102c90, title, *tiles, 4, 1, 14);
    func_02001e40(&data_02102c90, &x, &y);
    func_02001c98(15, 1);
    func_02005210(&data_02102c90, text, *tiles, 4, y + 17, 14);
    func_02001e40(&data_02102c90, &x, &y);
    if (x <= 4) used = y;
    else used = y + 14;
    if (mail->extra != 0) {
        extra = func_02019528(mail->extra);
        func_02005210(&data_02102c90, extra, *tiles, indent, y + 17, 12);
        func_02001e40(&data_02102c90, &x, &y);
        if (x <= 4) used = y;
        else used = y + 12;
    }
    Task_InvokeLocked(text);
    for (i = 0; i < 32; i++) screen->picture.rows[i] = -1;
    screen->picture.scroll = 0;
    screen->picture.previous = 0;
    y = used - 151;
    if (y > 0) func_ov015_021b2450(screen->bar, 0, y);
    else func_ov015_021b2450(screen->bar, 0, 0);
    func_ov015_021b23f4(screen->bar, 0);
    screen->picture.step = 1;
    screen->picture.repeat = 0;
    Fill32(0, vram, 0x40);
    Copy32(*tiles, (char *)vram + 0x40, screen->picture.width << 11);
    func_ov015_021b2ddc(4);
    area.x = 1;
    area.y = 0;
    area.w = screen->picture.width;
    area.h = screen->picture.height >= 32 ? 32 : screen->picture.height;
    func_ov015_021b30f0(4, &area, 1, 0);
    for (i = 0; i < area.h; i++) screen->picture.rows[i] = i;
    Task_InvokeLocked(source);
}

/* The list is empty: write the "nothing here" text in its place. */
void func_ov015_021b3d2c(void) {
    char *text = func_0202c0c0(0x6ff);
    int width = func_020054a4(text, 14);
    Area area = wholeScreen;
    char *vram = (char *)Vram_GetBankBaseCD();
    func_02001d0c(&data_02102c90, area.w, area.h);
    Fill32(0, vram, (area.w * area.h + 1) << 5);
    if (width >= 206) width = 16;
    else width = ((208 - width) >> 1) + 12;
    func_02001c98(15, 1);
    func_02005088(&data_02102c90, text, vram + 32, width, 0x68, 14);
    func_ov015_021b30f0(4, &area, 1, 15);
}

/* Free the text picture and give the sub screen back to the list. */
void func_ov015_021b3e14(char **tiles) {
    BgControl control = getSubBg0Control();
    Screen *screen = &data_ov015_021b5e44;
    if (*tiles != 0) {
        Task_InvokeLocked(*tiles);
        *tiles = 0;
    }
    control.colorMode = COLOR_16;
    setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                     (CharBase)control.charBase, (ExtPalette)control.extPalette);
    screen->redraw = 1;
    func_ov005_021ab6ac(screen->list);
}

/* The list's text callback: title, icon and colour of mail "id". */
int func_ov015_021b3ecc(int id, int *icon, int *color) {
    Mail *mail;
    int title;
    func_ov005_021ab3a0(data_ov015_021b5e44.items, id);
    func_ov005_021ab3b4(data_ov015_021b5e44.items, id);
    if (id == 0) return 0;
    mail = func_0200a2f4(id - 1);
    title = (int)func_ov015_021b35d0(mail->text);
    if (icon) {
        if (mail->icon == 1) *icon = 0;
        else *icon = 0x3fff;
    }
    if (color) {
        if (mail->opened == 1) *color = 1;
        else *color = 2;
    }
    return title;
}

/* The button's callback: go back. */
void func_ov015_021b3f80(int state) {
    data_ov015_021b5e44.back = 1;
}

/* The list's touch callback: choose the touched row, or open it if it is chosen already. */
void func_ov015_021b3f98(int id, Rect *row) {
    Screen *screen = &data_ov015_021b5e44;
    int height = func_ov005_021ac9c8(data_ov015_021b5e44.list);
    int index = 0;
    if (height > 0) index = (row->top - 36) / height;
    if (screen->mode != 2) return;
    if (row->bottom - row->top < height) return;
    if (index == screen->cursor.value) {
        screen->next = 1;
    } else {
        func_ov015_021b3520(&screen->cursor, index);
        screen->chosen = id;
        func_02037208(56, -1, 0, 1);
    }
}

/* The list's scroll callback. */
int func_ov015_021b4040(void) { return func_02037208(56, -1, 0, 1); }

/* Move and draw the list and its scroll bar; return how many sprites were used. */
int func_ov015_021b405c(Sprites *sprites, Oam **out) {
    Screen *screen = &data_ov015_021b5e44;
    int used = 0;
    int target, height, rest;
    int x, y;
    if (data_ov015_021b5e44.file != 0) {
        func_ov005_021abb00(screen->list);
        used += func_ov015_021b2630(screen->bar, sprites, out);
        target = Ov015_UpdateScrollTarget(screen->bar);
        if (screen->bar->dragging) {
            screen->redraw = 1;
        } else if (screen->list->direction == 0) {
            height = func_ov005_021ac9c8(screen->list);
            if (height > 0) {
                rest = target % height;
                if (rest >= (height >> 1)) {
                    target += height;
                    screen->redraw = 1;
                    target -= rest;
                } else if (rest > 0) {
                    target -= rest;
                    screen->redraw = 1;
                }
                func_ov015_021b23f4(screen->bar, target);
            }
        }
        func_ov005_021abc68(screen->list, 0, target);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            func_ov005_021abe5c(screen->list);
            func_ov005_021ac91c(screen->list);
        }
        rest = func_ov005_021ab858(screen->list, 0x1000, sprites, out);
        used += screen->list->sprites;
        if (rest == 1) {
            func_ov005_021abc74(screen->list, &x, &y);
            func_ov015_021b23f4(screen->bar, y);
            screen->redraw = 1;
        }
        if (screen->reselect == 1 && !screen->redraw) {
            height = func_ov005_021ac984(screen->list);
            for (target = 0; target < height; target++) {
                if (screen->chosen == func_ov005_021ac9d0(screen->list, target)) {
                    func_ov015_021b3520(&screen->cursor, target);
                    break;
                }
            }
            screen->reselect = 0;
        }
        func_ov015_021b3240(&screen->cursor, 0, func_ov005_021ab108(screen->items, 1) - 1);
        used += func_ov015_021b3280(&screen->cursor, 0x1000, sprites, out);
    }
    return used;
}

/* Buttons while the list is shown: back, open, and up and down past the ends of the window. */
void func_ov015_021b429c(void) {
    Screen *screen = &data_ov015_021b5e44;
    int keys;
    if (data_ov015_021b5e44.file != 0) {
        if (!(screen->cursor.mode == 1 && screen->list->direction == 0)) return;
        keys = data_02104bac.pressed;
        if (keys & 2) {
            screen->back = 1;
            return;
        }
        if (keys & 1) {
            screen->next = 1;
            return;
        }
        keys = data_02104bac.repeated;
        if (keys & 0x40) {
            if (screen->cursor.value >= 0) {
                if (func_ov015_021b34a4(&screen->cursor)) return;
                func_ov005_021aca30(screen->list, 0x8000);
                return;
            }
        }
        if (keys & 0x80) {
            int index = screen->cursor.value;
            if (index < func_ov005_021ab108(screen->items, 1) - 1) {
                if (func_ov015_021b34cc(&screen->cursor)) return;
                func_ov005_021aca64(screen->list, 0x8000);
            }
        }
    } else {
        if (data_02104bac.pressed & 2) screen->back = 1;
    }
}

/* Draw the list during a fade, without touch input for its rows. */
int func_ov015_021b43a8(Sprites *sprites, Oam **out) {
    Screen *screen = &data_ov015_021b5e44;
    int used = 0;
    if (data_ov015_021b5e44.file != 0) {
        func_ov005_021abb00(screen->list);
        used += func_ov015_021b2630(screen->bar, sprites, out);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            func_ov005_021abe5c(screen->list);
            func_ov005_021ac91c(screen->list);
        }
        func_ov005_021ab858(screen->list, 0x1000, sprites, out);
        used += screen->list->sprites;
    }
    return used;
}

/* The i-th row on the screen. Its casts are needed: plain forms do not match. */
#define ROW ((int)((u32)i + (scroll >> 3)))

/* Scroll the text; copy the rows of tiles that came into view. */
int func_ov015_021b4444(Sprites *sprites, Oam **out) {
    Screen *screen = &data_ov015_021b5e44;
    int used = 0;
    int old, i, scroll, slot;
    char *tiles;
    char *vram;
    setSubBg0Offset(0, data_ov015_021b5e44.picture.scroll - 36);
    if (func_ov015_021b24f4(data_ov015_021b5e44.bar) == 1) {
        used += func_ov015_021b2630(screen->bar, sprites, out);
        old = screen->picture.scroll;
        if (old != Ov015_UpdateScrollTarget(screen->bar)) {
            screen->picture.previous = old;
            screen->picture.scroll = Ov015_UpdateScrollTarget(screen->bar);
        }
    }
    scroll = screen->picture.scroll;
    if (screen->picture.previous != scroll) {
        i = 0;
        while (1) {
            if (ROW > screen->picture.height) break;
            slot = (u32)ROW & 31;
            if (ROW != screen->picture.rows[slot]) {
                tiles = screen->picture.tiles;
                vram = (char *)Vram_GetBankBaseCD();
                Copy32(tiles + (screen->picture.width * ROW << 6),
                       vram + ((screen->picture.width * (ROW & 31) << 6) + 0x40),
                       screen->picture.width << 6);
                screen->picture.rows[slot] = ROW;
            }
            if (++i >= 20) break;
        }
    }
    return used;
}

/* Buttons while the text is shown: back, and scrolling that speeds up while the key is held. */
void func_ov015_021b4574(void) {
    Screen *screen = &data_ov015_021b5e44;
    int min = func_ov015_021b2480(data_ov015_021b5e44.bar);
    int max = func_ov015_021b2488(data_ov015_021b5e44.bar);
    int moved = 0;
    if (max < 0) max = 0;
    if (data_02104bac.pressed & 2) {
        screen->back = 1;
    } else {
        u32 keys = data_02104bac.held;
        if ((keys & 0x40) && screen->picture.scroll > min) {
            screen->picture.scroll -= screen->picture.step;
            moved = 1;
            if (screen->picture.scroll < min) screen->picture.scroll = min;
            screen->picture.repeat++;
        } else if ((keys & 0x80) && screen->picture.scroll < max) {
            screen->picture.scroll += screen->picture.step;
            if (screen->picture.scroll > max) screen->picture.scroll = max;
            screen->picture.repeat++;
            moved = 1;
        } else {
            screen->picture.step = 1;
            screen->picture.repeat = 0;
        }
    }
    if (screen->picture.repeat > 10) {
        int step = screen->picture.step;
        screen->picture.repeat = 0;
        screen->picture.step = step + 1;
        if (screen->picture.step > 14) screen->picture.step = 14;
    }
    if (moved == 1) func_ov015_021b23f4(screen->bar, screen->picture.scroll);
}

/* One step of fading the sub screen's text layer out; 1 when it is done. */
int func_ov015_021b46c8(int time) {
    Screen *screen = &data_ov015_021b5e44;
    int fade = data_ov015_021b5e44.fade - time;
    data_ov015_021b5e44.fade = fade;
    if (fade < 0) screen->fade = 0;
    {
        int level = screen->fade * 31 / screen->fadeLength;
        G2x_SetBlendAlpha_(0x04001050, 0x11, 8, level, 31 - level);
    }
    if (screen->fade == 0) {
        screen->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* One step of fading it in; 1 when it is done. */
int func_ov015_021b4740(int time) {
    Screen *screen = &data_ov015_021b5e44;
    int fade = data_ov015_021b5e44.fade - time;
    data_ov015_021b5e44.fade = fade;
    if (fade < 0) screen->fade = 0;
    {
        int level = screen->fade * 31 / screen->fadeLength;
        G2x_SetBlendAlpha_(0x04001050, 0x11, 8, 31 - level, level);
    }
    if (screen->fade != 0) return 0;
    *(vu16 *)0x04001050 = 0;
    screen->fadeLength = 0;
    return 1;
}

/* Step 1: clear everything, set both displays up and build the list. */
int func_ov015_021b47cc(void) {
    Screen *screen = &data_ov015_021b5e44;
    int i, count;
    Mail *mail;
    Fill32(0, screen, sizeof(Screen));
    NNS_FndInitAllocatorForExpHeap(&data_ov015_021b5e34, data_02104f1c.heap, 4);
    func_0200592c();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, 0x06800000, 0xa4000);
    func_0208cc90();
    NNS_G2dInitAnimCtrl(&data_ov015_021b5e44.loader);
    func_02001a34(15);
    Ov015_RegisterCallbacks();
    *(vu16 *)0x04000304 |= 0x8000;
    MIi_CpuClearFast(0x200, 0x07000000, 0x400);
    MIi_CpuClearFast(0, 0x05000000, 0x400);
    GX_SetBankForBG(1);
    setCharOffset(0);
    setScreenOffset(0);
    GX_SetBankForOBJ(0x30);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetGraphicsMode(1, 0, 0);
    *(vu16 *)0x0400000e = (*(vu16 *)0x0400000e & 0x43) | 0x784;
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | 0x10;
    func_02005bfc(1);
    NNS_G2dInitOamManagerModule();
    func_0207f138(&data_ov015_021b5e44.banks[0].sprites, 0, 0x80, 0);
    MIi_CpuClearFast(0x200, 0x07000400, 0x400);
    MIi_CpuClearFast(0, 0x05000400, 0x400);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    *(vu16 *)0x04001008 = (*(vu16 *)0x04001008 & 0x43) | 0xd10;
    *(vu16 *)0x0400100a = (*(vu16 *)0x0400100a & 0x43) | 0xf00;
    *(vu16 *)0x0400100c = (*(vu16 *)0x0400100c & 0x43) | 0x1f88;
    *(vu16 *)0x0400100e = (*(vu16 *)0x0400100e & 0x43) | 0x1f88;
    func_02005bfc(2);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G2dInitOamManagerModule();
    func_0207f138(&data_ov015_021b5e44.banks[1].sprites, 0, 0x80, 1);
    func_ov015_021b3578(&data_ov015_021b5e44.table, &data_ov015_021b5e44.strings);
    data_ov015_021b5e44.bar = &data_ov015_021b5d4c;
    func_ov015_021b235c(&data_ov015_021b5d4c);
    func_ov015_021b2864(&data_ov015_021b5e44.button);
    data_ov015_021b5e44.items = &data_ov005_021b1db4;
    data_ov015_021b5e44.list = &data_ov005_021b1ddc;
    func_ov005_021aaf08(&data_ov005_021b1db4);
    count = data_0210694c.count;
    if (count > 0) {
        screen->file = func_ov005_021ab00c(screen->items, count);
        for (i = 1; i <= count; i++) {
            mail = func_0200a2f4(i - 1);
            func_ov005_021ab3c8(screen->items, i, mail->text, mail->group);
            func_ov005_021ab32c(screen->items, i, 1);
            if (mail->icon == 1) func_ov005_021ab32c(screen->items, i, 4);
            mail->listed = 1;
        }
    } else {
        screen->file = 0;
    }
    if (screen->file != 0) {
        Rect window = listWindow;
        func_ov005_021ab3e8(screen->list, screen->items, &window, 0, 15, func_ov015_021b3ecc);
        screen->list->levels = 1;
        func_ov005_021acacc(screen->list, func_ov015_021b3f98);
        func_ov005_021acad4(screen->list, func_ov015_021b4040);
    }
    return 1;
}

/* Step 2: load the pictures, place the bar, the button and the cursor, and draw both screens. */
int func_ov015_021b4ba0(void) {
    Screen *screen = &data_ov015_021b5e44;
    int saved;
    int i, j;
    Ov015_DrawStatusFields(2, 0, 0);
    func_ov015_021b30b0(&data_ov015_021b5e44.cellTask, &data_ov015_021b5e44.imageTask, &data_ov015_021b5e44.archive, &data_ov015_021b5e44.layout);
    if (data_ov015_021b5e44.file != 0) {
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                NNS_G2dInitCellAnimation(&screen->animation, NNS_G2dGetAnimSequenceByIdx(screen->archive, data_ov015_021b5ae8[data_02104f4c.language][i]), screen->layout);
                NNS_G2dSetCellAnimationSpeed(&screen->animation, 0x1000);
                screen->animation.playing = 1;
                screen->images[i] = screen->animation.image;
                break;
            default:
                screen->images[i] = NNS_G2dGetCellDataByIdx(screen->layout, data_ov015_021b5ae8[data_02104f4c.language][i]);
                break;
            }
        }
        {
            LanguageValues spacing = rowSpacing;
            func_ov005_021acadc(screen->list, 2, screen->images, screen->archive, screen->layout);
            screen->list->spacing = spacing.values[data_02104f4c.language];
        }
    }
    if (screen->file != 0) {
        BarImages images = barImages;
        func_ov015_021b2514(screen->bar, 0, 228, 35);
        func_ov015_021b2514(screen->bar, 1, 228, 164);
        func_ov015_021b2514(screen->bar, 2, 228, 35);
        func_ov015_021b2450(screen->bar, 0, func_ov015_021b36c4());
        func_ov015_021b2490(screen->bar, 151);
        func_ov015_021b25f8(screen->bar, screen->layout, images.ids);
    }
    {
        ButtonImages images = data_ov015_021b5a8c;
        func_ov015_021b28f0(&screen->button, screen->layout, images.ids);
    }
    func_ov015_021b2890(&screen->button, 228, 4, 24, 24);
    func_ov015_021b287c(&screen->button, func_ov015_021b3f80, 1);
    func_ov015_021b2888(&screen->button, 0);
    if (screen->file != 0) {
        Rect window = cursorWindow;
        Ov015_InitScroller(&screen->cursor, screen->archive, screen->layout);
        func_ov015_021b31f0(&screen->cursor, &window);
        screen->cursor.disabled = 0;
    }
    func_ov015_021b2df8(3, 1, 4);
    if (screen->file != 0) {
        func_ov005_021ab6ac(screen->list);
        func_ov005_021abe5c(screen->list);
        func_ov005_021ac91c(screen->list);
    } else {
        func_ov015_021b3d2c();
    }
    {
        Area area = titleArea;
        func_ov015_021b2c18(3, 5, &area, 1, 1);
    }
    func_ov015_021b2df8(6, 1, 3);
    func_ov015_021b2df8(7, 1, 3);
    *(vu16 *)0x04001048 = (*(vu16 *)0x04001048 & ~0x3f) | 0x3b;
    *(vu16 *)0x0400104a = (*(vu16 *)0x0400104a & ~0x3f) | 0x1f;
    *(vu16 *)0x04001040 = 0x4e4;
    *(vu16 *)0x04001044 = 0x24bb;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0xe000) | 0x2000;
    func_02001bc8((u16 *)0x05000420, 0x3ff, 0x1f);
    if (screen->file == 0) func_02001bc8((u16 *)0x050005e0, 0x7fff, 0x421);
    {
        u16 palette[16];
        Palette colors = data_ov015_021b5ac8;
        saved = data_0210249c;
        data_0210249c = -1;
        func_0208f368();
        for (j = 0; j < 8; j++) {
            func_02001bc8(palette, colors.colors[j], 0);
            DC_FlushRange(palette, 0x20);
            GXS_LoadBGExtPltt(palette, 0x100 + j * 0x20, 0x20);
        }
    }
    func_0208f2a8();
    data_0210249c = saved;
    data_ov015_021b5e44.fadeLength = 0x14000;
    data_ov015_021b5e44.fade = 0x14000;
    GXx_SetMasterBrightness_(0x0400006c, -16);
    GXx_SetMasterBrightness_(0x0400106c, -16);
    screen->bar->disabled = 1;
    screen->cursor.disabled = 1;
    return 1;
}

/* Step 3: fade in from black. */
int func_ov015_021b50b8(void) {
    Screen *screen = &data_ov015_021b5e44;
    int done = 0;
    Oam *out;
    int counts[2] = { 0, 0 };
    int i;
    int level;
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&data_ov015_021b5e44.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&data_ov015_021b5e44.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    counts[1] += func_ov015_021b405c(&screen->banks[1].sprites, &out);
    counts[1] += func_ov015_021b2924(&screen->button, &screen->banks[1].sprites, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) NNS_G2dEntryOamManagerOam(&screen->banks[i].sprites, screen->banks[i].entries, (u16)counts[i]);
    }
    setPlanes(0x18);
    setSubPlanes(0x1f);
    *(vu16 *)0x04001008 = (*(vu16 *)0x04001008 & ~3) | 2;
    *(vu16 *)0x0400100a = (*(vu16 *)0x0400100a & ~3);
    *(vu16 *)0x0400100c = (*(vu16 *)0x0400100c & ~3) | 1;
    *(vu16 *)0x0400100e = (*(vu16 *)0x0400100e & ~3) | 3;
    GX_DispOn();
    *(vu32 *)0x04001000 |= 0x10000;
    screen->fade -= 0x1000;
    if (screen->fade < 0) screen->fade = 0;
    level = -(screen->fade << 4) / screen->fadeLength;
    GXx_SetMasterBrightness_(0x0400006c, level);
    GXx_SetMasterBrightness_(0x0400106c, level);
    if (screen->fade == 0) {
        GXx_SetMasterBrightness_(0x0400006c, 0);
        GXx_SetMasterBrightness_(0x0400106c, 0);
        screen->bar->disabled = 0;
        screen->cursor.disabled = 0;
        screen->mode = 2;
        done = 1;
    }
    return done;
}

/* Step 4, every frame until the button is used: input, drawing and the change between list and text. */
int func_ov015_021b52c4(void) {
    int left = 0;
    Screen *screen = &data_ov015_021b5e44;
    int next = data_ov015_021b5e44.mode;
    int i;
    Oam *out;
    int counts[2] = { 0, 0 };
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&data_ov015_021b5e44.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&data_ov015_021b5e44.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    switch (screen->mode) {
    case 2:
        counts[1] += func_ov015_021b405c(&screen->banks[1].sprites, &out);
        break;
    case 3:
        if (func_ov015_021b46c8(0x1000) == 1) {
            int id = func_ov005_021ac9d0(screen->list, screen->cursor.value);
            Mail *mail = func_0200a2f4(id - 1);
            screen->listScroll = Ov015_UpdateScrollTarget(screen->bar);
            mail->opened = 1;
            mail->listed = 1;
            setSubPlanes(0x1e);
            func_ov015_021b37fc(id, &screen->picture.tiles);
            counts[1] += func_ov015_021b4444(&screen->banks[1].sprites, &out);
            screen->next = 1;
        } else {
            counts[1] += func_ov015_021b43a8(&screen->banks[1].sprites, &out);
        }
        break;
    case 4:
        setSubPlanes(0x1f);
        counts[1] += func_ov015_021b4444(&screen->banks[1].sprites, &out);
        if (func_ov015_021b4740(0x1000) == 1) screen->next = 1;
        break;
    case 5:
        counts[1] += func_ov015_021b4444(&screen->banks[1].sprites, &out);
        break;
    case 6:
        if (func_ov015_021b46c8(0x1000) == 1) {
            func_ov015_021b2450(screen->bar, 0, func_ov015_021b36c4());
            func_ov015_021b23f4(screen->bar, screen->listScroll);
            setSubPlanes(0x1e);
            func_ov015_021b3e14(&screen->picture.tiles);
            counts[1] += func_ov015_021b405c(&screen->banks[1].sprites, &out);
            screen->next = 1;
        } else {
            counts[1] += func_ov015_021b4444(&screen->banks[1].sprites, &out);
        }
        break;
    case 1:
        setSubPlanes(0x1f);
        counts[1] += func_ov015_021b405c(&screen->banks[1].sprites, &out);
        if (func_ov015_021b4740(0x1000) == 1) screen->next = 1;
        break;
    }
    counts[1] += func_ov015_021b2924(&screen->button, &screen->banks[1].sprites, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) NNS_G2dEntryOamManagerOam(&screen->banks[i].sprites, screen->banks[i].entries, (u16)counts[i]);
    }
    if (func_02006194() == 0) {
        switch (screen->mode) {
        case 2: func_ov015_021b429c(); break;
        case 5: func_ov015_021b4574(); break;
        }
    }
    if (screen->back == 1) {
        screen->back = 0;
        switch (screen->mode) {
        case 2:
            screen->mode = 3;
            func_02037208(66, -1, 0, 1);
            left = 1;
            data_ov015_021b5e44.fade = data_ov015_021b5e44.fadeLength = 0x14000;
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            break;
        case 5:
            func_02037208(66, -1, 0, 1);
            screen->next = 1;
            break;
        }
    }
    if (screen->next == 1) {
        screen->next = 0;
        switch (screen->mode) {
        case 2:
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            func_02037208(58, -1, 0, 1);
            data_ov015_021b5e44.fadeLength = 0x10000;
            data_ov015_021b5e44.fade = 0x10000;
            next = 3;
            break;
        case 3:
            data_ov015_021b5e44.fadeLength = 0x10000;
            data_ov015_021b5e44.fade = 0x10000;
            next = 4;
            break;
        case 4:
            screen->bar->disabled = 0;
            next = 5;
            break;
        case 5:
            screen->bar->disabled = 1;
            data_ov015_021b5e44.fadeLength = 0x10000;
            data_ov015_021b5e44.fade = 0x10000;
            next = 6;
            break;
        case 6:
            data_ov015_021b5e44.fadeLength = 0x10000;
            data_ov015_021b5e44.fade = 0x10000;
            next = 1;
            break;
        case 1:
            screen->bar->disabled = 0;
            screen->cursor.disabled = 0;
            next = 2;
            break;
        }
    }
    if (screen->file != 0) {
        NNS_G2dTickCellAnimation(&screen->animation, 0x1000);
        screen->images[0] = screen->animation.image;
    }
    screen->mode = next;
    return left;
}

/* Step 5: fade out to black. */
int func_ov015_021b5818(void) {
    Screen *screen = &data_ov015_021b5e44;
    int done = 0;
    Oam *out;
    int counts[2] = { 0, 0 };
    int i;
    int level;
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&data_ov015_021b5e44.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&data_ov015_021b5e44.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    counts[1] += func_ov015_021b405c(&screen->banks[1].sprites, &out);
    counts[1] += func_ov015_021b2924(&screen->button, &screen->banks[1].sprites, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) NNS_G2dEntryOamManagerOam(&screen->banks[i].sprites, screen->banks[i].entries, (u16)counts[i]);
    }
    screen->fade -= 0x1000;
    if (screen->fade < 0) screen->fade = 0;
    level = -16 - -(screen->fade << 4) / screen->fadeLength;
    GXx_SetMasterBrightness_(0x0400006c, level);
    GXx_SetMasterBrightness_(0x0400106c, level);
    if (screen->fade == 0) {
        setPlanes(0);
        GXx_SetMasterBrightness_(0x0400006c, -16);
        setSubPlanes(0);
        GXx_SetMasterBrightness_(0x0400106c, -16);
        done = 1;
    }
    return done;
}

/* Step 6: free the list and the text files. */
int func_ov015_021b59a4(void) {
    Screen *screen = &data_ov015_021b5e44;
    if (data_ov015_021b5e44.file != 0) {
        Task_InvokeLocked(screen->file);
        func_ov005_021abbfc(screen->list);
    }
    func_ov005_021aaf40(screen->items);
    if (screen->table != 0) {
        Task_Invoke(screen->table);
        screen->table = 0;
    }
    if (screen->strings != 0) {
        Task_Invoke(screen->strings);
        screen->strings = 0;
    }
    return 1;
}

/* Run the current step; 1 after the last one. */
int func_ov015_021b5a14(void) {
    Step step = data_ov015_021b5cc8[data_021040ac.step];
    if (step != 0) {
        if (step() != 0) data_021040ac.step++;
        return 0;
    }
    return 1;
}

int func_ov015_021b5a64(void) { return 0; }

/* The screen's destructor: destroys its two members that have one. */
Screen *func_ov015_021b5a6c(Screen *screen) {
    func_ov015_021b316c(&screen->cursor);
    func_ov015_021b2860(&screen->button);
    return screen;
}

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin
/* Construct the screen and register its destructor. */
void __sinit_ov015_021b5b40(void) {
    func_ov015_021b285c(&data_ov015_021b5e44.button);
    func_ov015_021b3168(&data_ov015_021b5e44.cursor);
    __register_global_object(&data_ov015_021b5e44, (void (*)(void *))func_ov015_021b5a6c, &data_ov015_021b5e28);
}
#pragma section INIT end
