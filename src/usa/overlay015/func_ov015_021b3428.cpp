/* The mail screen: the list of mails, the text of the chosen one, and the fades between them.
 * __sinit_ov015_021b5a28 constructs gOv015_MailScreen and registers its destructor. */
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
DestructorRecord gOv015_MailScreenDestructor;
Heap gOv015_Allocator;
/* One object: Ov015_StartMail clears it with one size, and its destructor destroys cursor and
 * button. */
Screen gOv015_MailScreen;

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
extern TextState gTextState;
extern Settings gSave;
extern Keys gKeys;
extern Game gSharedState;
extern Options gMemoryState;
extern Records data_0210686c;
extern int gGxDmaChannel;
extern char gSave_Name[];
extern Items gOv005_Tree;
extern List gOv005_TreeList;
extern ScrollBar gOv015_ScrollBar;
extern const char *gOv015_MailFiles[];
extern Step gOv015_MailSteps[];
extern const char gOv015_LanguageMark[];

void Fill32(int value, void *dest, int size);
void Copy32(const void *src, void *dest, int size);
void Task_Invoke(void *p);
void Task_InvokeLocked(void *p);
void *Task_PostLocked(int size, int align, int flags);
void *Vram_GetBankBaseCD(void);
void Text_LoadHalfWidthFonts(int mask);
void Palette_MakeGradient(u16 *dest, u16 first, u16 second);
void Text_SetColours(u32 color, u32 shadow);
void Text_InitArea(TextState *text, int width, int height);
void Text_SetLanguage(int language);
void Text_GetEndPoint(TextState *text, int *x, int *y);
int Text_Measure(TextState *text, char *s, int x, int y, int size);
void Text_DrawWithOutline(TextState *text, char *s, char *dest, int x, int y, int size);
void Text_Draw8bpp(TextState *text, char *s, char *dest, int x, int y, int size);
int Text_GetWidth(char *s, int size);
void Screen_Reset(void);
void SpriteList_Create(int flags);
u32 Touch_IsHeld(void);
Mail *Mail_Get(int index);
char *Duelist_GetShortName(int id);
int CardData_SetWork(int *text);
char *GameText_Get(int id);
struct SoundEntry;
struct SoundEntry *Sound_PlayEffect(int id, int volume, int pan, int flag);
void File_Read(void *file, void *dest, int size);
void NNS_FndInitAllocatorForExpHeap(Heap *heap, int a, int b);
int NNS_G2dGetAnimSequenceByIdx(Archive *archive, u32 index);
int NNS_G2dGetCellDataByIdx(int *layout, u32 index);
void NNS_G2dInitAnimCtrl(Loader *loader);
void NNS_G2dResetOamManagerBuffer(Sprites *sprites);
void NNS_G2dApplyOamManagerToHW(Sprites *sprites);
int NNS_G2dEntryOamManagerOam(Sprites *sprites, Oam *entries, u16 count);
int G2d_ReserveSpriteSlots(Sprites *sprites, u16 first, u16 count, int side);
void NNS_G2dInitOamManagerModule(void);
void NNS_G2dSetCellAnimationSpeed(Animation *animation, int speed);
int NNS_G2dTickCellAnimation(Animation *animation, int time);
void NNS_G2dInitCellAnimation(Animation *animation, int cell, int *layout);
void GXx_SetMasterBrightness_(int reg, int level);
void GX_SetGraphicsMode(u32 a, u32 b, u32 c);
void GX_DispOn(void);
int GX_DisableBankForLCDC(void);
void GX_SetBankForSubBGExtPltt(u16 bank);
void GX_SetBankForSubOBJ(u16 bank);
void GX_SetBankForSubBG(u16 bank);
void GX_SetBankForLCDC(int banks);
void GX_SetBankForBGExtPltt(u16 bank);
void GX_SetBankForOBJ(u16 bank);
void GX_SetBankForBG(int mode);
void G2x_SetBlendAlpha_(int reg, int first, int second, int a, int b);
void Vram_EndSubBgPaletteLoad(void);
void Vram_BeginSubBgPaletteLoad(void);
void MIi_CpuClearFast(int value, int dest, int size);
void MI_CpuFill8(void *dest, int value, int size);
char *STD_SearchString(char *s, const char *part);
void *File_Load(const char *path, int align, int flags);
void Ov005_ClearTree(Items *items);
void Ov005_FreeTree(Items *items);
ItemFile *Ov005_MakeFlatTree(Items *items, int count);
int Ov005_CountShownItems(Items *items, int level);
void Ov005_SetItemState(Items *items, int id, int state);
int Ov005_GetItemValue(Items *items, int id);
int Ov005_GetItemGroup(Items *items, int id);
void Ov005_SetItemValue(Items *items, int id, int text, int group);
void Ov005_InitTreeList(List *list, Items *items, const Rect *window, int background, int palette, int (*text)(int, int *, int *));
void Ov005_ReadTreeRows(List *list);
int Ov005_UpdateTreeList(List *list, int time, Sprites *sprites, Oam **out);
void Ov005_SendTreeListScroll(List *list);
void Ov005_FreeTreeList(List *list);
void Ov005_SetTreeListPosition(List *list, int x, int y);
void Ov005_GetTreeListPosition(List *list, int *x, int *y);
void Ov005_DrawTreeList(List *list);
void Ov005_WriteTreeListMap(List *list);
int Ov005_GetVisibleRowCount(List *list);
int Ov005_GetRowHeight(List *list);
int Ov005_GetItemInRow(List *list, int row);
void Ov005_ScrollTreeListUp(List *list, int time);
void Ov005_ScrollTreeListDown(List *list, int time);
void Ov005_SetTouchCallback(List *list, void (*touched)(int, Rect *));
void Ov005_SetScrollCallback(List *list, struct SoundEntry *(*moved)(void));
void Ov005_SetTreeListIcons(List *list, int icons, int *images, Archive *archive, int *palettes);
void Ov015_ClearScrollBar(ScrollBar *bar);
int Ov015_GetScrollValue(ScrollBar *bar);
void Ov015_SetScrollValue(ScrollBar *bar, int value);
void Ov015_SetScrollRange(ScrollBar *bar, int min, int max);
int Ov015_GetScrollMin(ScrollBar *bar);
int Ov015_GetScrollMax(ScrollBar *bar);
void Ov015_SetScrollPage(ScrollBar *bar, int page);
int Ov015_CanScroll(ScrollBar *bar);
void Ov015_PlaceScrollBarPart(ScrollBar *bar, int part, int x, int y);
void Ov015_SetScrollBarCells(ScrollBar *bar, int *layout, u16 *ids);
int Ov015_UpdateScrollBar(ScrollBar *bar, Sprites *sprites, Oam **out);
void Ov015_ConstructButton(Button *button);
void Ov015_DestructButton(Button *button);
void Ov015_ClearButton(Button *button);
void Ov015_SetButtonCallback(Button *button, void (*callback)(int), int target);
void Ov015_SetButtonKind(Button *button, int mode);
void Ov015_SetButtonArea(Button *button, u16 x, u16 y, u16 w, u16 h);
void Ov015_SetButtonCells(Button *button, int *layout, u16 *ids);
int Ov015_UpdateButton(Button *button, Sprites *sprites, Oam **out);
void Ov015_InitSpriteProxies(void);
int Ov015_DrawTitle(int kind, int bank, const Area *area, int tile, int palette);
void Ov015_ClearTiles(int bank, int first, int count);
int Ov015_ClearMap(int bank);
void Ov015_LoadBackground(u32 layer, int side, u32 file);
void Ov015_LoadSpriteGraphics(int side, int a, int b);
void Ov015_LoadSpriteBanks(int *cellTask, int *imageTask, Archive **archive, int **layout);
void Ov015_WriteMap(int bank, const Area *area, int tile, int palette);
void Ov015_ConstructCursor(Cursor *cursor);
void Ov015_DestructCursor(Cursor *cursor);
void Ov015_InitCursor(Cursor *cursor, Archive *archive, int *layout);
void Ov015_SetCursorArea(Cursor *cursor, const Rect *window);
void Ov015_SetCursorRange(Cursor *cursor, int min, int max);
int Ov015_UpdateCursor(Cursor *cursor, int time, Sprites *sprites, Oam **out);
int Ov015_MoveCursorUp(Cursor *cursor);
int Ov015_MoveCursorDown(Cursor *cursor);
void Ov015_SetCursorRow(Cursor *cursor, int value);
void Ov015_GetMailPath(char *path, int file);
void Ov015_LoadSubjects(int **table, char **strings);
char *Ov015_GetSubject(int index);
int Ov015_ReadMessage(int index, void *dest);
int Ov015_GetListScrollMax(void);
int Ov015_InsertPlayerName(char *dest, char *src);
void Ov015_OpenMail(int id, char **tiles);
void Ov015_DrawNoMail(void);
void Ov015_CloseMail(char **tiles);
int Ov015_GetMailRow(int id, int *icon, int *color);
void Ov015_OnReturnButton(int state);
void Ov015_OnRowTouched(int id, Rect *row);
struct SoundEntry *Ov015_OnListScrolled(void);
int Ov015_UpdateList(Sprites *sprites, Oam **out);
void Ov015_ReadListKeys(void);
int Ov015_DrawList(Sprites *sprites, Oam **out);
int Ov015_UpdateMessage(Sprites *sprites, Oam **out);
void Ov015_ReadMessageKeys(void);
int Ov015_FadeLayerOut(int time);
int Ov015_FadeLayerIn(int time);
int Ov015_StartMail(void);
int Ov015_LoadMailGraphics(void);
int Ov015_FadeMailIn(void);
int Ov015_UpdateMail(void);
int Ov015_FadeMailOut(void);
int Ov015_FinishMail(void);
int Ov015_RunMailScene(void);
int Ov015_RunSendMailScene(void);
Screen *Ov015_DestructMailScreen(Screen *screen);
void __sinit_ov015_021b5a28(void);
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
/* The file's constants, 021b5974..021b59fc; mwccarm sorts them by size. */
static const ButtonImages gOv015_ButtonCells = { { 0, 1 } };
static const Rect cursorWindow = { 7, 36, 224, 187 };
static const Area wholeScreen = { 0, 0, 32, 24 };
static const Area titleArea = { 0, 1, 28, 2 };
static const Rect listWindow = { 12, 36, 220, 187 };
static const LanguageValues rowSpacing = { { 20, 20, 19, 20, 24, 24 } };
static const BarImages barImages = { { 2, 3, 4, 5, 6, 7 } };
/* The eight text colours. */
static const Palette gOv015_TextColours = { { 0x4210, 0x7c00, 0x001f, 0x7c1f, 0x03e0, 0x7fe0, 0x03ff, 0x7fff } };
/* The list's three pictures for each language. */
static const u16 gOv015_ListIcons[6][3] = {
    { 1, 50, 49 }, { 1, 50, 49 }, { 2, 50, 49 }, { 3, 50, 49 }, { 4, 50, 49 }, { 5, 50, 49 },
};
/* The language's letter in the names of the mail files. */
static const char gOv015_LanguageLetters[8] = "JEGFIS";

