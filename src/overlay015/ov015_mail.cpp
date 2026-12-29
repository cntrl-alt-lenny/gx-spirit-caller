/* The mail screen: the list of the messages, the text of the chosen one, and the way between them.
 *
 * Main keeps the last 80 messages, six bytes each: which one it is, who sent it, and whether the
 * player has seen it. The subjects and texts are in /Mail. The list is overlay 5's, a tree without
 * branches whose item n is message n, the newest one first.
 *
 * On the lower screen BG0 shows the list or a message and BG1 the title. A message is a picture as
 * high as its text; the map repeats every 32 rows of tiles, and while the text scrolls, the rows
 * that come into view are copied to video memory.
 *
 * C++ like the original: __sinit_ov015_021b5b40 constructs gOv015_MailScreen.screen and registers its
 * destructor. */
#include "game/card_files.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include <nitro/std.h>
#include <runtime/sinit.h>
#include <runtime/string_size.h>

extern "C" {
#include "game/ov015_core.h"
}

/* A message in the saved game. */
struct Mail {
    u16 message : 8;                /* its row in the files */
    u16 group : 8;                  /* always 0 */
    u16 unk2;                       /* likely the day it came, from SysWork_GetDay */
    u16 isNew : 1;                  /* until Mail_ClearDayMarks clears it for all of them */
    u16 opened : 1;
    u16 listed : 1;
    u16 sender : 7;                 /* a duelist, 0 for nobody */
    u16 : 6;
};

/* A row of the index file; sizes and offsets in bytes. */
struct MailIndex {
    int subjectOffset, subjectSize;
    int textOffset, textSize;
};

/* The open message as a picture with 256 colours. */
#define TEXT_WIDTH 26               /* tiles */
#define TILE_SIZE_256 64
struct MessagePicture {
    u16 width, height;              /* tiles */
    short rows[MAP_COLUMNS];        /* which row of the picture each row of the map holds */
    short y, oldY;                  /* how far it is scrolled, in pixels */
    u16 speed, heldFrames;          /* of scrolling with the keys */
    char *tiles;
};

/* The two pages come and go in turn. */
enum {
    PAGE_LIST_COMES = 1, PAGE_LIST, PAGE_LIST_GOES, PAGE_MESSAGE_COMES, PAGE_MESSAGE,
    PAGE_MESSAGE_GOES
};
/* Icons of a row: numbers in MailScreen.iconCells. */
enum { ICON_NEW, ICON_OPENED, ICON_CLOSED, ICONS };
#define ICONS_PER_ROW 2

struct MailScreen {
    int page;
    int chosen;                     /* the message under the cursor; only written after a touch */
    int fadeLength, fade;
    SpriteList spriteLists[2];      /* 0x010: upper and lower screen */
    RangeScrollBar *bar;            /* 0x848 */
    int listScroll;                 /* while a message is open */
    TouchButton button;             /* 0x850 */
    Tree *tree;
    TreeList *list;
    TreeFile *file;                 /* 0 when there are no messages */
    Cursor cursor;                  /* 0x880 */
    char unk8f8[0x58];
    AnimationControl control;       /* 0x950: set up, but not used */
    void *animationFile, *cellFile;
    AnimationBank *animationBank;   /* 0x984 */
    CellBank *cellBank;
    void *iconCells[ICONS];
    CellAnimation newIcon;          /* 0x998: "NEW" flashes */
    MessagePicture picture;         /* 0x9ec */
    CardFiles gameText;               /* 0xa3c: the first word is the language */
    MailIndex *index;               /* 0xa78 */
    char *subjects;
    int unka80;
    u32 redraw : 1;
    u32 findCursor : 1;             /* puts the cursor on the chosen message; never set */
    u32 back : 1;                   /* the button or B */
    u32 next : 1;                   /* A or a touch, or the end of a fade */
    u32 : 28;
};                                  /* 0xa88 bytes */

/* The entry of the screen in the list of destructors. It comes first, and mwccarm reaches the
 * screen through it. */
struct DestructorRecord {
    void *next;
    void (*destructor)(void *);
    void *object;
};
DestructorRecord gOv015_MailScreenDestructor;
Allocator gOv015_Allocator;
/* The screen is followed by padding to the overlay's 32-byte boundary. */
struct {
    MailScreen screen;
    u8 padding[20];
} gOv015_MailScreen;

/* Texts of the game. */
enum { TEXT_NO_MAIL = 0x6ff };

/* The list, in pixels. */
#define LIST_LEFT 12
#define LIST_TOP 36
#define LIST_BOTTOM 187
#define LIST_HEIGHT (LIST_BOTTOM - LIST_TOP)
#define BAR_X 228

#define SCREEN_FADE FRAMES(20)
#define PAGE_FADE FRAMES(16)
#define FULL_WEIGHT 31              /* of a layer that is mixed with others */

#define SET_PLANES(reg, planes) (reg) = ((reg) & ~PLANES_MASK) | PLANES(planes)

