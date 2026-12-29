#include "../game/data_strings.h"

/* The tutorial: the list of its texts, the chosen text, and the way between them.
 *
 * /DataRoom/tutotree.bin has the items of the list. The group of an item holds two numbers. The
 * upper half is the row of the item in the files TUTO_Indx, TUTO_Name and TUTO_Text: where its name
 * and its text are. The lower half is a card when it is 4000 or more; then the player must have
 * that card to see the text, and the upper screen shows it beside the text. (Small numbers are
 * other conditions, which Tutorial_ListShown looks at.) Headings have a value instead: a text of the
 * game.
 *
 * On the lower screen BG0 shows the list or a text and BG1 the title. A text is a picture as high
 * as it needs; the map repeats every 32 rows of tiles, and while the text scrolls, the rows that
 * come into view are copied to video memory. The list and the text fade into each other, with a
 * mosaic that gets coarser and finer again.
 *
 * The four variables belong to this file: the functions reach the members of gOv010_Tutorial by
 * their distance from the first variable, which mwccarm only does for variables that the file
 * defines. */
#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include <nitro/std.h>
#include <runtime/string_size.h>

#include "../game/ov010_core.h"

/* The open text as a picture with 256 colours. */
#define TEXT_WIDTH 26               /* tiles */
#define TILE_SIZE_256 64
typedef struct {
    char *tiles;
    u16 width, height;              /* tiles */
    short rows[MAP_COLUMNS];        /* which row of the picture each row of the map holds */
    short y, oldY;                  /* how far it is scrolled, in pixels */
    u16 speed, heldFrames;          /* of scrolling with the keys */
} TextPicture;

/* The two pages come and go in turn. */
enum {
    PAGE_LIST_COMES = 1, PAGE_LIST, PAGE_LIST_GOES, PAGE_TEXT_COMES, PAGE_TEXT, PAGE_TEXT_GOES
};
/* Icons of a row: numbers in Tutorial.iconCells. */
enum { ICON_OPEN, ICON_CLOSED, ICON_NEW, ICONS };

typedef struct Tutorial {
    int chosen;                     /* the item where the cursor goes when the list is drawn */
    int page;
    int fade, fadeLength;
    SpriteManager sprites;          /* 0x10 */
    RangeScrollBar *bar;
    int listScroll;                 /* while a text is open */
    TouchButton returnButton;       /* 0x34 */
    TouchButton cardButton;         /* 0x58: more of the card's text */
    Tree *tree;
    TreeList *list;
    Cursor cursor;                  /* 0x84 */
    int unkfc[22];
    void *animationFile, *cellFile; /* 0x154 */
    AnimationBank *animationBank;
    CellBank *cellBank;
    char *headings;                 /* 0x164: texts of the game, at gOv010_HeadingOffsets */
    int *nameOffsets;
    char *names;                    /* those of TUTO_Name */
    TextPicture text;               /* 0x170 */
    void *iconCells[ICONS];
    CellAnimation newIcon;          /* 0x1cc: "NEW" flashes */
    struct {
        u32 redraw : 1;
        u32 findCursor : 1;         /* puts the cursor on the chosen item */
        u32 back : 1;               /* the button or B */
        u32 nextCardText : 1;       /* the other button or Y */
        u32 confirm : 1;            /* A or a touch */
        u32 cardLoading : 1;        /* its text is still being drawn */
        u32 cardShown : 1;
        u32 : 25;
    } flags;                        /* 0x220 */
} Tutorial;                         /* 0x224 bytes */

typedef struct {
    u16 priority : 2, charBase : 4, mosaic : 1, colours256 : 1, screenBase : 5, highSlot : 1,
        size : 2;
} BgControl;                        /* what BGCNT holds */

typedef struct { u16 cells[2]; } ButtonCells;
typedef struct { u16 cells[BAR_CELLS]; } BarCells;
typedef struct {
    u16 pairs[32];                  /* the last and the first colour of a palette for texts */
} TextColours;

/* What the beginning of a text's buffer holds before the text itself: a part of its index row. */
typedef struct {
    int offset, size;
} TextPlace;
/* The index file: 16 bytes for each text, the place of its name and the place of itself. */
#define INDEX_ROW 16
enum { KIND_NAME, KIND_TEXT };

#include "game/fs_file.h"
typedef FsFile File;

/* Texts of the game that are headings. */
#define FIRST_HEADING 0x28a
#define HEADINGS 40

#define FIRST_CARD 4000
#define LEVELS 4                    /* how deep the tree may be */
#define BLEND_TOTAL 16              /* the weight of a layer and the one behind it together */
#define MAX_MOSAIC 15

extern int gGxDmaChannel;           /* the DMA channel for video memory; -1: copy without DMA */

extern char *STD_SearchString(char *text, const char *pattern);
extern int File_Read(struct FsFile *file, void *dst, int length);     /* reads from a file */
/* Finds out what may be in the list, and what the player has read. */
extern void Tutorial_ListShown(u32 *shown, u32 *read);
/* The first only finds out where a text ends, for Text_GetEndPoint; the second draws it into tiles
 * with 256 colours. */
extern void Text_Measure(TextState *text, char *string, int x, int y, int size);
extern void Text_Draw8bpp(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Vram_BeginSubBgPaletteLoad(void);    /* before and after GXS_LoadBGExtPltt */
extern void Vram_EndSubBgPaletteLoad(void);

static const TileArea titleArea = { 0, 1, 28, 2 };
static const BarCells barCells = { {
    CELL_BAR_BACK, CELL_BAR_BACK_TOUCHED, CELL_BAR_ON, CELL_BAR_ON_TOUCHED, CELL_BAR_THUMB,
    CELL_BAR_THUMB_TOUCHED,
} };
static const ButtonCells cardButtonCells = { { CELL_CARD_PAGE, CELL_CARD_PAGE_TOUCHED } };
static const ButtonCells returnButtonCells = { { CELL_RETURN, CELL_RETURN_TOUCHED } };
static const Area listArea = { LIST_LEFT, LIST_TOP, 220, LIST_BOTTOM };
static const Area cursorArea = { 7, LIST_TOP, 224, LIST_BOTTOM };
/* In the order of ICON_...; the last one is an animation. */
static const u16 listIcons[LANGUAGES][ICONS] = {
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW },
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW },
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW_GERMAN },
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW_FRENCH },
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW_ITALIAN },
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, ANIMATION_NEW_SPANISH },
};
/* Orange, yellow, cyan, green, magenta, light red, light blue and white, each from
 * a dark colour. */