/* Write the name of mail file "file" in the current language to path. */
void Ov015_GetMailPath(char *path, int file) {
    STD_CopyString(path, gOv015_MailFiles[file]);
    *STD_SearchString(path, gOv015_LanguageMark) = gOv015_LanguageLetters[gSave.language];
}

/* Load the text table and the titles. */
void Ov015_LoadSubjects(int **table, char **strings) {
    char path[0x40];
    Ov015_GetMailPath(path, 0);
    *table = (int *)File_Load(path, 4, 0);
    Ov015_GetMailPath(path, 1);
    *strings = (char *)File_Load(path, 4, 0);
}

/* The title in row "index" of the text table, or 0 while the two files are not loaded. */
char *Ov015_GetSubject(int index) {
    Screen *screen = &gOv015_MailScreen;
    if (gOv015_MailScreen.table == 0) return 0;
    if (screen->strings == 0) return 0;
    return screen->strings + screen->table[index * 4];
}

/* Read the text of row "index" into dest; return its size. Without dest, only the size. */
int Ov015_ReadMessage(int index, void *dest) {
    char path[0x40];
    char file[0x48];
    Screen *screen = &gOv015_MailScreen;
    int *row;
    int offset, size;
    if (gOv015_MailScreen.table == 0) return 0;
    row = &screen->table[index * 4];
    offset = row[2];
    size = row[3];
    if (dest == 0) return size;
    FS_InitFile(file);
    Ov015_GetMailPath(path, 2);
    FS_OpenFile(file, path);
    FS_SeekFile(file, offset, 0);
    DC_FlushRange(dest, 0x200);
    File_Read(file, dest, size);
    FS_CloseFile(file);
    return size;
}