extern "C" {
extern struct {
    char pad00[0xa4];
    u16 count;
} data_0210694c;                    /* a part of the saved game: how many messages there are */
extern char gSave_Name[];        /* another one, Save.name */
extern int gGxDmaChannel;           /* the DMA channel for video memory; -1: copy without DMA */
extern char gOv015_LanguageMark[];                    /* "#" */

void *Memory_AllocForGroup(int size, int alignment, int group);      /* allocates */
char *STD_SearchString(char *text, const char *pattern);
/* An open file of game/file_system.h, which cannot be included here. */
#include "game/fs_file.h"
int File_Read(FsFile *file, void *dst, int length);      /* reads from a file */
Mail *Mail_Get(int index);                             /* message 0 is the newest one */
char *Duelist_GetShortName(int duelist);                           /* the first name */
/* The first only finds out where a text ends, for Text_GetEndPoint; the second draws it into tiles
 * with 256 colours. */
void Text_Measure(TextState *text, char *string, int x, int y, int size);
void Text_Draw8bpp(TextState *text, char *string, char *tiles, int x, int y, int size);
void Vram_BeginSubBgPaletteLoad(void);           /* before and after GXS_LoadBGExtPltt */
void Vram_EndSubBgPaletteLoad(void);

void Ov015_GetMailPath(char *path, int file);
void Ov015_LoadSubjects(MailIndex **index, char **subjects);
char *Ov015_GetSubject(int message);
int Ov015_ReadMessage(int message, void *dest);
int Ov015_GetListScrollMax(void);
int Ov015_InsertPlayerName(char *dest, char *src);
void Ov015_OpenMail(int id, char **tiles);
void Ov015_DrawNoMail(void);
void Ov015_CloseMail(char **tiles);
char *Ov015_GetMailRow(int id, int *newIcon, int *letterIcon);
void Ov015_OnReturnButton(int state);
void Ov015_OnRowTouched(int id, ScrollBarArea *row);
struct SoundEntry;
struct SoundEntry *Ov015_OnListScrolled(void);
int Ov015_UpdateList(SpriteManager *manager, Sprite **out);
void Ov015_ReadListKeys(void);
int Ov015_DrawList(SpriteManager *manager, Sprite **out);
int Ov015_UpdateMessage(SpriteManager *manager, Sprite **out);
void Ov015_ReadMessageKeys(void);
int Ov015_FadeLayerOut(int time);
int Ov015_FadeLayerIn(int time);
int Ov015_RunMailScene(void);
int Ov015_RunSendMailScene(void);
MailScreen *Ov015_DestructMailScreen(MailScreen *screen);
void __sinit_ov015_021b5b40(void);
}

/* The control register of a layer. The code reads it, changes one part and puts it together again,
 * so there must have been inline functions like these. */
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

static inline BgControl getSubBg0Control(void) {
    return *(volatile BgControl *)&REG_DB_BG0CNT;
}

static inline void setSubBg0Control(ScreenSize size, ColorMode color, ScreenBase screen,
    CharBase chars, ExtPalette ext) {
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & BGCNT_KEEP) | (size << 14) | (color << 7)
        | (screen << 8) | (chars << 2) | (ext << 13));
}

static inline void setSubBg0Offset(int x, int y) {
    REG_DB_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
}

/* Where the tiles and the maps of the main engine start, in steps of 0x10000. */
static inline void setCharOffset(int offset) {
    REG_DISPCNT = (REG_DISPCNT & ~0x07000000) | (offset << 24);
}

static inline void setScreenOffset(int offset) {
    REG_DISPCNT = (REG_DISPCNT & ~0x38000000) | (offset << 27);
}

struct ButtonCells { u16 ids[2]; };
struct LanguageValues { u16 values[LANGUAGES]; };
struct BarCells { u16 ids[BAR_CELLS]; };
struct TextColours { u16 colours[8]; char pad[16]; };

/* The constants of the file; mwccarm sorts them by size. The numbers of cells and animations are
 * those of /DataRoom/parts. */
static const ButtonCells gOv015_ButtonCells = { { 0, 1 } };
static const Area cursorArea = { 7, LIST_TOP, 224, LIST_BOTTOM };
static const TileArea wholeScreen = { 0, 0, 32, 24 };
static const TileArea titleArea = { 0, 1, 28, 2 };
static const Area listArea = { LIST_LEFT, LIST_TOP, 220, LIST_BOTTOM };
static const LanguageValues iconSpacing = { { 20, 20, 19, 20, 24, 24 } };
static const BarCells barCells = { { 2, 3, 4, 5, 6, 7 } };
/* Grey, blue, red, magenta, green, cyan, yellow and white. */
static const TextColours gOv015_TextColours = {
    { 0x4210, 0x7c00, 0x001f, 0x7c1f, 0x03e0, 0x7fe0, 0x03ff, 0x7fff }
};
/* The animation "NEW" in each language, and the cells of an open and a closed letter. */
static const u16 gOv015_ListIcons[LANGUAGES][ICONS] = {
    { 1, 50, 49 }, { 1, 50, 49 }, { 2, 50, 49 }, { 3, 50, 49 }, { 4, 50, 49 }, { 5, 50, 49 },
};
/* The letter of each language in the names of the files. */
static const char gOv015_LanguageLetters[8] = "JEGFIS";

/* Writes the name of a mail file, MAIL_FILE_..., in the language of the game to path. */
void Ov015_GetMailPath(char *path, int file) {
    STD_CopyString(path, gOv015_MailFiles[file]);
    *STD_SearchString(path, gOv015_LanguageMark) = gOv015_LanguageLetters[gSave.language];
}

/* Loads the index and the subjects. */
void Ov015_LoadSubjects(MailIndex **index, char **subjects) {
    char path[0x40];

    Ov015_GetMailPath(path, MAIL_FILE_INDEX);
    *index = (MailIndex *)File_Load(path, 4, 0);
    Ov015_GetMailPath(path, MAIL_FILE_SUBJECT);
    *subjects = (char *)File_Load(path, 4, 0);
}