static const TextColours textColours = { {
    0x229f, 0x2108, 0x03ff, 0x2108, 0x7fe0, 0x2108, 0x03e0, 0x2108,
    0x7c1f, 0x1084, 0x319f, 0x210a, 0x7e10, 0x2000, 0x7fff, 0x1084,
} };

int gOv010_TutorialDestructor[3] = {0};     /* the entry in the list of destructors */
int gOv010_HeadingOffsets[HEADINGS] = {0};
Tutorial gOv010_Tutorial = {0};
Sprite gOv010_TutorialSprites[128] = {0};

extern char *Ov010_GetTutorialRow(int itemIndex, int *newIcon, int *branchIcon);

/* How far the list scrolls: the part that does not fit, rounded up to whole rows. */
int Ov010_GetTutorialScrollMax(void) {
    int rowHeight = Ov005_GetRowHeight(gOv010_Tutorial.list);
    int max = rowHeight * Ov005_CountShownItems(gOv010_Tutorial.tree, LEVELS) - LIST_HEIGHT;

    if (max < 0) {
        max = 0;
    } else {
        max += rowHeight - max % rowHeight;
    }
    return max;
}

/* Toggle the branch at a tree index. For any negative itemIndex, look up the
 * visible row's tree index. Return 1 if the branch is now open. */
int Ov010_ToggleTutorialBranch(int row, int itemIndex) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int chosen = itemIndex;
    int opened;

    if (itemIndex < 0) {
        chosen = Ov005_GetItemInRow(tutorial->list, row);
    }
    if (Ov005_GetItemState(tutorial->tree, chosen, ITEM_OPEN) != 0) {
        Ov005_ClearItemState(tutorial->tree, chosen, ITEM_OPEN);
        tutorial->flags.findCursor = 1;
        opened = 0;
    } else {
        Ov005_SetItemState(tutorial->tree, chosen, ITEM_OPEN);
        opened = 1;
    }
    tutorial->flags.redraw = 1;
    PLAY_SOUND(SOUND_BRANCH);
    Ov010_SetScrollRange(tutorial->bar, 0, Ov010_GetTutorialScrollMax());
    Ov005_ReadTreeRows(tutorial->list);
    tutorial->chosen = chosen;
    return opened;
}

/* Writes the name of a file, TUTORIAL_FILE_..., in the language of the game to path. */
void Ov010_MakeTutorialPath(char *path, int file) {
    STD_CopyString(path, gOv010_TutorialFiles[file]);
    *STD_SearchString(path, gOv010_LanguageMark) = gOv010_LanguageLetters[gSave.language];
}

/* The size of name or text number "row", in bytes. */
int Ov010_GetTutorialTextSize(int kind, int row) {
    File file;
    char path[0x20];
    int size;
    int offset;

    if (kind == KIND_NAME) {
        offset = row * INDEX_ROW + 4;
    } else {
        offset = row * INDEX_ROW + 12;
    }
    FS_InitFile(&file);
    MI_CpuFill8(path, 0, sizeof(path));
    Ov010_MakeTutorialPath(path, TUTORIAL_FILE_INDEX);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, offset, 0);
    DC_FlushRange(&size, sizeof(size));
    File_Read(&file, &size, sizeof(size));
    FS_CloseFile(&file);
    return size;
}

/* Reads a name or a text to dest, which first takes its place in the file, and returns its size. */
int Ov010_ReadTutorialText(int kind, TextPlace *dest, int row) {
    File file;
    char path[0x20];
    int indexOffset;
    int offset;
    int size;

    if (kind == KIND_NAME) {
        indexOffset = row * INDEX_ROW;
    } else {
        indexOffset = row * INDEX_ROW + 8;
    }
    FS_InitFile(&file);
    MI_CpuFill8(path, 0, sizeof(path));
    Ov010_MakeTutorialPath(path, TUTORIAL_FILE_INDEX);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, indexOffset, 0);
    DC_FlushRange(dest, 0x200);
    File_Read(&file, dest, 8);
    FS_CloseFile(&file);
    offset = dest->offset;
    size = dest->size;
    if (size == 0) {
        return 0;
    }
    FS_InitFile(&file);
    MI_CpuFill8(path, 0, sizeof(path));
    Ov010_MakeTutorialPath(path, kind + TUTORIAL_FILE_NAME);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, offset, 0);
    DC_FlushRange(dest, 0x200);
    File_Read(&file, dest, size);
    FS_CloseFile(&file);
    return size;
}

static inline void freePicture(TextPicture *picture) {
    if (!picture->tiles) {
        return;
    }
    Memory_FreeBlock(picture->tiles);
    picture->tiles = 0;
}

/* Draws the name and the text of an item into a new picture, *tiles, and shows its first rows in
 * place of the list. */