/* How far the list scrolls: its height below the window, rounded up to whole rows. */
int Ov015_GetListScrollMax(void) {
    int row = Ov005_GetRowHeight(gOv015_MailScreen.list);
    int rows = Ov005_CountShownItems(gOv015_MailScreen.items, 1);
    int max = row * rows - 151;
    if (max < 0) max = 0;
    else max += row - max % row;
    return max;
}

/* Copy src to dest and expand "^p" to the player's name; return the length. Without dest, only the length. */
int Ov015_InsertPlayerName(char *dest, char *src) {
    int count = 0;
    char c = *src;
    while (c != 0) {
        if (c & 0x80) {
            if (dest != 0) {
                dest[0] = c;
                dest[1] = src[1];
                dest += 2;
            }
            src += 2;
            count += 2;
        } else if (c == '^') {
            if (src[1] == 'p') {
                int length = Strlen(gSave_Name);
                if (dest != 0) {
                    STD_CopyString(dest, gSave_Name);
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
void Ov015_OpenMail(int id, char **tiles) {
    Screen *screen = &gOv015_MailScreen;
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
    mail = Mail_Get(id - 1);
    Ov005_GetItemGroup(gOv015_MailScreen.items, id);
    vram = Vram_GetBankBaseCD();
    title = (char *)Ov015_GetMailRow(id, 0, 0);
    length = Ov015_ReadMessage(mail->text, 0);
    source = (char *)Task_PostLocked(length, 4, 0);
    Fill32(0, source, length);
    Ov015_ReadMessage(mail->text, source);
    CardData_SetWork(gOv015_MailScreen.text);
    gOv015_MailScreen.text[0] = gSave.language;
    gOv015_MailScreen.picture.width = 26;
    size = Ov015_InsertPlayerName(0, source);
    text = (char *)Task_PostLocked(size + 1, 4, 0);
    MI_CpuFill8(text, 0, size + 1);
    Ov015_InsertPlayerName(text, source);
    {
        BgControl control = getSubBg0Control();
        Ov015_ClearTiles(4, 0, 0x800);
        control.colorMode = COLOR_256;
        setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                         (CharBase)control.charBase, (ExtPalette)control.extPalette);
    }
    setSubBg0Offset(0, -36);
    Text_InitArea(&gTextState, gOv015_MailScreen.picture.width, 0x100);
    Text_SetLanguage(gSave.language);
    Text_Measure(&gTextState, title, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_Measure(&gTextState, text, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (mail->extra != 0) {
        extra = Duelist_GetShortName(mail->extra);
        used = Text_GetWidth(extra, 12);
        width = screen->picture.width * 8;
        indent = used < width - 3 ? width - used - 2 : 4;
        Text_Measure(&gTextState, extra, indent, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
    }
    screen->picture.height = (y + 21) >> 3;
    if (*tiles != 0) {
        Task_InvokeLocked(*tiles);
        *tiles = 0;
    }
    used = (screen->picture.width * screen->picture.height) << 6;
    *tiles = (char *)Task_PostLocked(used, 4, 0);
    Fill32(0, *tiles, used);
    Text_InitArea(&gTextState, screen->picture.width, screen->picture.height);
    Text_SetColours(12, 1);
    Text_Draw8bpp(&gTextState, title, *tiles, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_SetColours(15, 1);
    Text_Draw8bpp(&gTextState, text, *tiles, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (x <= 4) used = y;
    else used = y + 14;
    if (mail->extra != 0) {
        extra = Duelist_GetShortName(mail->extra);
        Text_Draw8bpp(&gTextState, extra, *tiles, indent, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
        if (x <= 4) used = y;
        else used = y + 12;
    }
    Task_InvokeLocked(text);
    for (i = 0; i < 32; i++) screen->picture.rows[i] = -1;
    screen->picture.scroll = 0;
    screen->picture.previous = 0;
    y = used - 151;
    if (y > 0) Ov015_SetScrollRange(screen->bar, 0, y);
    else Ov015_SetScrollRange(screen->bar, 0, 0);
    Ov015_SetScrollValue(screen->bar, 0);
    screen->picture.step = 1;
    screen->picture.repeat = 0;
    Fill32(0, vram, 0x40);
    Copy32(*tiles, (char *)vram + 0x40, screen->picture.width << 11);
    Ov015_ClearMap(4);
    area.x = 1;
    area.y = 0;
    area.w = screen->picture.width;
    area.h = screen->picture.height >= 32 ? 32 : screen->picture.height;
    Ov015_WriteMap(4, &area, 1, 0);
    for (i = 0; i < area.h; i++) screen->picture.rows[i] = i;
    Task_InvokeLocked(source);
}

/* The list is empty: write the "nothing here" text in its place. */
void Ov015_DrawNoMail(void) {
    char *text = GameText_Get(0x6ff);
    int width = Text_GetWidth(text, 14);
    Area area = wholeScreen;
    char *vram = (char *)Vram_GetBankBaseCD();
    Text_InitArea(&gTextState, area.w, area.h);
    Fill32(0, vram, (area.w * area.h + 1) << 5);
    if (width >= 206) width = 16;
    else width = ((208 - width) >> 1) + 12;
    Text_SetColours(15, 1);
    Text_DrawWithOutline(&gTextState, text, vram + 32, width, 0x68, 14);
    Ov015_WriteMap(4, &area, 1, 15);
}

/* Free the text picture and give the sub screen back to the list. */
void Ov015_CloseMail(char **tiles) {
    BgControl control = getSubBg0Control();
    Screen *screen = &gOv015_MailScreen;
    if (*tiles != 0) {
        Task_InvokeLocked(*tiles);
        *tiles = 0;
    }
    control.colorMode = COLOR_16;
    setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode, (ScreenBase)control.screenBase,
                     (CharBase)control.charBase, (ExtPalette)control.extPalette);
    screen->redraw = 1;
    Ov005_ReadTreeRows(screen->list);
}

/* The list's text callback: title, icon and colour of mail "id". */
int Ov015_GetMailRow(int id, int *icon, int *color) {
    Mail *mail;
    int title;
    Ov005_GetItemValue(gOv015_MailScreen.items, id);
    Ov005_GetItemGroup(gOv015_MailScreen.items, id);
    if (id == 0) return 0;
    mail = Mail_Get(id - 1);
    title = (int)Ov015_GetSubject(mail->text);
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
void Ov015_OnReturnButton(int state) {
    gOv015_MailScreen.back = 1;
}

/* The list's touch callback: choose the touched row, or open it if it is chosen already. */
void Ov015_OnRowTouched(int id, Rect *row) {
    Screen *screen = &gOv015_MailScreen;
    int height = Ov005_GetRowHeight(gOv015_MailScreen.list);
    int index = 0;
    if (height > 0) index = (row->top - 36) / height;
    if (screen->mode != 2) return;
    if (row->bottom - row->top < height) return;
    if (index == screen->cursor.value) {
        screen->next = 1;
    } else {
        Ov015_SetCursorRow(&screen->cursor, index);
        screen->chosen = id;
        Sound_PlayEffect(56, -1, 0, 1);
    }
}

/* The list's scroll callback. */
struct SoundEntry *Ov015_OnListScrolled(void) { return Sound_PlayEffect(56, -1, 0, 1); }

/* Move and draw the list and its scroll bar; return how many sprites were used. */
int Ov015_UpdateList(Sprites *sprites, Oam **out) {
    Screen *screen = &gOv015_MailScreen;
    int used = 0;
    int target, height, rest;
    int x, y;
    if (gOv015_MailScreen.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, sprites, out);
        target = Ov015_GetScrollValue(screen->bar);
        if (screen->bar->dragging) {
            screen->redraw = 1;
        } else if (screen->list->direction == 0) {
            height = Ov005_GetRowHeight(screen->list);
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
                Ov015_SetScrollValue(screen->bar, target);
            }
        }
        Ov005_SetTreeListPosition(screen->list, 0, target);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            Ov005_DrawTreeList(screen->list);
            Ov005_WriteTreeListMap(screen->list);
        }
        rest = Ov005_UpdateTreeList(screen->list, 0x1000, sprites, out);
        used += screen->list->sprites;
        if (rest == 1) {
            Ov005_GetTreeListPosition(screen->list, &x, &y);
            Ov015_SetScrollValue(screen->bar, y);
            screen->redraw = 1;
        }
        if (screen->reselect == 1 && !screen->redraw) {
            height = Ov005_GetVisibleRowCount(screen->list);
            for (target = 0; target < height; target++) {
                if (screen->chosen == Ov005_GetItemInRow(screen->list, target)) {
                    Ov015_SetCursorRow(&screen->cursor, target);
                    break;
                }
            }
            screen->reselect = 0;
        }
        Ov015_SetCursorRange(&screen->cursor, 0, Ov005_CountShownItems(screen->items, 1) - 1);
        used += Ov015_UpdateCursor(&screen->cursor, 0x1000, sprites, out);
    }
    return used;
}

/* Buttons while the list is shown: back, open, and up and down past the ends of the window. */
void Ov015_ReadListKeys(void) {
    Screen *screen = &gOv015_MailScreen;
    int keys;
    if (gOv015_MailScreen.file != 0) {
        if (!(screen->cursor.mode == 1 && screen->list->direction == 0)) return;
        keys = gKeys.pressed;
        if (keys & 2) {
            screen->back = 1;
            return;
        }
        if (keys & 1) {
            screen->next = 1;
            return;
        }
        keys = gKeys.repeated;
        if (keys & 0x40) {
            if (screen->cursor.value >= 0) {
                if (Ov015_MoveCursorUp(&screen->cursor)) return;
                Ov005_ScrollTreeListUp(screen->list, 0x8000);
                return;
            }
        }
        if (keys & 0x80) {
            int index = screen->cursor.value;
            if (index < Ov005_CountShownItems(screen->items, 1) - 1) {
                if (Ov015_MoveCursorDown(&screen->cursor)) return;
                Ov005_ScrollTreeListDown(screen->list, 0x8000);
            }
        }
    } else {
        if (gKeys.pressed & 2) screen->back = 1;
    }
}

/* Draw the list during a fade, without touch input for its rows. */
int Ov015_DrawList(Sprites *sprites, Oam **out) {
    Screen *screen = &gOv015_MailScreen;
    int used = 0;
    if (gOv015_MailScreen.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, sprites, out);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            Ov005_DrawTreeList(screen->list);
            Ov005_WriteTreeListMap(screen->list);
        }
        Ov005_UpdateTreeList(screen->list, 0x1000, sprites, out);
        used += screen->list->sprites;
    }
    return used;
}

/* The i-th row on the screen. Its casts are needed: plain forms do not match. */
#define ROW ((int)((u32)i + (scroll >> 3)))

/* Scroll the text; copy the rows of tiles that came into view. */
int Ov015_UpdateMessage(Sprites *sprites, Oam **out) {
    Screen *screen = &gOv015_MailScreen;
    int used = 0;
    int old, i, scroll, slot;
    char *tiles;
    char *vram;
    setSubBg0Offset(0, gOv015_MailScreen.picture.scroll - 36);
    if (Ov015_CanScroll(gOv015_MailScreen.bar) == 1) {
        used += Ov015_UpdateScrollBar(screen->bar, sprites, out);
        old = screen->picture.scroll;
        if (old != Ov015_GetScrollValue(screen->bar)) {
            screen->picture.previous = old;
            screen->picture.scroll = Ov015_GetScrollValue(screen->bar);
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
void Ov015_ReadMessageKeys(void) {
    Screen *screen = &gOv015_MailScreen;
    int min = Ov015_GetScrollMin(gOv015_MailScreen.bar);
    int max = Ov015_GetScrollMax(gOv015_MailScreen.bar);
    int moved = 0;
    if (max < 0) max = 0;
    if (gKeys.pressed & 2) {
        screen->back = 1;
    } else {
        u32 keys = gKeys.held;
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
    if (moved == 1) Ov015_SetScrollValue(screen->bar, screen->picture.scroll);
}

/* One step of fading the sub screen's text layer out; 1 when it is done. */
int Ov015_FadeLayerOut(int time) {
    Screen *screen = &gOv015_MailScreen;
    int fade = gOv015_MailScreen.fade - time;
    gOv015_MailScreen.fade = fade;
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
int Ov015_FadeLayerIn(int time) {
    Screen *screen = &gOv015_MailScreen;
    int fade = gOv015_MailScreen.fade - time;
    gOv015_MailScreen.fade = fade;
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
int Ov015_StartMail(void) {
    Screen *screen = &gOv015_MailScreen;
    int i, count;
    Mail *mail;
    Fill32(0, screen, sizeof(Screen));
    NNS_FndInitAllocatorForExpHeap(&gOv015_Allocator, gMemoryState.heap, 4);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, 0x06800000, 0xa4000);
    GX_DisableBankForLCDC();
    NNS_G2dInitAnimCtrl(&gOv015_MailScreen.loader);
    Text_LoadHalfWidthFonts(15);
    Ov015_InitSpriteProxies();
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
    SpriteList_Create(1);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv015_MailScreen.banks[0].sprites, 0, 0x80, 0);
    MIi_CpuClearFast(0x200, 0x07000400, 0x400);
    MIi_CpuClearFast(0, 0x05000400, 0x400);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    *(vu16 *)0x04001008 = (*(vu16 *)0x04001008 & 0x43) | 0xd10;
    *(vu16 *)0x0400100a = (*(vu16 *)0x0400100a & 0x43) | 0xf00;
    *(vu16 *)0x0400100c = (*(vu16 *)0x0400100c & 0x43) | 0x1f88;
    *(vu16 *)0x0400100e = (*(vu16 *)0x0400100e & 0x43) | 0x1f88;
    SpriteList_Create(2);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv015_MailScreen.banks[1].sprites, 0, 0x80, 1);
    Ov015_LoadSubjects(&gOv015_MailScreen.table, &gOv015_MailScreen.strings);
    gOv015_MailScreen.bar = &gOv015_ScrollBar;
    Ov015_ClearScrollBar(&gOv015_ScrollBar);
    Ov015_ClearButton(&gOv015_MailScreen.button);
    gOv015_MailScreen.items = &gOv005_Tree;
    gOv015_MailScreen.list = &gOv005_TreeList;
    Ov005_ClearTree(&gOv005_Tree);
    count = data_0210686c.count;
    if (count > 0) {
        screen->file = Ov005_MakeFlatTree(screen->items, count);
        for (i = 1; i <= count; i++) {
            mail = Mail_Get(i - 1);
            Ov005_SetItemValue(screen->items, i, mail->text, mail->group);
            Ov005_SetItemState(screen->items, i, 1);
            if (mail->icon == 1) Ov005_SetItemState(screen->items, i, 4);
            mail->listed = 1;
        }
    } else {
        screen->file = 0;
    }
    if (screen->file != 0) {
        Rect window = listWindow;
        Ov005_InitTreeList(screen->list, screen->items, &window, 0, 15, Ov015_GetMailRow);
        screen->list->levels = 1;
        Ov005_SetTouchCallback(screen->list, Ov015_OnRowTouched);
        Ov005_SetScrollCallback(screen->list, Ov015_OnListScrolled);
    }
    return 1;
}

/* Step 2: load the pictures, place the bar, the button and the cursor, and draw both screens. */
int Ov015_LoadMailGraphics(void) {
    Screen *screen = &gOv015_MailScreen;
    int saved;
    int i, j;
    Ov015_LoadSpriteGraphics(2, 0, 0);
    Ov015_LoadSpriteBanks(&gOv015_MailScreen.cellTask, &gOv015_MailScreen.imageTask, &gOv015_MailScreen.archive, &gOv015_MailScreen.layout);
    if (gOv015_MailScreen.file != 0) {
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                NNS_G2dInitCellAnimation(&screen->animation, NNS_G2dGetAnimSequenceByIdx(screen->archive, gOv015_ListIcons[gSave.language][i]), screen->layout);
                NNS_G2dSetCellAnimationSpeed(&screen->animation, 0x1000);
                screen->animation.playing = 1;
                screen->images[i] = screen->animation.image;
                break;
            default:
                screen->images[i] = NNS_G2dGetCellDataByIdx(screen->layout, gOv015_ListIcons[gSave.language][i]);
                break;
            }
        }
        {
            LanguageValues spacing = rowSpacing;
            Ov005_SetTreeListIcons(screen->list, 2, screen->images, screen->archive, screen->layout);
            screen->list->spacing = spacing.values[gSave.language];
        }
    }
    if (screen->file != 0) {
        BarImages images = barImages;
        Ov015_PlaceScrollBarPart(screen->bar, 0, 228, 35);
        Ov015_PlaceScrollBarPart(screen->bar, 1, 228, 164);
        Ov015_PlaceScrollBarPart(screen->bar, 2, 228, 35);
        Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
        Ov015_SetScrollPage(screen->bar, 151);
        Ov015_SetScrollBarCells(screen->bar, screen->layout, images.ids);
    }
    {
        ButtonImages images = gOv015_ButtonCells;
        Ov015_SetButtonCells(&screen->button, screen->layout, images.ids);
    }
    Ov015_SetButtonArea(&screen->button, 228, 4, 24, 24);
    Ov015_SetButtonCallback(&screen->button, Ov015_OnReturnButton, 1);
    Ov015_SetButtonKind(&screen->button, 0);
    if (screen->file != 0) {
        Rect window = cursorWindow;
        Ov015_InitCursor(&screen->cursor, screen->archive, screen->layout);
        Ov015_SetCursorArea(&screen->cursor, &window);
        screen->cursor.disabled = 0;
    }
    Ov015_LoadBackground(3, 1, 4);
    if (screen->file != 0) {
        Ov005_ReadTreeRows(screen->list);
        Ov005_DrawTreeList(screen->list);
        Ov005_WriteTreeListMap(screen->list);
    } else {
        Ov015_DrawNoMail();
    }
    {
        Area area = titleArea;
        Ov015_DrawTitle(3, 5, &area, 1, 1);
    }
    Ov015_LoadBackground(6, 1, 3);
    Ov015_LoadBackground(7, 1, 3);
    *(vu16 *)0x04001048 = (*(vu16 *)0x04001048 & ~0x3f) | 0x3b;
    *(vu16 *)0x0400104a = (*(vu16 *)0x0400104a & ~0x3f) | 0x1f;
    *(vu16 *)0x04001040 = 0x4e4;
    *(vu16 *)0x04001044 = 0x24bb;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0xe000) | 0x2000;
    Palette_MakeGradient((u16 *)0x05000420, 0x3ff, 0x1f);
    if (screen->file == 0) Palette_MakeGradient((u16 *)0x050005e0, 0x7fff, 0x421);
    {
        u16 palette[16];
        Palette colors = gOv015_TextColours;
        saved = gGxDmaChannel;
        gGxDmaChannel = -1;
        Vram_BeginSubBgPaletteLoad();
        for (j = 0; j < 8; j++) {
            Palette_MakeGradient(palette, colors.colors[j], 0);
            DC_FlushRange(palette, 0x20);
            GXS_LoadBGExtPltt(palette, 0x100 + j * 0x20, 0x20);
        }
    }
    Vram_EndSubBgPaletteLoad();
    gGxDmaChannel = saved;
    gOv015_MailScreen.fadeLength = 0x14000;
    gOv015_MailScreen.fade = 0x14000;
    GXx_SetMasterBrightness_(0x0400006c, -16);
    GXx_SetMasterBrightness_(0x0400106c, -16);
    screen->bar->disabled = 1;
    screen->cursor.disabled = 1;
    return 1;
}

/* Step 3: fade in from black. */
int Ov015_FadeMailIn(void) {
    Screen *screen = &gOv015_MailScreen;
    int done = 0;
    Oam *out;
    int counts[2] = { 0, 0 };
    int i;
    int level;
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    counts[1] += Ov015_UpdateList(&screen->banks[1].sprites, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->banks[1].sprites, &out);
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
int Ov015_UpdateMail(void) {
    int left = 0;
    Screen *screen = &gOv015_MailScreen;
    int next = gOv015_MailScreen.mode;
    int i;
    Oam *out;
    int counts[2] = { 0, 0 };
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    switch (screen->mode) {
    case 2:
        counts[1] += Ov015_UpdateList(&screen->banks[1].sprites, &out);
        break;
    case 3:
        if (Ov015_FadeLayerOut(0x1000) == 1) {
            int id = Ov005_GetItemInRow(screen->list, screen->cursor.value);
            Mail *mail = Mail_Get(id - 1);
            screen->listScroll = Ov015_GetScrollValue(screen->bar);
            mail->opened = 1;
            mail->listed = 1;
            setSubPlanes(0x1e);
            Ov015_OpenMail(id, &screen->picture.tiles);
            counts[1] += Ov015_UpdateMessage(&screen->banks[1].sprites, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_DrawList(&screen->banks[1].sprites, &out);
        }
        break;
    case 4:
        setSubPlanes(0x1f);
        counts[1] += Ov015_UpdateMessage(&screen->banks[1].sprites, &out);
        if (Ov015_FadeLayerIn(0x1000) == 1) screen->next = 1;
        break;
    case 5:
        counts[1] += Ov015_UpdateMessage(&screen->banks[1].sprites, &out);
        break;
    case 6:
        if (Ov015_FadeLayerOut(0x1000) == 1) {
            Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
            Ov015_SetScrollValue(screen->bar, screen->listScroll);
            setSubPlanes(0x1e);
            Ov015_CloseMail(&screen->picture.tiles);
            counts[1] += Ov015_UpdateList(&screen->banks[1].sprites, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_UpdateMessage(&screen->banks[1].sprites, &out);
        }
        break;
    case 1:
        setSubPlanes(0x1f);
        counts[1] += Ov015_UpdateList(&screen->banks[1].sprites, &out);
        if (Ov015_FadeLayerIn(0x1000) == 1) screen->next = 1;
        break;
    }
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->banks[1].sprites, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) NNS_G2dEntryOamManagerOam(&screen->banks[i].sprites, screen->banks[i].entries, (u16)counts[i]);
    }
    if (Touch_IsHeld() == 0) {
        switch (screen->mode) {
        case 2: Ov015_ReadListKeys(); break;
        case 5: Ov015_ReadMessageKeys(); break;
        }
    }
    if (screen->back == 1) {
        screen->back = 0;
        switch (screen->mode) {
        case 2:
            screen->mode = 3;
            Sound_PlayEffect(66, -1, 0, 1);
            left = 1;
            gOv015_MailScreen.fade = gOv015_MailScreen.fadeLength = 0x14000;
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            break;
        case 5:
            Sound_PlayEffect(66, -1, 0, 1);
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
            Sound_PlayEffect(58, -1, 0, 1);
            gOv015_MailScreen.fadeLength = 0x10000;
            gOv015_MailScreen.fade = 0x10000;
            next = 3;
            break;
        case 3:
            gOv015_MailScreen.fadeLength = 0x10000;
            gOv015_MailScreen.fade = 0x10000;
            next = 4;
            break;
        case 4:
            screen->bar->disabled = 0;
            next = 5;
            break;
        case 5:
            screen->bar->disabled = 1;
            gOv015_MailScreen.fadeLength = 0x10000;
            gOv015_MailScreen.fade = 0x10000;
            next = 6;
            break;
        case 6:
            gOv015_MailScreen.fadeLength = 0x10000;
            gOv015_MailScreen.fade = 0x10000;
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
int Ov015_FadeMailOut(void) {
    Screen *screen = &gOv015_MailScreen;
    int done = 0;
    Oam *out;
    int counts[2] = { 0, 0 };
    int i;
    int level;
    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.banks[i].sprites);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.banks[i].sprites);
    }
    out = screen->banks[0].entries; /* inferred from the match: the original keeps no trace of this store */
    out = screen->banks[1].entries;
    counts[1] += Ov015_UpdateList(&screen->banks[1].sprites, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->banks[1].sprites, &out);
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
int Ov015_FinishMail(void) {
    Screen *screen = &gOv015_MailScreen;
    if (gOv015_MailScreen.file != 0) {
        Task_InvokeLocked(screen->file);
        Ov005_FreeTreeList(screen->list);
    }
    Ov005_FreeTree(screen->items);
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
int Ov015_RunMailScene(void) {
    Step step = gOv015_MailSteps[gSharedState.step];
    if (step != 0) {
        if (step() != 0) gSharedState.step++;
        return 0;
    }
    return 1;
}

int Ov015_RunSendMailScene(void) { return 0; }

/* The screen's destructor: destroys its two members that have one. */
Screen *Ov015_DestructMailScreen(Screen *screen) {
    Ov015_DestructCursor(&screen->cursor);
    Ov015_DestructButton(&screen->button);
    return screen;
}

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin
/* Construct the screen and register its destructor. */
void __sinit_ov015_021b5a28(void) {
    Ov015_ConstructButton(&gOv015_MailScreen.button);
    Ov015_ConstructCursor(&gOv015_MailScreen.cursor);
    __register_global_object(&gOv015_MailScreen, (void (*)(void *))Ov015_DestructMailScreen, &gOv015_MailScreenDestructor);
}
#pragma section INIT end