/* The subject of a message, or 0 while the files are not loaded. */
char *Ov015_GetSubject(int message) {
    MailScreen *screen = &gOv015_MailScreen.screen;

    if (gOv015_MailScreen.screen.index == 0) {
        return 0;
    }
    if (screen->subjects == 0) {
        return 0;
    }
    /* The first word of row "message"; index[message].subjectOffset does not match. */
    return screen->subjects + ((int *)screen->index)[message * 4];
}

/* Reads the text of a message into dest and returns its size; without dest, only the size. */
int Ov015_ReadMessage(int message, void *dest) {
    char path[0x40];
    FsFile file;
    MailScreen *screen = &gOv015_MailScreen.screen;
    MailIndex *row;
    int offset, size;

    if (gOv015_MailScreen.screen.index == 0) {
        return 0;
    }
    row = &screen->index[message];
    offset = row->textOffset;
    size = row->textSize;
    if (dest == 0) {
        return size;
    }
    FS_InitFile(&file);
    Ov015_GetMailPath(path, MAIL_FILE_TEXT);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, offset, 0);
    DC_FlushRange(dest, 0x200);
    File_Read(&file, dest, size);
    FS_CloseFile(&file);
    return size;
}

/* How far the list scrolls: the part that does not fit, rounded up to whole rows. */
int Ov015_GetListScrollMax(void) {
    int rowHeight = Ov005_GetRowHeight(gOv015_MailScreen.screen.list);
    int rows = Ov005_CountShownItems(gOv015_MailScreen.screen.tree, 1);
    int max = rowHeight * rows - LIST_HEIGHT;

    if (max < 0) {
        max = 0;
    } else {
        max += rowHeight - max % rowHeight;
    }
    return max;
}

/* Copies src to dest with the player's name for each "^p" and returns the length; without dest,
 * only the length. In Japanese, a byte with the top bit is the first of two. */
int Ov015_InsertPlayerName(char *dest, char *src) {
    int length = 0;
    char c = *src;

    while (c != 0) {
        if (gSave.language == LANGUAGE_JAPANESE && (c & 0x80)) {
            if (dest != 0) {
                dest[0] = c;
                dest[1] = src[1];
                dest += 2;
            }
            src += 2;
            length += 2;
        } else if (c == '^') {
            if (src[1] == 'p') {
                int nameLength = Strlen(gSave_Name);

                if (dest != 0) {
                    STD_CopyString(dest, gSave_Name);
                    dest += nameLength;
                }
                length += nameLength;
                src += 2;
            } else {
                if (dest != 0) {
                    *dest++ = c;
                }
                src += 1;
                length += 1;
            }
        } else {
            if (dest != 0) {
                *dest++ = c;
            }
            src += 1;
            length += 1;
        }
        c = *src;
    }
    return length;
}

/* Draws message "id" into a new picture, *tiles, and shows its first rows in place of the list:
 * the subject, the text, and at the right the name of the sender. */