void Ov010_OpenTutorialPage(int itemIndex, char **tiles) {
    Tutorial *tutorial = &gOv010_Tutorial;
    TextPicture *picture = &gOv010_Tutorial.text;
    char *vram, *name, *text;
    u16 *map;
    int x, y, bottom, size, row;
    u16 count, tile;

    row = (u16)(Ov005_GetItemGroup(gOv010_Tutorial.tree, itemIndex) >> 16);
    vram = Vram_GetBankBaseCD();
    name = Ov010_GetTutorialRow(itemIndex, 0, 0);
    text = Memory_AllocForGroup(Ov010_GetTutorialTextSize(KIND_TEXT, row), 4, 0);
    picture->width = TEXT_WIDTH;
    Ov010_ReadTutorialText(KIND_TEXT, (TextPlace *)text, row);

    /* How high does it get? */
    Text_InitArea(&gTextState, picture->width, 256);
    Text_SetLanguage(gSave.language);
    Text_Measure(&gTextState, name, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_Measure(&gTextState, text, 4, y + 17, 12);
    Text_GetEndPoint(&gTextState, &x, &y);
    picture->height = (y + 19) >> 3;
    freePicture(picture);
    size = picture->width * picture->height * TILE_SIZE_256;
    *tiles = Memory_AllocForGroup(size, 4, 0);
    Fill32(0, *tiles, size);

    Text_InitArea(&gTextState, picture->width, picture->height);
    Text_SetColours(11, 1);
    Text_Draw8bpp(&gTextState, name, *tiles, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_SetColours(15, 1);
    Text_Draw8bpp(&gTextState, text, *tiles, 4, y + 17, 12);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (x <= 4) {
        bottom = y;
    } else {
        bottom = y + 12;
    }

    /* Tile 0 stays empty. */
    Fill32(0, vram, TILE_SIZE_256);
    Copy32(*tiles, vram + TILE_SIZE_256, picture->width << 11);
    for (y = 0; y < MAP_COLUMNS; y++) {
        picture->rows[y] = -1;
    }
    Ov010_ClearMap(SUB_BG0);
    map = G2S_GetBG0ScrPtr();
    tile = 1;
    count = picture->height < 32 ? picture->height : 32;
    map++;
    for (y = 0; y < count; y++) {
        picture->rows[y] = y;
        for (x = 0; x < picture->width; x++) {
            *map++ = tile++;
        }
        map += MAP_COLUMNS - picture->width;
    }
    Memory_FreeBlock(text);
    picture->y = 0;
    picture->oldY = 0;
    y = bottom - LIST_HEIGHT;
    if (y > 0) {
        Ov010_SetScrollRange(tutorial->bar, 0, y);
    } else {
        Ov010_SetScrollRange(tutorial->bar, 0, 0);
    }
    Ov010_SetScrollValue(tutorial->bar, 0);
    picture->speed = 1;
    picture->heldFrames = 0;
}

void Ov010_OnTutorialReturn(int state) {
    gOv010_Tutorial.flags.back = 1;
}

void Ov010_OnTutorialCardPage(int state) {
    gOv010_Tutorial.flags.nextCardText = 1;
}

/* A touch of a row that is wholly on the screen: chooses it, or opens it if it is chosen. */
void Ov010_OnTutorialTouched(int itemIndex, ScrollBarArea *row) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int rowHeight = Ov005_GetRowHeight(gOv010_Tutorial.list);
    int index = 0;

    if (rowHeight > 0) {
        index = (row->top - LIST_TOP) / rowHeight;
    }
    if (tutorial->page != PAGE_LIST) {
        return;
    }
    if (row->bottom - row->top < rowHeight) {
        return;
    }
    if (index == tutorial->cursor.row) {
        tutorial->flags.confirm = 1;
        return;
    }
    Ov010_SetCursorRow(&tutorial->cursor, index);
    tutorial->chosen = itemIndex;
    PLAY_SOUND(SOUND_CURSOR);
}

struct SoundEntry;
struct SoundEntry *Ov010_OnTutorialScrolled(void) {
    return PLAY_SOUND(SOUND_CURSOR);
}

static inline int hasBit(u32 *bits, int itemIndex) {
    return (bits[itemIndex >> 5] & (1 << (itemIndex & 31))) ? 1 : 0;
}

/* What the list shows for an item: its text, "NEW" until the player has read it, and an arrow when
 * there are others below it. */
char *Ov010_GetTutorialRow(int itemIndex, int *newIcon, int *branchIcon) {
    Tutorial *tutorial = &gOv010_Tutorial;
    char *text;
    int heading = Ov005_GetItemValue(gOv010_Tutorial.tree, itemIndex);
    u16 row = Ov005_GetItemGroup(gOv010_Tutorial.tree, itemIndex) >> 16;

    if (heading != 0) {
        text = tutorial->headings + gOv010_HeadingOffsets[heading - FIRST_HEADING];
    } else {
        text = tutorial->names + tutorial->nameOffsets[row];
    }
    if (newIcon != 0) {
        int read = hasBit(gSave.tutorialRead, itemIndex);

        if (read == 0) {
            *newIcon = ICON_NEW;
        } else {
            *newIcon = NO_ICON;
        }
    }
    if (branchIcon != 0) {
        if (Ov005_GetChildCount(tutorial->tree, itemIndex) == 0) {
            *branchIcon = NO_ICON;
        } else if (Ov005_GetItemState(tutorial->tree, itemIndex, ITEM_OPEN) != 0) {
            *branchIcon = ICON_OPEN;
        } else {
            *branchIcon = ICON_CLOSED;
        }
    }
    return text;
}

static inline int isEnabled(Cursor *cursor) {
    return !(cursor->disabled == 1);
}

/* Moves and draws the list, its scroll bar and the cursor. Except while the player moves the
 * scroll bar, the list stops at whole rows. Returns the number of sprites. */
int Ov010_UpdateTutorialList(Sprite **out) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int used = 0, target, height, rest, scrolls;
    int x, y;

    Ov005_SendTreeListScroll(gOv010_Tutorial.list);
    used += Ov010_UpdateScrollBar(gOv010_Tutorial.bar, &gOv010_Tutorial.sprites, out);
    target = Ov010_GetScrollValue(gOv010_Tutorial.bar);
    if (gOv010_Tutorial.bar->base.action) {
        tutorial->flags.redraw = 1;
    } else if (tutorial->list->direction == LIST_STILL) {
        height = Ov005_GetRowHeight(tutorial->list);
        if (height > 0) {
            rest = target % height;
            if (rest >= (height >> 1)) {
                target += height;
                tutorial->flags.redraw = 1;
                target -= rest;
            } else if (rest > 0) {
                target -= rest;
                tutorial->flags.redraw = 1;
            }
            Ov010_SetScrollValue(tutorial->bar, target);
        }
    }
    Ov005_SetTreeListPosition(tutorial->list, 0, target);
    if (tutorial->flags.redraw == 1) {
        tutorial->flags.redraw = 0;
        Ov005_DrawTreeList(tutorial->list);
        Ov005_WriteTreeListMap(tutorial->list);
    }
    scrolls = Ov005_UpdateTreeList(tutorial->list, ONE_FRAME, &tutorial->sprites, out);
    used += tutorial->list->spriteCount;
    if (scrolls == 1) {
        Ov005_GetTreeListPosition(tutorial->list, &x, &y);
        Ov010_SetScrollValue(tutorial->bar, y);
        tutorial->flags.redraw = 1;
    }
    if (tutorial->flags.findCursor == 1 && !tutorial->flags.redraw) {
        height = Ov005_GetVisibleRowCount(tutorial->list);
        for (target = 0; target < height; target++) {
            if (tutorial->chosen == Ov005_GetItemInRow(tutorial->list, target)) {
                Ov010_SetCursorRow(&tutorial->cursor, target);
                break;
            }
        }
        tutorial->flags.findCursor = 0;
    }
    height = Ov005_CountShownItems(tutorial->tree, LEVELS);
    height--;
    Ov010_SetCursorRange(&tutorial->cursor, 0, height);
    if (isEnabled(&tutorial->cursor) == 1) {
        used += Ov010_UpdateCursor(&tutorial->cursor, ONE_FRAME, &tutorial->sprites, out);
    }
    return used;
}

/* The keys while the list is shown. At the ends of the window, up and down move the list. Right
 * opens a branch or goes into it; left closes it or goes to the item above. Returns the page. */