void Ov015_OpenMail(int id, char **tiles) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    Mail *mail;
    void *vram;
    char *source;
    char *text;
    int senderX;
    char *subject;
    int width, used, i;
    char *sender;
    int length, size;
    int x, y;
    TileArea area;

    mail = Mail_Get(id - 1);
    Ov005_GetItemGroup(gOv015_MailScreen.screen.tree, id);
    vram = Vram_GetBankBaseCD();
    subject = Ov015_GetMailRow(id, 0, 0);
    length = Ov015_ReadMessage(mail->message, 0);
    source = (char *)Memory_AllocForGroup(length, 4, 0);
    Fill32(0, source, length);
    Ov015_ReadMessage(mail->message, source);
    CardData_SetWork(&gOv015_MailScreen.screen.gameText);
    gOv015_MailScreen.screen.gameText.language = gSave.language;
    gOv015_MailScreen.screen.picture.width = TEXT_WIDTH;
    size = Ov015_InsertPlayerName(0, source);
    text = (char *)Memory_AllocForGroup(size + 1, 4, 0);
    MI_CpuFill8(text, 0, size + 1);
    Ov015_InsertPlayerName(text, source);
    {
        BgControl control = getSubBg0Control();

        Ov015_ClearTiles(SUB_BG0, 0, 0x800);
        control.colorMode = COLOR_256;
        setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
            (ScreenBase)control.screenBase, (CharBase)control.charBase,
            (ExtPalette)control.extPalette);
    }
    setSubBg0Offset(0, -LIST_TOP);

    /* How high does it get? */
    Text_InitArea(&gTextState, gOv015_MailScreen.screen.picture.width, 0x100);
    Text_SetLanguage(gSave.language);
    Text_Measure(&gTextState, subject, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_Measure(&gTextState, text, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (mail->sender != 0) {
        sender = Duelist_GetShortName(mail->sender);
        used = Text_GetWidth(sender, 12);
        width = screen->picture.width * 8;
        senderX = used < width - 3 ? width - used - 2 : 4;
        Text_Measure(&gTextState, sender, senderX, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
    }
    screen->picture.height = (y + 21) >> 3;
    if (*tiles != 0) {
        Memory_FreeBlock(*tiles);
        *tiles = 0;
    }
    used = (screen->picture.width * screen->picture.height) * TILE_SIZE_256;
    *tiles = (char *)Memory_AllocForGroup(used, 4, 0);
    Fill32(0, *tiles, used);

    Text_InitArea(&gTextState, screen->picture.width, screen->picture.height);
    Text_SetColours(12, 1);
    Text_Draw8bpp(&gTextState, subject, *tiles, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_SetColours(15, 1);
    Text_Draw8bpp(&gTextState, text, *tiles, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (x <= 4) {
        used = y;
    } else {
        used = y + 14;
    }
    if (mail->sender != 0) {
        sender = Duelist_GetShortName(mail->sender);
        Text_Draw8bpp(&gTextState, sender, *tiles, senderX, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
        if (x <= 4) {
            used = y;
        } else {
            used = y + 12;
        }
    }
    Memory_FreeBlock(text);

    for (i = 0; i < MAP_COLUMNS; i++) {
        screen->picture.rows[i] = -1;
    }
    screen->picture.y = 0;
    screen->picture.oldY = 0;
    y = used - LIST_HEIGHT;
    if (y > 0) {
        Ov015_SetScrollRange(screen->bar, 0, y);
    } else {
        Ov015_SetScrollRange(screen->bar, 0, 0);
    }
    Ov015_SetScrollValue(screen->bar, 0);
    screen->picture.speed = 1;
    screen->picture.heldFrames = 0;

    /* Tile 0 stays empty. */
    Fill32(0, vram, TILE_SIZE_256);
    Copy32(*tiles, (char *)vram + TILE_SIZE_256, screen->picture.width << 11);
    Ov015_ClearMap(SUB_BG0);
    area.x = 1;
    area.y = 0;
    area.width = screen->picture.width;
    area.height = screen->picture.height >= 32 ? 32 : screen->picture.height;
    Ov015_WriteMap(SUB_BG0, &area, 1, 0);
    for (i = 0; i < area.height; i++) {
        screen->picture.rows[i] = i;
    }
    Memory_FreeBlock(source);
}

/* Writes "You have no mail." in the place of the list. */
void Ov015_DrawNoMail(void) {
    char *text = GameText_Get(TEXT_NO_MAIL);
    int x = Text_GetWidth(text, 14);
    TileArea area = wholeScreen;
    char *tiles = (char *)Vram_GetBankBaseCD();

    Text_InitArea(&gTextState, area.width, area.height);
    Fill32(0, tiles, (area.width * area.height + 1) * TILE_SIZE);
    if (x >= 206) {
        x = 16;
    } else {
        x = ((208 - x) >> 1) + LIST_LEFT;
    }
    Text_SetColours(15, 1);
    Text_DrawWithOutline(&gTextState, text, tiles + TILE_SIZE, x, 104, 14);
    Ov015_WriteMap(SUB_BG0, &area, 1, 15);
}

/* Frees the picture of the message and gives the layer back to the list. */
void Ov015_CloseMail(char **tiles) {
    BgControl control = getSubBg0Control();
    MailScreen *screen = &gOv015_MailScreen.screen;

    if (*tiles != 0) {
        Memory_FreeBlock(*tiles);
        *tiles = 0;
    }
    control.colorMode = COLOR_16;
    setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
        (ScreenBase)control.screenBase, (CharBase)control.charBase,
        (ExtPalette)control.extPalette);
    screen->redraw = 1;
    Ov005_ReadTreeRows(screen->list);
}

/* What the list shows for message "id": the subject and two icons. */
char *Ov015_GetMailRow(int id, int *newIcon, int *letterIcon) {
    Mail *mail;
    char *subject;

    Ov005_GetItemValue(gOv015_MailScreen.screen.tree, id);
    Ov005_GetItemGroup(gOv015_MailScreen.screen.tree, id);
    if (id == 0) {
        return 0;
    }
    mail = Mail_Get(id - 1);
    subject = Ov015_GetSubject(mail->message);
    if (newIcon) {
        if (mail->isNew == 1) {
            *newIcon = ICON_NEW;
        } else {
            *newIcon = NO_ICON;
        }
    }
    if (letterIcon) {
        if (mail->opened == 1) {
            *letterIcon = ICON_OPENED;
        } else {
            *letterIcon = ICON_CLOSED;
        }
    }
    return subject;
}

void Ov015_OnReturnButton(int state) {
    gOv015_MailScreen.screen.back = 1;
}

/* A touch of a row that is wholly on the screen: chooses it, or opens it if it is chosen. */
void Ov015_OnRowTouched(int id, ScrollBarArea *row) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int rowHeight = Ov005_GetRowHeight(gOv015_MailScreen.screen.list);
    int index = 0;

    if (rowHeight > 0) {
        index = (row->top - LIST_TOP) / rowHeight;
    }
    if (screen->page != PAGE_LIST) {
        return;
    }
    if (row->bottom - row->top < rowHeight) {
        return;
    }
    if (index == screen->cursor.row) {
        screen->next = 1;
    } else {
        Ov015_SetCursorRow(&screen->cursor, index);
        screen->chosen = id;
        PLAY_SOUND(SOUND_CURSOR);
    }
}

struct SoundEntry *Ov015_OnListScrolled(void) {
    return PLAY_SOUND(SOUND_CURSOR);
}

/* Moves and draws the list, its scroll bar and the cursor. Except while the player moves the
 * scroll bar, the list stops at whole rows. Returns the number of sprites, like the next ones. */
int Ov015_UpdateList(SpriteManager *manager, Sprite **out) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int used = 0;
    int target, height, rest;
    int x, y;

    if (gOv015_MailScreen.screen.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        target = Ov015_GetScrollValue(screen->bar);
        if (screen->bar->base.action != SCROLL_NONE) {
            screen->redraw = 1;
        } else if (screen->list->direction == LIST_STILL) {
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
        rest = Ov005_UpdateTreeList(screen->list, ONE_FRAME, manager, out);
        used += screen->list->spriteCount;
        if (rest == 1) {
            Ov005_GetTreeListPosition(screen->list, &x, &y);
            Ov015_SetScrollValue(screen->bar, y);
            screen->redraw = 1;
        }
        if (screen->findCursor == 1 && !screen->redraw) {
            height = Ov005_GetVisibleRowCount(screen->list);
            for (target = 0; target < height; target++) {
                if (screen->chosen == Ov005_GetItemInRow(screen->list, target)) {
                    Ov015_SetCursorRow(&screen->cursor, target);
                    break;
                }
            }
            screen->findCursor = 0;
        }
        Ov015_SetCursorRange(&screen->cursor, 0, Ov005_CountShownItems(screen->tree, 1) - 1);
        used += Ov015_UpdateCursor(&screen->cursor, ONE_FRAME, manager, out);
    }
    return used;
}

/* The keys while the list is shown. At the ends of the window, up and down move the list. */
void Ov015_ReadListKeys(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int keys;

    if (gOv015_MailScreen.screen.file != 0) {
        if (!(screen->cursor.state == CURSOR_STILL && screen->list->direction == LIST_STILL)) {
            return;
        }
        keys = gKeys.pressed;
        if (keys & KEY_B) {
            screen->back = 1;
            return;
        }
        if (keys & KEY_A) {
            screen->next = 1;
            return;
        }
        keys = gKeys.repeated;
        if (keys & KEY_UP) {
            if (screen->cursor.row >= 0) {
                if (Ov015_MoveCursorUp(&screen->cursor)) {
                    return;
                }
                Ov005_ScrollTreeListUp(screen->list, FRAMES(8));
                return;
            }
        }
        if (keys & KEY_DOWN) {
            int row = screen->cursor.row;

            if (row < Ov005_CountShownItems(screen->tree, 1) - 1) {
                if (Ov015_MoveCursorDown(&screen->cursor)) {
                    return;
                }
                Ov005_ScrollTreeListDown(screen->list, FRAMES(8));
            }
        }
    } else {
        if (gKeys.pressed & KEY_B) {
            screen->back = 1;
        }
    }
}

/* Draws the list while it goes: without the cursor, and it does not scroll with the bar. */
int Ov015_DrawList(SpriteManager *manager, Sprite **out) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int used = 0;

    if (gOv015_MailScreen.screen.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            Ov005_DrawTreeList(screen->list);
            Ov005_WriteTreeListMap(screen->list);
        }
        Ov005_UpdateTreeList(screen->list, ONE_FRAME, manager, out);
        used += screen->list->spriteCount;
    }
    return used;
}

/* The row of the picture in row i of the screen. It needs the casts: plain forms do not match. */
#define ROW ((int)((u32)i + (y >> 3)))
#define ROWS_ON_SCREEN 20

/* Scrolls the message and copies the rows of tiles that came into view. */
int Ov015_UpdateMessage(SpriteManager *manager, Sprite **out) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int used = 0;
    int oldY, i, y, slot;
    char *tiles;
    char *vram;

    setSubBg0Offset(0, gOv015_MailScreen.screen.picture.y - LIST_TOP);
    if (Ov015_CanScroll(gOv015_MailScreen.screen.bar) == 1) {
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        oldY = screen->picture.y;
        if (oldY != Ov015_GetScrollValue(screen->bar)) {
            screen->picture.oldY = oldY;
            screen->picture.y = Ov015_GetScrollValue(screen->bar);
        }
    }
    y = screen->picture.y;
    if (screen->picture.oldY != y) {
        i = 0;
        while (1) {
            if (ROW > screen->picture.height) {
                break;
            }
            slot = (u32)ROW & 31;
            if (ROW != screen->picture.rows[slot]) {
                tiles = screen->picture.tiles;
                vram = (char *)Vram_GetBankBaseCD();
                Copy32(tiles + (screen->picture.width * ROW << 6),
                    vram + ((screen->picture.width * (ROW & 31) << 6) + TILE_SIZE_256),
                    screen->picture.width << 6);
                screen->picture.rows[slot] = ROW;
            }
            if (++i >= ROWS_ON_SCREEN) {
                break;
            }
        }
    }
    return used;
}

/* The keys while a message is shown. Scrolling gets faster, up to 14 pixels a frame, as long as up
 * or down is held. */
void Ov015_ReadMessageKeys(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int min = Ov015_GetScrollMin(gOv015_MailScreen.screen.bar);
    int max = Ov015_GetScrollMax(gOv015_MailScreen.screen.bar);
    int moved = 0;

    if (max < 0) {
        max = 0;
    }
    if (gKeys.pressed & KEY_B) {
        screen->back = 1;
    } else {
        u32 keys = gKeys.held;

        if ((keys & KEY_UP) && screen->picture.y > min) {
            screen->picture.y -= screen->picture.speed;
            moved = 1;
            if (screen->picture.y < min) {
                screen->picture.y = min;
            }
            screen->picture.heldFrames++;
        } else if ((keys & KEY_DOWN) && screen->picture.y < max) {
            screen->picture.y += screen->picture.speed;
            if (screen->picture.y > max) {
                screen->picture.y = max;
            }
            screen->picture.heldFrames++;
            moved = 1;
        } else {
            screen->picture.speed = 1;
            screen->picture.heldFrames = 0;
        }
    }
    if (screen->picture.heldFrames > 10) {
        int speed = screen->picture.speed;

        screen->picture.heldFrames = 0;
        screen->picture.speed = speed + 1;
        if (screen->picture.speed > 14) {
            screen->picture.speed = 14;
        }
    }
    if (moved == 1) {
        Ov015_SetScrollValue(screen->bar, screen->picture.y);
    }
}