int Ov010_ReadTutorialListKeys(void) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int page = gOv010_Tutorial.page;
    int itemIndex, row, parent, count, i;

    if (gOv010_Tutorial.cursor.state == CURSOR_STILL && tutorial->list->direction == LIST_STILL) {
        row = tutorial->cursor.row;
        itemIndex = Ov005_GetItemInRow(tutorial->list, row);
        if (gKeys.pressed & KEY_B) {
            tutorial->flags.back = 1;
        } else if (gKeys.pressed & KEY_A) {
            tutorial->flags.confirm = 1;
        } else if ((gKeys.repeated & KEY_UP) && row >= 0) {
            if (!Ov010_MoveCursorUp(&tutorial->cursor)) {
                Ov005_ScrollTreeListUp(tutorial->list, ROW_TIME);
            }
        } else if ((gKeys.repeated & KEY_DOWN)
            && row < Ov005_CountShownItems(tutorial->tree, LEVELS) - 1) {
            if (!Ov010_MoveCursorDown(&tutorial->cursor)) {
                Ov005_ScrollTreeListDown(tutorial->list, ROW_TIME);
            }
        } else if (gKeys.repeated & KEY_RIGHT) {
            if (Ov005_GetChildCount(tutorial->tree, itemIndex) > 0) {
                if (!Ov005_GetItemState(tutorial->tree, itemIndex, ITEM_OPEN)) {
                    Ov010_ToggleTutorialBranch(row, -1);
                } else if (row == Ov005_GetVisibleRowCount(tutorial->list) - 1) {
                    Ov005_ScrollTreeListDown(tutorial->list, ROW_TIME);
                } else {
                    Ov010_MoveCursorDown(&tutorial->cursor);
                }
            }
        } else if (gKeys.repeated & KEY_LEFT) {
            if (Ov005_GetChildCount(tutorial->tree, itemIndex) > 0
                && Ov005_GetItemState(tutorial->tree, itemIndex, ITEM_OPEN)) {
                Ov010_ToggleTutorialBranch(row, -1);
            } else {
                parent = Ov005_GetItemParent(tutorial->tree, itemIndex);
                count = Ov005_GetVisibleRowCount(tutorial->list);
                if (parent != 0) {
                    for (i = 0; i < count; i++) {
                        if (parent == Ov005_GetItemInRow(tutorial->list, i)) {
                            Ov010_SetCursorRow(&tutorial->cursor, i);
                            break;
                        }
                    }
                    if (i == count) {
                        /* It is above the window: scroll until it is the first row. */
                        tutorial->chosen = parent;
                        parent = Ov005_FindItemRow(tutorial->list, parent);
                        Ov010_SetScrollValue(tutorial->bar,
                            parent * Ov005_GetRowHeight(tutorial->list));
                        tutorial->flags.redraw = 1;
                        Ov010_SetCursorRow(&tutorial->cursor, 0);
                    }
                    PLAY_SOUND(SOUND_CURSOR);
                }
            }
        }
    }
    return page;
}

/* The row of the picture in row i of the screen. The unsigned cast is needed: without it the
 * additions come out in another order. */
#define ROW ((int)((u32)i + (y >> 3)))
#define ROWS_ON_SCREEN 20

/* Scrolls the text and copies the rows of tiles that came into view. Returns the number of
 * sprites. */
int Ov010_UpdateTutorialPage(Sprite **out) {
    TextPicture *picture = &gOv010_Tutorial.text;
    Tutorial *tutorial = &gOv010_Tutorial;
    int used = 0;
    int oldY, i, y, slot;
    char *tiles;
    char *vram;

    REG_DB_BG0OFS = SCROLL_Y(picture->y - LIST_TOP);
    if (Ov010_CanScroll(gOv010_Tutorial.bar) == 1) {
        used += Ov010_UpdateScrollBar(tutorial->bar, &tutorial->sprites, out);
        oldY = picture->y;
        if (oldY != Ov010_GetScrollValue(tutorial->bar)) {
            picture->oldY = oldY;
            picture->y = Ov010_GetScrollValue(tutorial->bar);
        }
    }
    y = picture->y;
    if (picture->oldY != y) {
        for (i = 0; i < ROWS_ON_SCREEN; i++) {
            if (ROW > picture->height) {
                break;
            }
            slot = (u32)ROW & 31;
            if (ROW != picture->rows[slot]) {
                tiles = picture->tiles;
                vram = Vram_GetBankBaseCD();
                Copy32(tiles + (picture->width * ROW << 6),
                    vram + ((picture->width * (ROW & 31) << 6) + TILE_SIZE_256),
                    picture->width << 6);
                picture->rows[slot] = ROW;
            }
        }
    }
    return used;
}

/* The keys while a text is shown. Scrolling gets faster, up to 12 pixels a frame, as long as up or
 * down is held. Returns the page. */
int Ov010_ReadTutorialPageKeys(void) {
    Tutorial *tutorial = &gOv010_Tutorial;
    TextPicture *picture = &gOv010_Tutorial.text;
    int page = gOv010_Tutorial.page;
    int min = Ov010_GetScrollMin(gOv010_Tutorial.bar);
    int max = Ov010_GetScrollMax(gOv010_Tutorial.bar);
    int moved = 0;

    if (max < 0) {
        max = 0;
    }
    if (gKeys.pressed & KEY_B) {
        tutorial->flags.back = 1;
    } else if ((gKeys.held & KEY_UP) && picture->y > min) {
        picture->y -= picture->speed;
        moved = 1;
        if (picture->y < min) {
            picture->y = min;
        }
        picture->heldFrames++;
    } else if ((gKeys.held & KEY_DOWN) && picture->y < max) {
        picture->y += picture->speed;
        if (picture->y > max) {
            picture->y = max;
        }
        picture->heldFrames++;
        moved = 1;
    } else {
        picture->speed = 1;
        picture->heldFrames = 0;
    }
    if (picture->heldFrames > 10) {
        u32 speed = picture->speed;

        picture->heldFrames = 0;
        picture->speed = speed + 1;
        if (picture->speed > 12) {
            picture->speed = 12;
        }
    }
    if (moved == 1) {
        Ov010_SetScrollValue(tutorial->bar, picture->y);
    }
    if (tutorial->flags.cardShown == 1) {
        if (gKeys.pressed & KEY_Y) {
            tutorial->flags.nextCardText = 1;
        }
    }
    return page;
}

/* Fades the list or the text into the background, and the card with it when there is one. The
 * mosaic gets coarser, one frame across and the next one down. Returns 1 at the end. */