/* Fades BG0 and the sprites of the lower screen into the background, BG3; 1 at the end. */
int Ov015_FadeLayerOut(int time) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int fade = gOv015_MailScreen.screen.fade - time;

    gOv015_MailScreen.screen.fade = fade;
    if (fade < 0) {
        screen->fade = 0;
    }
    {
        int weight = screen->fade * FULL_WEIGHT / screen->fadeLength;

        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, weight,
            FULL_WEIGHT - weight);
    }
    if (screen->fade == 0) {
        screen->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* The other way round. */
int Ov015_FadeLayerIn(int time) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int fade = gOv015_MailScreen.screen.fade - time;

    gOv015_MailScreen.screen.fade = fade;
    if (fade < 0) {
        screen->fade = 0;
    }
    {
        int weight = screen->fade * FULL_WEIGHT / screen->fadeLength;

        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3,
            FULL_WEIGHT - weight, weight);
    }
    if (screen->fade != 0) {
        return 0;
    }
    REG_DB_BLDCNT = 0;
    screen->fadeLength = 0;
    return 1;
}

/* Clears everything, sets both screens up and makes the list. */
int Ov015_StartMail(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int i, count;
    Mail *mail;

    Fill32(0, screen, sizeof(MailScreen));
    NNS_FndInitAllocatorForExpHeap(&gOv015_Allocator, gMemoryState.heap, 4);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    NNS_G2dInitAnimCtrl(&gOv015_MailScreen.screen.control);
    Text_LoadHalfWidthFonts(15);
    Ov015_InitSpriteProxies();
    REG_POWCNT1 |= LCD_SWAP;

    MIi_CpuClearFast(ATTR0_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_A);
    setCharOffset(0);
    setScreenOffset(0);
    GX_SetBankForOBJ(VRAM_E | VRAM_F);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetGraphicsMode(1, 0, 0);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | (BG_MAP(7) | BG_256_COLOURS | BG_TILES(1));
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | 0x10;
    SpriteList_Create(ENGINE_MAIN);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv015_MailScreen.screen.spriteLists[0].manager, 0, 128, 0);

    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_MAP(13) | BG_TILES(4));
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(15) | BG_TILES(0));
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    SpriteList_Create(ENGINE_SUB);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv015_MailScreen.screen.spriteLists[1].manager, 0, 128, 1);

    Ov015_LoadSubjects(&gOv015_MailScreen.screen.index, &gOv015_MailScreen.screen.subjects);
    gOv015_MailScreen.screen.bar = &gOv015_ScrollBar;
    Ov015_ClearScrollBar(&gOv015_ScrollBar);
    Ov015_ClearButton(&gOv015_MailScreen.screen.button);
    gOv015_MailScreen.screen.tree = &gOv005_Tree;
    gOv015_MailScreen.screen.list = &gOv005_TreeList;
    Ov005_ClearTree(&gOv005_Tree);
    count = data_0210694c.count;
    if (count > 0) {
        screen->file = Ov005_MakeFlatTree(screen->tree, count);
        for (i = 1; i <= count; i++) {
            mail = Mail_Get(i - 1);
            Ov005_SetItemValue(screen->tree, i, mail->message, mail->group);
            Ov005_SetItemState(screen->tree, i, ITEM_SHOWN);
            if (mail->isNew == 1) {
                Ov005_SetItemState(screen->tree, i, ITEM_NEW);
            }
            mail->listed = 1;
        }
    } else {
        screen->file = 0;
    }
    if (screen->file != 0) {
        Area area = listArea;

        Ov005_InitTreeList(screen->list, screen->tree, &area, 0, 15, Ov015_GetMailRow);
        screen->list->levels = 1;
        Ov005_SetTouchCallback(screen->list, Ov015_OnRowTouched);
        Ov005_SetScrollCallback(screen->list, Ov015_OnListScrolled);
    }
    return 1;
}

/* Loads the pictures, places scroll bar, button and cursor, and draws both screens. */
int Ov015_LoadMailGraphics(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int oldChannel;
    int i, j;

    Ov015_LoadSpriteGraphics(VRAM_2D_SUB, 0, 0);
    Ov015_LoadSpriteBanks(&gOv015_MailScreen.screen.animationFile, &gOv015_MailScreen.screen.cellFile,
        &gOv015_MailScreen.screen.animationBank, &gOv015_MailScreen.screen.cellBank);
    if (gOv015_MailScreen.screen.file != 0) {
        for (i = 0; i < ICONS; i++) {
            switch (i) {
            case ICON_NEW:
                NNS_G2dInitCellAnimation(&screen->newIcon,
                    NNS_G2dGetAnimSequenceByIdx(screen->animationBank,
                        gOv015_ListIcons[gSave.language][i]),
                    screen->cellBank);
                NNS_G2dSetCellAnimationSpeed(&screen->newIcon, FX(1));
                screen->newIcon.control.active = 1;
                screen->iconCells[i] = screen->newIcon.cell;
                break;
            default:
                screen->iconCells[i] = NNS_G2dGetCellDataByIdx(screen->cellBank,
                    gOv015_ListIcons[gSave.language][i]);
                break;
            }
        }
        {
            LanguageValues spacing = iconSpacing;

            Ov005_SetTreeListIcons(screen->list, ICONS_PER_ROW, screen->iconCells,
                screen->animationBank, screen->cellBank);
            screen->list->iconSpacing = spacing.values[gSave.language];
        }
    }
    if (screen->file != 0) {
        BarCells cells = barCells;

        Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_BACK, BAR_X, 35);
        Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_ON, BAR_X, 164);
        Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_TRACK, BAR_X, 35);
        Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
        Ov015_SetScrollPage(screen->bar, LIST_HEIGHT);
        Ov015_SetScrollBarCells(screen->bar, screen->cellBank, cells.ids);
    }
    {
        ButtonCells cells = gOv015_ButtonCells;

        Ov015_SetButtonCells(&screen->button, screen->cellBank, cells.ids);
    }
    Ov015_SetButtonArea(&screen->button, BAR_X, 4, 24, 24);
    Ov015_SetButtonCallback(&screen->button, Ov015_OnReturnButton, CALL_ON_RELEASE);
    Ov015_SetButtonKind(&screen->button, BUTTON_PUSH);
    if (screen->file != 0) {
        Area area = cursorArea;

        Ov015_InitCursor(&screen->cursor, screen->animationBank, screen->cellBank);
        Ov015_SetCursorArea(&screen->cursor, &area);
        screen->cursor.disabled = 0;
    }
    Ov015_LoadBackground(MAIN_BG3, 1, BG_FILE_MAIL);
    if (screen->file != 0) {
        Ov005_ReadTreeRows(screen->list);
        Ov005_DrawTreeList(screen->list);
        Ov005_WriteTreeListMap(screen->list);
    } else {
        Ov015_DrawNoMail();
    }
    {
        TileArea area = titleArea;

        Ov015_DrawTitle(TITLE_MAIL, SUB_BG1, &area, 1, 1);
    }

    /* The same picture on two layers: BG2 covers what the list has outside its window. */
    Ov015_LoadBackground(SUB_BG2, 1, BG_FILE_NORMAL);
    Ov015_LoadBackground(SUB_BG3, 1, BG_FILE_NORMAL);
    REG_DB_WININ = (REG_DB_WININ & ~0x3f)
        | (PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ | WINDOW_EFFECTS);
    REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f)
        | (PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = WINDOW_LIMITS(LIST_TOP, LIST_BOTTOM);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    Palette_MakeGradient(DB_BG_PALETTE(1), 0x3ff, 0x1f);
    if (screen->file == 0) {
        Palette_MakeGradient(DB_BG_PALETTE(15), 0x7fff, 0x421);
    }
    {
        u16 palette[16];
        TextColours texts = gOv015_TextColours;

        oldChannel = gGxDmaChannel;
        gGxDmaChannel = -1;
        Vram_BeginSubBgPaletteLoad();
        for (j = 0; j < 8; j++) {
            Palette_MakeGradient(palette, texts.colours[j], 0);
            DC_FlushRange(palette, PALETTE_SIZE);
            GXS_LoadBGExtPltt(palette, 0x100 + j * PALETTE_SIZE, PALETTE_SIZE);
        }
    }
    Vram_EndSubBgPaletteLoad();
    gGxDmaChannel = oldChannel;

    gOv015_MailScreen.screen.fadeLength = SCREEN_FADE;
    gOv015_MailScreen.screen.fade = SCREEN_FADE;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    screen->bar->disabled = 1;
    screen->cursor.disabled = 1;
    return 1;
}

/* Both screens come out of black. */
int Ov015_FadeMailIn(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int done = 0;
    Sprite *out;
    int counts[2] = { 0, 0 };
    int i;
    int brightness;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.screen.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.screen.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }
    SET_PLANES(REG_DISPCNT, PLANE_BG3 | PLANE_OBJ);
    SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;

    screen->fade -= ONE_FRAME;
    if (screen->fade < 0) {
        screen->fade = 0;
    }
    brightness = -(screen->fade * 16) / screen->fadeLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (screen->fade == 0) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
        screen->bar->disabled = 0;
        screen->cursor.disabled = 0;
        screen->page = PAGE_LIST;
        done = 1;
    }
    return done;
}