int Ov010_BlendTutorialOut(int time) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int total, left, coarse, weight, rest;

    gOv010_Tutorial.fade -= time;
    if (gOv010_Tutorial.fade < 0) {
        tutorial->fade = 0;
    }
    total = tutorial->fadeLength;
    left = tutorial->fade;
    coarse = (total - left) * MAX_MOSAIC / total;
    weight = left * BLEND_TOTAL / total;
    REG_DB_BG0CNT |= BGCNT_MOSAIC;
    rest = BLEND_TOTAL - weight;
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, weight, rest);
    REG_BG1CNT |= BGCNT_MOSAIC;
    REG_BG2CNT |= BGCNT_MOSAIC;
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG1 | PLANE_BG2, PLANE_BG3, weight, rest);
    if (tutorial->flags.cardShown == 0 && tutorial->flags.cardLoading == 0) {
        gOv010_Scene.cardWeight = 0;
    } else {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        gOv010_Scene.cardWeight = weight;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG0);
    }
    if (!((tutorial->fade >> 12) & 1)) {
        u8 mosaic = coarse;

        REG_DB_MOSAIC_BG = mosaic;
        REG_DB_MOSAIC_OBJ = mosaic;
        REG_MOSAIC_BG = mosaic;
        REG_MOSAIC_OBJ = mosaic;
    } else {
        u8 mosaic = coarse << 4;

        REG_DB_MOSAIC_BG = mosaic;
        REG_DB_MOSAIC_OBJ = mosaic;
        REG_MOSAIC_BG = mosaic;
        REG_MOSAIC_OBJ = mosaic;
    }
    if (tutorial->fade == 0) {
        tutorial->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* The other way round, for what comes. At the end the effects go off, and with a card BG0 of the
 * upper screen comes. */
int Ov010_BlendTutorialIn(int time) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int left, total, coarse, rest, weight;

    gOv010_Tutorial.fade -= time;
    if (gOv010_Tutorial.fade < 0) {
        tutorial->fade = 0;
    }
    left = tutorial->fade;
    total = tutorial->fadeLength;
    coarse = left * MAX_MOSAIC / total;
    rest = left * BLEND_TOTAL / total;
    REG_DB_BG0CNT |= BGCNT_MOSAIC;
    weight = BLEND_TOTAL - rest;
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, weight, rest);
    REG_BG1CNT |= BGCNT_MOSAIC;
    REG_BG2CNT |= BGCNT_MOSAIC;
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG1 | PLANE_BG2, PLANE_BG3, weight, rest);
    if (tutorial->flags.cardShown == 0 && tutorial->flags.cardLoading == 0) {
        gOv010_Scene.cardWeight = 0;
    } else {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        gOv010_Scene.cardWeight = weight;
        if (tutorial->fade == 0) {
            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG0);
        }
    }
    if (!((tutorial->fade >> 12) & 1)) {
        u8 mosaic = coarse;

        REG_DB_MOSAIC_BG = mosaic;
        REG_DB_MOSAIC_OBJ = mosaic;
        REG_MOSAIC_BG = mosaic;
        REG_MOSAIC_OBJ = mosaic;
    } else {
        u8 mosaic = coarse << 4;

        REG_DB_MOSAIC_BG = mosaic;
        REG_DB_MOSAIC_OBJ = mosaic;
        REG_MOSAIC_BG = mosaic;
        REG_MOSAIC_OBJ = mosaic;
    }
    if (tutorial->fade == 0) {
        (void)REG_DISPCNT;          /* the original reads it, too */
        REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
        REG_DB_MOSAIC_BG = 0;
        REG_DB_MOSAIC_OBJ = 0;
        REG_DB_BLDCNT = 0;
        REG_BG1CNT &= ~BGCNT_MOSAIC;
        REG_BG2CNT &= ~BGCNT_MOSAIC;
        REG_MOSAIC_BG = 0;
        REG_MOSAIC_OBJ = 0;
        REG_BLDCNT = 0;
        tutorial->fadeLength = 0;
        return 1;
    }
    return 0;
}

static inline void showPlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

/* Sets the lower screen up, loads the tree and the names, and makes the list. */
int Ov010_InitTutorial(void) {
    u16 palette[16];
    TextColours colours;
    u32 shown[8], read[8];
    Area area;
    int oldChannel;
    Tutorial *tutorial = &gOv010_Tutorial;
    Save *save = &gSave;
    int itemIndex, last, i, headingsSize, namesSize;
    u16 row;

    showPlanes(0);
    Fill32(0, tutorial, sizeof(Tutorial));
    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_MAP(13) | BG_TILES(4));
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(15) | BG_TILES(0));
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    Palette_MakeGradient(DB_BG_PALETTE(1), 0x3ff, 0x1f);
    Palette_MakeGradient(DB_BG_PALETTE(14), 0x7c1f, 0x1f);
    colours = textColours;
    oldChannel = gGxDmaChannel;
    gGxDmaChannel = -1;
    Vram_BeginSubBgPaletteLoad();
    for (i = 0; i < 8; i++) {
        Palette_MakeGradient(palette, colours.pairs[i * 2], colours.pairs[i * 2 + 1]);
        DC_FlushRange(palette, PALETTE_SIZE);
        GXS_LoadBGExtPltt(palette, 0x100 + i * PALETTE_SIZE, PALETTE_SIZE);
    }
    Vram_EndSubBgPaletteLoad();
    gGxDmaChannel = oldChannel;
    SpriteList_Create(ENGINE_SUB);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&tutorial->sprites, 0, 128, 1);
    REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
    REG_DB_MOSAIC_BG = 0;
    REG_DB_MOSAIC_OBJ = 0;

    tutorial->bar = &gOv010_ScrollBar;
    Ov010_ClearScrollBar(tutorial->bar);
    tutorial->bar->base.page = 0;
    Ov010_ClearButton(&tutorial->returnButton);
    Ov010_ClearButton(&tutorial->cardButton);
    tutorial->list = &gOv005_TreeList;
    tutorial->tree = &gOv005_Tree;
    area = listArea;
    Ov005_ClearTree(tutorial->tree);
    Ov005_LoadTree(tutorial->tree, gTutorialTreePath); /* "/DataRoom/tutotree.bin" */
    Tutorial_ListShown(shown, read);
    Copy32(shown, save->tutorialShown, sizeof(shown));
    Copy32(read, save->tutorialRead, sizeof(read));
    last = 0;
    for (itemIndex = 1; itemIndex <= Ov005_GetTreeItemCount(tutorial->tree); itemIndex++) {
        row = Ov005_GetItemGroup(tutorial->tree, itemIndex) >> 16;
        if (hasBit(shown, itemIndex) == 1) {
            Ov005_SetItemState(tutorial->tree, itemIndex, ITEM_SHOWN);
        }
        if (Ov005_GetChildCount(tutorial->tree, itemIndex) > 0) {
            Ov005_ClearItemState(tutorial->tree, itemIndex, ITEM_OPEN);
        }
        if (last < row) {
            last = row;
        }
    }

    /* All headings and names, each at a multiple of four bytes. */
    headingsSize = 0;
    for (i = 0; i < HEADINGS; i++) {
        gOv010_HeadingOffsets[i] = headingsSize;
        headingsSize = (headingsSize + Strlen(GameText_Get(i + FIRST_HEADING)) + 4) & ~3;
    }
    tutorial->nameOffsets = Memory_AllocForGroup((last + 1) * 4, 4, 0);
    Fill32(0, tutorial->nameOffsets, last * 4);
    namesSize = 0;
    for (i = 0; i <= last; i++) {
        tutorial->nameOffsets[i] = namesSize;
        namesSize = (namesSize + Ov010_GetTutorialTextSize(KIND_NAME, i) + 4) & ~3;
    }
    tutorial->headings = Memory_AllocForGroup(headingsSize, 4, 0);
    Fill32(0, tutorial->headings, headingsSize);
    tutorial->names = Memory_AllocForGroup(namesSize, 4, 0);
    Fill32(0, tutorial->names, namesSize);
    for (i = 0; i < HEADINGS; i++) {
        STD_CopyString(tutorial->headings + gOv010_HeadingOffsets[i],
            GameText_Get(i + FIRST_HEADING));
    }
    for (i = 0; i <= last; i++) {
        Ov010_ReadTutorialText(KIND_NAME,
            (TextPlace *)(tutorial->names + tutorial->nameOffsets[i]), i);
    }

    Ov005_InitTreeList(tutorial->list, tutorial->tree, &area, 0, 15, Ov010_GetTutorialRow);
    tutorial->list->levels = LEVELS;
    Ov005_SetTouchCallback(tutorial->list, Ov010_OnTutorialTouched);
    Ov005_SetScrollCallback(tutorial->list, Ov010_OnTutorialScrolled);
    tutorial->page = 0;
    return 1;
}

static inline void setInsideWindow(int planes, int effects) {
    u32 value = (REG_DB_WININ & ~WINDOW_0_MASK) | planes;

    if (effects) {
        value |= WINDOW_EFFECTS;
    }
    REG_DB_WININ = value;
}

/* Loads the pictures and places the parts of the lower screen. */
int Ov010_LoadTutorialGraphics(void) {
    Tutorial *tutorial = &gOv010_Tutorial;
    int i;
    TileArea title = titleArea;

    Ov010_LoadSpriteGraphics(VRAM_2D_SUB, 0, 0);
    Ov010_LoadSpriteBanks(&gOv010_Tutorial.animationFile, &gOv010_Tutorial.cellFile,
        &gOv010_Tutorial.animationBank, &gOv010_Tutorial.cellBank);
    for (i = 0; i < ICONS; i++) {
        switch (i) {
        case ICON_NEW:
            NNS_G2dInitCellAnimation(&tutorial->newIcon,
                NNS_G2dGetAnimSequenceByIdx(tutorial->animationBank,
                    listIcons[gSave.language][i]),
                tutorial->cellBank);
            NNS_G2dSetCellAnimationSpeed(&tutorial->newIcon, FX(1));
            tutorial->newIcon.control.active = 1;
            tutorial->iconCells[i] = tutorial->newIcon.cell;
            break;
        default:
            tutorial->iconCells[i] = NNS_G2dGetCellDataByIdx(tutorial->cellBank,
                listIcons[gSave.language][i]);
            break;
        }
    }
    Ov005_SetTreeListIcons(tutorial->list, ICONS_PER_ROW, tutorial->iconCells,
        tutorial->animationBank, tutorial->cellBank);
    {
        BarCells cells = barCells;

        Ov010_PlaceScrollBarPart(tutorial->bar, BAR_PART_BACK, BAR_X, 35);
        Ov010_PlaceScrollBarPart(tutorial->bar, BAR_PART_ON, BAR_X, 164);
        Ov010_PlaceScrollBarPart(tutorial->bar, BAR_PART_TRACK, BAR_X, 35);
        Ov010_SetScrollRange(tutorial->bar, 0, Ov010_GetTutorialScrollMax());
        Ov010_SetScrollPage(tutorial->bar, LIST_HEIGHT);
        Ov010_SetScrollBarCells(tutorial->bar, tutorial->cellBank, cells.cells);
    }
    {
        ButtonCells cells = returnButtonCells;

        Ov010_SetButtonCells(&tutorial->returnButton, tutorial->cellBank, cells.cells);
        Ov010_SetButtonArea(&tutorial->returnButton, BAR_X, 4, 24, 24);
        Ov010_SetButtonCallback(&tutorial->returnButton, Ov010_OnTutorialReturn, CALL_ON_RELEASE);
        Ov010_SetButtonKind(&tutorial->returnButton, BUTTON_PUSH);
    }
    {
        ButtonCells cells = cardButtonCells;

        Ov010_SetButtonCells(&tutorial->cardButton, tutorial->cellBank, cells.cells);
        Ov010_SetButtonArea(&tutorial->cardButton, 189, 3, 34, 26);
        Ov010_SetButtonCallback(&tutorial->cardButton, Ov010_OnTutorialCardPage, CALL_ON_RELEASE);
        Ov010_SetButtonKind(&tutorial->cardButton, BUTTON_PUSH);
    }
    {
        Area area = cursorArea;

        Ov010_InitCursor(&tutorial->cursor, tutorial->animationBank, tutorial->cellBank);
        Ov010_SetCursorArea(&tutorial->cursor, &area);
    }
    Ov005_ReadTreeRows(tutorial->list);
    Ov005_DrawTreeList(tutorial->list);
    Ov005_WriteTreeListMap(tutorial->list);
    Ov010_DrawTitle(TITLE_TUTORIAL, SUB_BG1, &title, 1, 1);

    /* The same picture on two layers: BG2 covers what the list has outside its window. */
    Ov010_LoadBackground(SUB_BG2, 1, BG_FILE_TUTORIAL);
    Ov010_LoadBackground(SUB_BG3, 1, BG_FILE_TUTORIAL);
    setInsideWindow(PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ, 1);
    REG_DB_WINOUT = (REG_DB_WINOUT & ~WINDOW_0_MASK) | ALL_PLANES;
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = WINDOW_LIMITS(LIST_TOP, LIST_BOTTOM);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    tutorial->bar->disabled = 1;
    tutorial->cursor.disabled = 1;
    return 1;
}