/* Runs until the player leaves the list: drawing, keys, and the way from page to page. */
int Ov015_UpdateMail(void) {
    int left = 0;
    MailScreen *screen = &gOv015_MailScreen.screen;
    int nextPage = gOv015_MailScreen.screen.page;
    int i;
    Sprite *out;
    int counts[2] = { 0, 0 };

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.screen.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.screen.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    switch (screen->page) {
    case PAGE_LIST:
        counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
        break;
    case PAGE_LIST_GOES:
        if (Ov015_FadeLayerOut(ONE_FRAME) == 1) {
            int id = Ov005_GetItemInRow(screen->list, screen->cursor.row);
            Mail *mail = Mail_Get(id - 1);

            screen->listScroll = Ov015_GetScrollValue(screen->bar);
            mail->opened = 1;
            mail->listed = 1;
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
            Ov015_OpenMail(id, &screen->picture.tiles);
            counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_DrawList(&screen->spriteLists[1].manager, &out);
        }
        break;
    case PAGE_MESSAGE_COMES:
        SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
        counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        if (Ov015_FadeLayerIn(ONE_FRAME) == 1) {
            screen->next = 1;
        }
        break;
    case PAGE_MESSAGE:
        counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        break;
    case PAGE_MESSAGE_GOES:
        if (Ov015_FadeLayerOut(ONE_FRAME) == 1) {
            Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
            Ov015_SetScrollValue(screen->bar, screen->listScroll);
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
            Ov015_CloseMail(&screen->picture.tiles);
            counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        }
        break;
    case PAGE_LIST_COMES:
        SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
        counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
        if (Ov015_FadeLayerIn(ONE_FRAME) == 1) {
            screen->next = 1;
        }
        break;
    }
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }

    if (Touch_IsHeld() == 0) {
        switch (screen->page) {
        case PAGE_LIST:
            Ov015_ReadListKeys();
            break;
        case PAGE_MESSAGE:
            Ov015_ReadMessageKeys();
            break;
        }
    }
    if (screen->back == 1) {
        screen->back = 0;
        switch (screen->page) {
        case PAGE_LIST:
            screen->page = PAGE_LIST_GOES;
            PLAY_SOUND(SOUND_RETURN);
            left = 1;
            gOv015_MailScreen.screen.fade = gOv015_MailScreen.screen.fadeLength = SCREEN_FADE;
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            break;
        case PAGE_MESSAGE:
            PLAY_SOUND(SOUND_RETURN);
            screen->next = 1;
            break;
        }
    }
    if (screen->next == 1) {
        screen->next = 0;
        switch (screen->page) {
        case PAGE_LIST:
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            PLAY_SOUND(SOUND_DECIDE);
            gOv015_MailScreen.screen.fadeLength = PAGE_FADE;
            gOv015_MailScreen.screen.fade = PAGE_FADE;
            nextPage = PAGE_LIST_GOES;
            break;
        case PAGE_LIST_GOES:
            gOv015_MailScreen.screen.fadeLength = PAGE_FADE;
            gOv015_MailScreen.screen.fade = PAGE_FADE;
            nextPage = PAGE_MESSAGE_COMES;
            break;
        case PAGE_MESSAGE_COMES:
            screen->bar->disabled = 0;
            nextPage = PAGE_MESSAGE;
            break;
        case PAGE_MESSAGE:
            screen->bar->disabled = 1;
            gOv015_MailScreen.screen.fadeLength = PAGE_FADE;
            gOv015_MailScreen.screen.fade = PAGE_FADE;
            nextPage = PAGE_MESSAGE_GOES;
            break;
        case PAGE_MESSAGE_GOES:
            gOv015_MailScreen.screen.fadeLength = PAGE_FADE;
            gOv015_MailScreen.screen.fade = PAGE_FADE;
            nextPage = PAGE_LIST_COMES;
            break;
        case PAGE_LIST_COMES:
            screen->bar->disabled = 0;
            screen->cursor.disabled = 0;
            nextPage = PAGE_LIST;
            break;
        }
    }
    if (screen->file != 0) {
        NNS_G2dTickCellAnimation(&screen->newIcon, ONE_FRAME);
        screen->iconCells[ICON_NEW] = screen->newIcon.cell;
    }
    screen->page = nextPage;
    return left;
}

/* Both screens go to black. */
int Ov015_FadeMailOut(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;
    int done = 0;
    Sprite *out;
    int counts[2] = { 0, 0 };
    int i;
    int brightness;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&gOv015_MailScreen.screen.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&gOv015_MailScreen.screen.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }
    screen->fade -= ONE_FRAME;
    if (screen->fade < 0) {
        screen->fade = 0;
    }
    brightness = -16 - -(screen->fade * 16) / screen->fadeLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (screen->fade == 0) {
        SET_PLANES(REG_DISPCNT, 0);
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
        SET_PLANES(REG_DB_DISPCNT, 0);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
        done = 1;
    }
    return done;
}

/* Frees the list and the files. */
int Ov015_FinishMail(void) {
    MailScreen *screen = &gOv015_MailScreen.screen;

    if (gOv015_MailScreen.screen.file != 0) {
        Memory_FreeBlock(screen->file);
        Ov005_FreeTreeList(screen->list);
    }
    Ov005_FreeTree(screen->tree);
    if (screen->index != 0) {
        Memory_Free(screen->index);
        screen->index = 0;
    }
    if (screen->subjects != 0) {
        Memory_Free(screen->subjects);
        screen->subjects = 0;
    }
    return 1;
}

/* Runs the current step; returns 1 after the last one. */
int Ov015_RunMailScene(void) {
    SceneStep step = gOv015_MailSteps[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}

/* The table of scenes calls it "send mail". There is nothing behind it. */
int Ov015_RunSendMailScene(void) {
    return 0;
}

/* Destroys the two members that have a destructor. */
MailScreen *Ov015_DestructMailScreen(MailScreen *screen) {
    Ov015_DestructCursor(&screen->cursor);
    Ov015_DestructButton(&screen->button);
    return screen;
}

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

/* Constructs the screen when the overlay is loaded and registers its destructor. */
void __sinit_ov015_021b5b40(void) {
    Ov015_ConstructButton(&gOv015_MailScreen.screen.button);
    Ov015_ConstructCursor(&gOv015_MailScreen.screen.cursor);
    __register_global_object(&gOv015_MailScreen.screen, (void (*)(void *))Ov015_DestructMailScreen,
        &gOv015_MailScreenDestructor);
}

#pragma section INIT end