/* The lower screen comes out of black as bright as the upper one. */
int Ov010_FadeTutorialIn(void) {
    Sprite *out = gOv010_TutorialSprites;
    Tutorial *tutorial = &gOv010_Tutorial;
    int brightness = GXx_GetMasterBrightness_(REG_MASTER_BRIGHT);
    int used;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(ALL_PLANES);
    ((volatile BgControl *)&REG_DB_BG0CNT)->priority = 2;
    ((volatile BgControl *)&REG_DB_BG1CNT)->priority = 0;
    ((volatile BgControl *)&REG_DB_BG2CNT)->priority = 1;
    ((volatile BgControl *)&REG_DB_BG3CNT)->priority = 3;
    REG_DB_BG0OFS = SCROLL_Y(-LIST_TOP);
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    REG_DB_DISPCNT |= DISPLAY_ON;
    NNS_G2dApplyOamManagerToHW(&gOv010_Tutorial.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Tutorial.sprites);
    used = 0;
    used += Ov010_UpdateTutorialList(&out);
    used += Ov010_UpdateButton(&gOv010_Tutorial.returnButton, &gOv010_Tutorial.sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&tutorial->sprites, gOv010_TutorialSprites, (u16)used);
    }
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (gOv010_Scene.fade == 0) {
        int page = PAGE_LIST;

        tutorial->bar->disabled = 0;
        tutorial->cursor.disabled = 0;
        tutorial->page = page;
    }
    return 1;
}

static inline void startFade(int length) {
    gOv010_Tutorial.fade = gOv010_Tutorial.fadeLength = length;
}

static inline volatile BgControl getSubBg0Control(void) {
    return *(volatile BgControl *)&REG_DB_BG0CNT;
}

static inline void setSubBg0Control(int size, int colours256, int screenBase, int charBase,
    int highSlot) {
    REG_DB_BG0CNT = (size << 14) | (REG_DB_BG0CNT & BGCNT_KEEP) | (colours256 << 7)
        | (screenBase << 8) | (charBase << 2) | (highSlot << 13);
}

static inline void setSubBg0Offset(int x, int y) {
    REG_DB_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
}

/* Runs until the player leaves the list: drawing, keys, and the way from page to page. */
int Ov010_UpdateTutorial(void) {
    ChildCursor walk;
    int left;
    int used;
    Sprite *out;
    int unread;
    int page;
    Tutorial *tutorial;

    left = 0;
    used = left;
    out = gOv010_TutorialSprites;
    page = gOv010_Tutorial.page;
    tutorial = &gOv010_Tutorial;
    NNS_G2dApplyOamManagerToHW(&gOv010_Tutorial.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Tutorial.sprites);
    switch (gOv010_Tutorial.page) {
    case PAGE_LIST:
        used += Ov010_UpdateTutorialList(&out);
        break;
    case PAGE_LIST_GOES:
        if (Ov010_BlendTutorialOut(ONE_FRAME) == 1) {
            int itemIndex = Ov005_GetItemInRow(tutorial->list, tutorial->cursor.row);
            int parent = Ov005_GetItemParent(tutorial->tree, itemIndex);

            tutorial->listScroll = Ov010_GetScrollValue(tutorial->bar);
            /* It is read now, and so is a heading when all it shows below it is read. */
            gSave.tutorialRead[itemIndex >> 5] |= 1U << (itemIndex & 31);
            while (parent != 0) {
                int child;

                unread = 0;
                child = Ov005_GetFirstChild(tutorial->tree, parent, &walk);
                if (child != 0) {
                    do {
                        if (Ov005_GetItemState(tutorial->tree, child, ITEM_SHOWN) != 0) {
                            if (hasBit(gSave.tutorialRead, child) == 0) {
                                unread = 1;
                                break;
                            }
                        }
                        child = Ov005_GetNextChild(tutorial->tree, &walk);
                    } while (child != 0);
                }
                if (unread == 0) {
                    gSave.tutorialRead[parent >> 5] |= 1U << (parent & 31);
                }
                parent = Ov005_GetItemParent(tutorial->tree, parent);
            }
            Ov010_ClearTiles(SUB_BG0, 0, 0x800);
            startFade(PAGE_FADE);
            used += Ov010_UpdateScrollBar(tutorial->bar, &tutorial->sprites, &out);
            page = PAGE_TEXT_COMES;
        } else {
            used += Ov010_UpdateTutorialList(&out);
        }
        break;
    case PAGE_TEXT_COMES:
        if (tutorial->fade == tutorial->fadeLength) {
            int itemIndex = Ov005_GetItemInRow(tutorial->list, tutorial->cursor.row);
            int group = Ov005_GetItemGroup(tutorial->tree, itemIndex);
            BgControl control = getSubBg0Control();

            control.colours256 = 1;
            setSubBg0Control(control.size, control.colours256, control.screenBase,
                control.charBase, control.highSlot);
            setSubBg0Offset(0, -LIST_TOP);
            Ov010_OpenTutorialPage(itemIndex, &tutorial->text.tiles);
            if ((int)(u16)group >= FIRST_CARD) {
                tutorial->flags.cardLoading = 1;
            } else {
                tutorial->flags.cardLoading = 0;
            }
        }
        if (tutorial->flags.cardLoading == 1) {
            int itemIndex = Ov005_GetItemInRow(tutorial->list, tutorial->cursor.row);
            int card;

            Ov005_GetItemParent(tutorial->tree, itemIndex);
            card = (u16)Ov005_GetItemGroup(tutorial->tree, itemIndex);
            if (tutorial->fadeLength == tutorial->fade) {
                Ov010_ShowCard(card);
            }
            CardText_Draw();
            if (CardText_GetState()->phase == 0) {
                tutorial->flags.cardLoading = 0;
                tutorial->flags.cardShown = 1;
            }
        }
        used += Ov010_UpdateTutorialPage(&out);
        if (Ov010_BlendTutorialIn(ONE_FRAME) == 1) {
            if (tutorial->flags.cardLoading == 0) {
                page = PAGE_TEXT;
                tutorial->bar->disabled = 0;
            }
        }
        break;
    case PAGE_TEXT:
        if (tutorial->flags.cardShown == 1) {
            if (tutorial->flags.nextCardText == 1) {
                tutorial->flags.nextCardText = 0;
                CardText_TurnPage();
            }
            CardText_Update();
            CardText_Draw();
            if (CardText_HasMore() == 1) {
                used += Ov010_UpdateButton(&tutorial->cardButton, &tutorial->sprites, &out);
            }
        }
        used += Ov010_UpdateTutorialPage(&out);
        break;
    case PAGE_TEXT_GOES:
        if (Ov010_BlendTutorialOut(ONE_FRAME) == 0) {
            used += Ov010_UpdateTutorialPage(&out);
        } else {
            BgControl control = getSubBg0Control();

            Memory_FreeBlock(tutorial->text.tiles);
            tutorial->text.tiles = 0;
            Ov010_SetScrollRange(tutorial->bar, 0, Ov010_GetTutorialScrollMax());
            Ov010_SetScrollValue(tutorial->bar, tutorial->listScroll);
            used += Ov010_UpdateTutorialList(&out);
            startFade(PAGE_FADE);
            Ov010_ClearTiles(SUB_BG0, 0, 0x800);
            Ov010_ClearMap(SUB_BG0);
            control.colours256 = 0;
            setSubBg0Control(control.size, control.colours256, control.screenBase,
                control.charBase, control.highSlot);
            tutorial->flags.redraw = 1;
            Ov005_ReadTreeRows(tutorial->list);
            if (tutorial->flags.cardShown == 1) {
                CardText_SetVisible(0);
                tutorial->flags.cardShown = 0;
            }
            page = PAGE_LIST_COMES;
        }
        break;
    case PAGE_LIST_COMES:
        used += Ov010_UpdateTutorialList(&out);
        if (Ov010_BlendTutorialIn(ONE_FRAME) == 1) {
            page = PAGE_LIST;
            tutorial->bar->disabled = 0;
            tutorial->cursor.disabled = 0;
        }
        break;
    }
    used += Ov010_UpdateButton(&tutorial->returnButton, &tutorial->sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&tutorial->sprites, gOv010_TutorialSprites, (u16)used);
    }
    if (Touch_IsHeld() == 0) {
        switch (tutorial->page) {
        case PAGE_LIST:
            page = Ov010_ReadTutorialListKeys();
            break;
        case PAGE_TEXT:
            page = Ov010_ReadTutorialPageKeys();
            break;
        }
    }
    if (tutorial->flags.back == 1) {
        PLAY_SOUND(SOUND_RETURN);
        switch (tutorial->page) {
        case PAGE_LIST:
            page = PAGE_TEXT_GOES;  /* never runs: the scene ends */
            tutorial->bar->disabled = 1;
            tutorial->cursor.disabled = 1;
            left = 1;
            break;
        case PAGE_TEXT:
            startFade(PAGE_FADE);
            tutorial->flags.back = 0;
            page = PAGE_TEXT_GOES;
            break;
        }
    }
    if (tutorial->flags.confirm == 1) {
        tutorial->flags.confirm = 0;
        if (tutorial->page == PAGE_LIST) {
            int row = tutorial->cursor.row;
            int itemIndex = Ov005_GetItemInRow(tutorial->list, row);

            if (Ov005_GetChildCount(tutorial->tree, itemIndex) == 0) {
                startFade(PAGE_FADE);
                tutorial->bar->disabled = 1;
                tutorial->cursor.disabled = 1;
                PLAY_SOUND(SOUND_DECIDE);
                page = PAGE_LIST_GOES;
            } else {
                Ov010_ToggleTutorialBranch(row, -1);
            }
        }
    }
    NNS_G2dTickCellAnimation(&tutorial->newIcon, ONE_FRAME);
    tutorial->iconCells[ICON_NEW] = tutorial->newIcon.cell;
    tutorial->page = page;
    return left;
}

int Ov010_FadeTutorialOut(void) {
    Tutorial *tutorial = &gOv010_Tutorial;
    Sprite *out = gOv010_TutorialSprites;
    int used = 0;
    int brightness = GXx_GetMasterBrightness_(REG_MASTER_BRIGHT);

    NNS_G2dApplyOamManagerToHW(&gOv010_Tutorial.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Tutorial.sprites);
    used += Ov010_UpdateTutorialList(&out);
    used += Ov010_UpdateButton(&gOv010_Tutorial.returnButton, &gOv010_Tutorial.sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&tutorial->sprites, gOv010_TutorialSprites, (u16)used);
    }
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (gOv010_Scene.fade == 0) {
        REG_DB_DISPCNT &= ~PLANES_MASK;
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    }
    return 1;
}

/* Marks the parts, the items at the top of the tree, that are complete: all texts below are in the
 * list, and the part itself counts as read. Goes through the tree with a place for each level. */
static inline void markCompleteParts(void) {
    Tutorial *tutorial = &gOv010_Tutorial;
    Save *save = &gSave;
    int complete, part, itemIndex, level, index;
    ChildCursor walks[LEVELS];

    index = 0;
    level = 0;
    itemIndex = Ov005_GetFirstChild(tutorial->tree, 0, &walks[0]);
    part = itemIndex;
    complete = 1;
    do {
        if (Ov005_GetChildCount(tutorial->tree, itemIndex) > 0) {
            level++;
            itemIndex = Ov005_GetFirstChild(tutorial->tree, itemIndex, &walks[level]);
        } else {
            if (Ov005_GetItemState(tutorial->tree, itemIndex, ITEM_SHOWN) == 0) {
                complete = 0;
            }
            itemIndex = Ov005_GetNextChild(tutorial->tree, &walks[level]);
            while (itemIndex == 0) {
                if (--level < 0) {
                    break;
                }
                itemIndex = Ov005_GetNextChild(tutorial->tree, &walks[level]);
                if (level == 0) {
                    if (complete == 1 && hasBit(save->tutorialRead, part) == 1) {
                        save->tutorialComplete |= 1 << index;
                    } else {
                        save->tutorialComplete &= ~(1 << index);
                    }
                    part = itemIndex;
                    index++;
                    complete = 1;
                }
            }
        }
    } while (level >= 0);
}

int Ov010_FinishTutorial(void) {
    Tutorial *tutorial = &gOv010_Tutorial;

    Ov010_FreeSpriteBanks(&gOv010_Tutorial.animationFile, &gOv010_Tutorial.cellFile,
        &gOv010_Tutorial.animationBank, &gOv010_Tutorial.cellBank);
    markCompleteParts();
    Ov005_FreeTreeList(tutorial->list);
    Ov005_FreeTree(tutorial->tree);
    Memory_FreeBlock(tutorial->headings);
    Memory_FreeBlock(tutorial->names);
    Memory_FreeBlock(tutorial->nameOffsets);
    return 1;
}

/* Does nothing, as the three destructors are empty. */
Tutorial *Ov010_DestructTutorial(Tutorial *tutorial) {
    Ov010_DestructCursor(&tutorial->cursor);
    Ov010_DestructButton(&tutorial->cardButton);
    Ov010_DestructButton(&tutorial->returnButton);
    return tutorial;
}
