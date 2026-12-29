/* The duel puzzles: their list, the page of the chosen one, and the way between them.
 *
 * /DataRoom/puzzletree.bin has the items of the list: three difficulties with fifteen puzzles each.
 * The value of a puzzle is its name, a text of the game; the lower half of its group is its number
 * and the upper half is one less than the level that Puzzle_ListShown wants to see; with 0 the puzzle
 * is always there. A difficulty has no value, and its group is 0, 1 or 2.
 *
 * On the lower screen BG0 shows the list or the page and BG1 the title. Between the two the window
 * of the list closes and opens like a pair of shutters. When the player starts a puzzle, the scene
 * ends and main's duel scene follows; it comes back here, and the list has the difficulty of that
 * puzzle open, with the cursor at the top.
 *
 * The three variables belong to this file: the functions reach the members of gOv010_Puzzles by
 * their distance from the first variable, which mwccarm only does for variables that the file
 * defines. */
#include "game/card_files.h"
#include <nitro/std.h>
#include <runtime/string_size.h>

#include "../game/ov010_core.h"

/* The pages, and how one becomes the other. */
enum {
    PAGE_LIST_OPENS = 1, PAGE_LIST, PAGE_LIST_CLOSES, PAGE_PUZZLE_OPENS, PAGE_PUZZLE,
    PAGE_PUZZLE_CLOSES, PAGE_LEFT
};
/* Icons of a row: numbers in Puzzles.iconCells. */
enum { ICON_OPEN, ICON_CLOSED, ICON_SOLVED, ICON_UNSOLVED, ICON_NEW, ICONS };

/* One more state of an item: the puzzle, or one below the difficulty, was never played. */
#define ITEM_UNPLAYED 8

/* Texts of the game. The names of the puzzles are among the first ones. */
enum { TEXT_OK = 0x1f, TEXT_BEGINNER = 0x291, TEXT_INTERMEDIATE, TEXT_ADVANCED };
#define FIRST_TEXT 0x7e4
#define TEXTS 77
#define TEXT_TRY 68                 /* "I will try this puzzle." */
#define DIFFICULTIES 3
#define NO_PUZZLE (-1)

typedef struct Puzzles {
    int page;
    int chosen;                     /* the item where the cursor goes when the list is drawn */
    int fadeLength, fade;
    int puzzle;                     /* 0x10: to start, or NO_PUZZLE */
    int level;                      /* for Duel_SetUpPuzzle; the name is a guess */
    SpriteManager sprites;          /* 0x18 */
    RangeScrollBar *bar;
    int unk38;
    TouchButton returnButton;       /* 0x3c */
    TouchButton startButton;        /* 0x60 */
    Tree *tree;
    TreeList *list;
    Cursor cursor;                  /* 0x8c */
    int unk104[22];
    void *animationFile, *cellFile; /* 0x15c */
    AnimationBank *animationBank;
    CellBank *cellBank;
    void *iconCells[ICONS];
    CellAnimation newIcon;          /* 0x180: "NEW" flashes */
    CardFiles gameText;               /* 0x1d4: the first word is the language */
    int textOffsets[TEXTS];
    char *texts;
    int difficultyOffsets[DIFFICULTIES];
    char *difficulties;             /* their names */
    struct {
        u32 redraw : 1;
        u32 findCursor : 1;         /* puts the cursor on the chosen item */
        u32 back : 1;               /* the button or B */
        u32 start : 1;              /* the other button */
        u32 confirm : 1;            /* A or a touch */
        u32 : 27;
    } flags;                        /* 0x358 */
} Puzzles;                          /* 0x35c bytes */

typedef struct {
    u16 priority : 2, : 14;
} BgPriority;

typedef struct { u16 cells[2]; } ButtonCells;
typedef struct { u16 cells[BAR_CELLS]; } BarCells;
typedef struct { u32 ids[DIFFICULTIES]; } TextIds;

#define WINDOW_MIDDLE 111           /* half way between LIST_TOP and LIST_BOTTOM */

/* The page of a puzzle: 26 by 19 tiles. */
#define PAGE_WIDTH 26
#define PAGE_HEIGHT 19

/* SEQ_MA1_1 in sound_data.sdat, then _2 and _3; the number counts the sequences in use. */
#define MUSIC_MA1 15

#include "../game/puzzle_path.h"

/* Finds out which puzzles may be in the list. */
extern void Puzzle_ListShown(u32 *shown);
/* Prepares the duel of a puzzle for main's duel scene. A normal duel has the opponent's level where
 * the second number goes. */
extern void Duel_SetUpPuzzle(int puzzle, int level);
extern int Duel_RunScene(void);                 /* the duel scene */
extern int SysWork_GetPartOfDay(void);                 /* the part of the day: 0 to 2 */
extern void Text_DrawWithDropShadow(TextState *text, char *string, char *tiles, int x, int y, int size);

static const TileArea titleArea = { 0, 1, 28, 2 };
static const TextIds difficultyIds = { { TEXT_BEGINNER, TEXT_INTERMEDIATE, TEXT_ADVANCED } };
static const BarCells barCells = { {
    CELL_BAR_BACK, CELL_BAR_BACK_TOUCHED, CELL_BAR_ON, CELL_BAR_ON_TOUCHED, CELL_BAR_THUMB,
    CELL_BAR_THUMB_TOUCHED,
} };
static const ButtonCells startButtonCells = { { CELL_START, CELL_START_TOUCHED } };
static const ButtonCells returnButtonCells = { { CELL_RETURN, CELL_RETURN_TOUCHED } };
static const Area listArea = { LIST_LEFT, LIST_TOP, 220, LIST_BOTTOM };
static const Area cursorArea = { 7, LIST_TOP, 224, LIST_BOTTOM };
/* In the order of ICON_...; the last one is an animation. */
#define LIST_ICONS(new) \
    { CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, CELL_SOLVED, CELL_UNSOLVED, new }
static const u16 listIcons[LANGUAGES][ICONS] = {
    LIST_ICONS(ANIMATION_NEW),
    LIST_ICONS(ANIMATION_NEW),
    LIST_ICONS(ANIMATION_NEW_GERMAN),
    LIST_ICONS(ANIMATION_NEW_FRENCH),
    LIST_ICONS(ANIMATION_NEW_ITALIAN),
    LIST_ICONS(ANIMATION_NEW_SPANISH),
};

int gOv010_PuzzlesDestructor[3] = {0};      /* the entry in the list of destructors */
Puzzles gOv010_Puzzles = {0};
/* The final 20 bytes run to the end of the overlay's .bss. Their purpose is unexplained. */
struct {
    Sprite entries[128];
    unsigned char unexplained[20];
} gOv010_PuzzleSprites = {0};

/* How far the list scrolls: the part that does not fit, rounded up to whole rows. */
int Ov010_GetPuzzleScrollMax(void) {
    int rowHeight = Ov005_GetRowHeight(gOv010_Puzzles.list);
    int max = rowHeight * Ov005_CountShownItems(gOv010_Puzzles.tree, 2) - LIST_HEIGHT;

    if (max < 0) {
        max = 0;
    } else {
        max += rowHeight - max % rowHeight;
    }
    return max;
}

/* Opens or closes a difficulty: item id, or with -1 the one in a row of the screen. Returns 1 when
 * it is open now. */
int Ov010_TogglePuzzleBranch(int row, int id) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int chosen = id;
    int opened;

    if (id < 0) {
        chosen = Ov005_GetItemInRow(puzzles->list, row);
    }
    if (Ov005_GetItemState(puzzles->tree, chosen, ITEM_OPEN) != 0) {
        Ov005_ClearItemState(puzzles->tree, chosen, ITEM_OPEN);
        puzzles->flags.findCursor = 1;
        opened = 0;
    } else {
        Ov005_SetItemState(puzzles->tree, chosen, ITEM_OPEN);
        opened = 1;
    }
    puzzles->flags.redraw = 1;
    PLAY_SOUND(SOUND_BRANCH);
    Ov010_SetScrollRange(puzzles->bar, 0, Ov010_GetPuzzleScrollMax());
    Ov005_ReadTreeRows(puzzles->list);
    puzzles->chosen = chosen;
    return opened;
}

/* Counts the items in the list from the first one with the same parent down to "last". */
int Ov010_CountShownPuzzles(Tree *tree, int last) {
    ChildCursor walk;
    int count;
    int id = Ov005_GetFirstChild(tree, Ov005_GetItemParent(tree, last), &walk);

    count = 0;
    if (Ov005_GetItemState(tree, id, ITEM_SHOWN) != 0) {
        count++;
    }
    while (id != last) {
        id = Ov005_GetNextChild(tree, &walk);
        if (id == 0) {
            count = 0;
            break;
        }
        if (Ov005_GetItemState(tree, id, ITEM_SHOWN) != 0) {
            count++;
        }
    }
    return count;
}

/* 0 to 2 for a puzzle, by the item above it; -1 when that is no difficulty. */
int Ov010_GetPuzzleDifficulty(int id) {
    int parent = Ov005_GetItemParent(gOv010_Puzzles.tree, id);

    if (Ov005_GetItemValue(gOv010_Puzzles.tree, parent) != 0) {
        return -1;
    }
    return Ov005_GetItemGroup(gOv010_Puzzles.tree, parent);
}

/* What the list shows for an item: its name, "NEW" while it was not played, and an arrow for a
 * difficulty. A puzzle that was played has a circle when it is solved, else a cross. */
char *Ov010_GetPuzzleRow(int id, int *newIcon, int *stateIcon) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int name = Ov005_GetItemValue(gOv010_Puzzles.tree, id);
    int difficulty = Ov005_GetItemGroup(gOv010_Puzzles.tree, id);
    int puzzle = (u16)Ov005_GetItemGroup(gOv010_Puzzles.tree, id);
    char *text;

    if (name != 0) {
        text = puzzles->texts + puzzles->textOffsets[name - FIRST_TEXT];
    } else {
        text = puzzles->difficulties + puzzles->difficultyOffsets[difficulty];
    }
    if (newIcon != 0) {
        if (Ov005_GetItemState(puzzles->tree, id, ITEM_UNPLAYED) != 0) {
            *newIcon = ICON_NEW;
        } else {
            *newIcon = NO_ICON;
        }
    }
    if (stateIcon != 0) {
        if (Ov005_GetChildCount(puzzles->tree, id) == 0) {
            if (Ov005_GetItemState(puzzles->tree, id, ITEM_UNPLAYED) == 0) {
                int solved = 1;

                if (!(gSave.puzzlesSolved[puzzle >> 5] & (1U << (puzzle & 31)))) {
                    solved = 0;
                }
                if (solved == 1) {
                    *stateIcon = ICON_SOLVED;
                } else {
                    *stateIcon = ICON_UNSOLVED;
                }
            } else {
                *stateIcon = NO_ICON;
            }
        } else {
            if (Ov005_GetItemState(puzzles->tree, id, ITEM_OPEN) != 0) {
                *stateIcon = ICON_OPEN;
            } else {
                *stateIcon = ICON_CLOSED;
            }
        }
    }
    return text;
}

/* A touch of a row that is wholly on the screen: chooses it, or opens it if it is chosen. */
void Ov010_OnPuzzleTouched(int id, ScrollBarArea *row) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int rowHeight = Ov005_GetRowHeight(gOv010_Puzzles.list);
    int index = 0;

    if (rowHeight > 0) {
        index = (row->top - LIST_TOP) / rowHeight;
    }
    if (puzzles->page != PAGE_LIST) {
        return;
    }
    if (row->bottom - row->top < rowHeight) {
        return;
    }
    if (index == puzzles->cursor.row) {
        puzzles->flags.confirm = 1;
        return;
    }
    Ov010_SetCursorRow(&puzzles->cursor, index);
    puzzles->chosen = id;
    PLAY_SOUND(SOUND_CURSOR);
}

struct SoundEntry;
struct SoundEntry *Ov010_OnPuzzleScrolled(void) {
    return PLAY_SOUND(SOUND_CURSOR);
}

void Ov010_OnPuzzleReturn(int state) {
    gOv010_Puzzles.flags.back = 1;
}

void Ov010_OnPuzzleStart(int state) {
    gOv010_Puzzles.flags.start = 1;
}

/* Moves and draws the list, its scroll bar and the cursor. Except while the player moves the
 * scroll bar, the list stops at whole rows. Returns the number of sprites. */
int Ov010_UpdatePuzzleList(Sprite **out) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int used, target, height;
    int x, y;

    Ov005_SendTreeListScroll(gOv010_Puzzles.list);
    used = 0;
    used += Ov010_UpdateScrollBar(gOv010_Puzzles.bar, &gOv010_Puzzles.sprites, out);
    target = Ov010_GetScrollValue(gOv010_Puzzles.bar);
    if (gOv010_Puzzles.bar->base.action != SCROLL_NONE) {
        puzzles->flags.redraw = 1;
    } else if (puzzles->list->direction == LIST_STILL) {
        height = Ov005_GetRowHeight(puzzles->list);
        if (height > 0) {
            int rest = target % height;

            if (rest >= (height >> 1)) {
                target += height;
                puzzles->flags.redraw = 1;
                target -= rest;
            } else if (rest > 0) {
                target -= rest;
                puzzles->flags.redraw = 1;
            }
            Ov010_SetScrollValue(puzzles->bar, target);
        }
    }
    Ov005_SetTreeListPosition(puzzles->list, 0, target);
    if (puzzles->flags.redraw == 1) {
        puzzles->flags.redraw = 0;
        Ov005_DrawTreeList(puzzles->list);
        Ov005_WriteTreeListMap(puzzles->list);
    }
    {
        int scrolls = Ov005_UpdateTreeList(puzzles->list, ONE_FRAME, &puzzles->sprites, out);

        used += puzzles->list->spriteCount;
        if (scrolls == 1) {
            Ov005_GetTreeListPosition(puzzles->list, &x, &y);
            Ov010_SetScrollValue(puzzles->bar, y);
            puzzles->flags.redraw = 1;
        }
    }
    if (puzzles->flags.findCursor == 1 && puzzles->flags.redraw == 0) {
        height = Ov005_GetVisibleRowCount(puzzles->list);
        for (target = 0; target < height; target++) {
            if (puzzles->chosen == Ov005_GetItemInRow(puzzles->list, target)) {
                Ov010_SetCursorRow(&puzzles->cursor, target);
                break;
            }
        }
        puzzles->flags.findCursor = 0;
    }
    Ov010_SetCursorRange(&puzzles->cursor, 0, Ov005_CountShownItems(puzzles->tree, 2) - 1);
    return used + Ov010_UpdateCursor(&puzzles->cursor, ONE_FRAME, &puzzles->sprites, out);
}

/* The keys while the list is shown. At the ends of the window, up and down move the list. Right
 * opens a difficulty or goes into it; left closes it or goes to the item above. Returns the
 * page. */
int Ov010_ReadPuzzleListKeys(void) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int page = gOv010_Puzzles.page;

    if (gOv010_Puzzles.cursor.state == CURSOR_STILL && puzzles->list->direction == LIST_STILL) {
        int id, row, i;

        row = puzzles->cursor.row;
        id = Ov005_GetItemInRow(puzzles->list, row);
        if (gKeys.pressed & KEY_B) {
            puzzles->flags.back = 1;
        } else if (gKeys.pressed & KEY_A) {
            puzzles->flags.confirm = 1;
        } else if ((gKeys.repeated & KEY_UP) && puzzles->cursor.row >= 0) {
            if (Ov010_MoveCursorUp(&puzzles->cursor) == 0) {
                Ov005_ScrollTreeListUp(puzzles->list, ROW_TIME);
            }
        } else if ((gKeys.repeated & KEY_DOWN)
            && (i = puzzles->cursor.row, i < Ov005_CountShownItems(puzzles->tree, 2) - 1)) {
            if (Ov010_MoveCursorDown(&puzzles->cursor) == 0) {
                Ov005_ScrollTreeListDown(puzzles->list, ROW_TIME);
            }
        } else if (gKeys.repeated & KEY_RIGHT) {
            if (Ov005_GetChildCount(puzzles->tree, id) > 0) {
                if (Ov005_GetItemState(puzzles->tree, id, ITEM_OPEN) == 0) {
                    Ov010_TogglePuzzleBranch(row, -1);
                } else if (row == Ov005_GetVisibleRowCount(puzzles->list) - 1) {
                    Ov005_ScrollTreeListDown(puzzles->list, ROW_TIME);
                } else {
                    Ov010_MoveCursorDown(&puzzles->cursor);
                }
            }
        } else if (gKeys.repeated & KEY_LEFT) {
            if (Ov005_GetChildCount(puzzles->tree, id) > 0
                && Ov005_GetItemState(puzzles->tree, id, ITEM_OPEN) != 0) {
                Ov010_TogglePuzzleBranch(row, -1);
            } else {
                int parent, count;

                parent = Ov005_GetItemParent(puzzles->tree, id);
                count = Ov005_GetVisibleRowCount(puzzles->list);
                if (parent != 0) {
                    for (i = 0; i < count; i++) {
                        if (parent == Ov005_GetItemInRow(puzzles->list, i)) {
                            Ov010_SetCursorRow(&puzzles->cursor, i);
                            break;
                        }
                    }
                    if (i == count) {
                        /* It is above the window: scroll until it is the first row. */
                        puzzles->chosen = parent;
                        parent = Ov005_FindItemRow(puzzles->list, parent);
                        Ov010_SetScrollValue(puzzles->bar,
                            parent * Ov005_GetRowHeight(puzzles->list));
                        puzzles->flags.redraw = 1;
                        Ov010_SetCursorRow(&puzzles->cursor, 0);
                    }
                    PLAY_SOUND(SOUND_CURSOR);
                }
            }
        }
    }
    return page;
}

/* Returns the number of sprites. */
int Ov010_UpdateStartButton(Sprite **out) {
    int used = 0;

    used += Ov010_UpdateButton(&gOv010_Puzzles.startButton, &gOv010_Puzzles.sprites, out);
    return used;
}

/* The keys while a puzzle is shown, and its button. Returns the page. */
int Ov010_ReadPuzzlePageKeys(void) {
    u16 pressed = gKeys.pressed;
    int page = gOv010_Puzzles.page;
    Puzzles *puzzles = &gOv010_Puzzles;

    if (pressed & KEY_B) {
        puzzles->flags.back = 1;
    } else if (pressed & KEY_A) {
        puzzles->flags.confirm = 1;
    }
    if (puzzles->flags.start == 1) {
        puzzles->flags.confirm = 1;
    }
    return page;
}

/* Closes the window, from above and below to its middle. Returns 1 at the end. */
int Ov010_ClosePuzzleWindow(int time) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int half;

    gOv010_Puzzles.fade -= time;
    if (gOv010_Puzzles.fade < 0) {
        puzzles->fade = 0;
    }
    half = LIST_HEIGHT * puzzles->fade / puzzles->fadeLength / 2;
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = (((WINDOW_MIDDLE - half) << 8) & 0xff00) | ((WINDOW_MIDDLE + half) & 0xff);
    if (puzzles->fade == 0) {
        puzzles->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* The other way round. */
int Ov010_OpenPuzzleWindow(int time) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int half;

    gOv010_Puzzles.fade -= time;
    if (gOv010_Puzzles.fade < 0) {
        puzzles->fade = 0;
    }
    half = LIST_HEIGHT * (puzzles->fadeLength - puzzles->fade) / puzzles->fadeLength / 2;
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = (((WINDOW_MIDDLE - half) << 8) & 0xff00) | ((WINDOW_MIDDLE + half) & 0xff);
    if (puzzles->fade != 0) {
        return 0;
    }
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = WINDOW_LIMITS(LIST_TOP, LIST_BOTTOM);
    puzzles->fadeLength = 0;
    return 1;
}

/* Sets the lower screen up, loads the tree and the texts, and makes the list. After a duel it opens
 * the difficulty of the puzzle that was played. */
int Ov010_InitPuzzles(void) {
    u32 shown[2];
    ChildCursor walk;
    Puzzles *puzzles = &gOv010_Puzzles;
    int i, size;

    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_BLDCNT = 0;
    Fill32(0, puzzles, sizeof(Puzzles));
    gOv010_Puzzles.puzzle = NO_PUZZLE;
    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_MAP(13) | BG_TILES(4));
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(15) | BG_TILES(0));
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    Palette_MakeGradient(DB_BG_PALETTE(1), 0x1fff, 0xff);
    Palette_MakeGradient(DB_BG_PALETTE(13), 0x1fff, 0x100);
    CardData_SetWork(&gOv010_Puzzles.gameText);
    gOv010_Puzzles.gameText.language = gSave.language;
    SpriteList_Create(ENGINE_SUB);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv010_Puzzles.sprites, 0, 128, 1);
    REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
    REG_DB_MOSAIC_BG = 0;
    REG_DB_MOSAIC_OBJ = 0;

    gOv010_Puzzles.bar = &gOv010_ScrollBar;
    Ov010_ClearScrollBar(&gOv010_ScrollBar);
    Ov010_ClearButton(&gOv010_Puzzles.returnButton);
    gOv010_Puzzles.tree = &gOv005_Tree;
    gOv010_Puzzles.list = &gOv005_TreeList;
    {
        Area area = listArea;
        TextIds ids;

        Ov005_ClearTree(&gOv005_Tree);
        Ov005_LoadTree(gOv010_Puzzles.tree, gPuzzleTreeFile.path);
        Puzzle_ListShown(shown);
        Copy32(shown, gSave.puzzlesShown, sizeof(shown));
        for (i = 1; i <= Ov005_GetTreeItemCount(puzzles->tree); i++) {
            int puzzle;

            Ov005_GetItemValue(puzzles->tree, i);
            Ov005_GetItemGroup(puzzles->tree, i);
            puzzle = (u16)Ov005_GetItemGroup(gOv010_Puzzles.tree, i);
            if (Ov005_GetChildCount(puzzles->tree, i) == 0) {
                int parent;
                int isShown = (shown[puzzle >> 5] & (1U << (puzzle & 31))) ? 1 : 0;

                parent = Ov005_GetItemParent(puzzles->tree, i);
                if (isShown == 1) {
                    Ov005_SetItemState(puzzles->tree, i, ITEM_SHOWN);
                    while (parent != 0) {
                        Ov005_SetItemState(puzzles->tree, parent, ITEM_SHOWN);
                        parent = Ov005_GetItemParent(puzzles->tree, parent);
                    }
                    {
                        int found, child, above;
                        int played;

                        above = Ov005_GetItemParent(puzzles->tree, i);
                        played = (gSave.puzzlesPlayed[puzzle >> 5]
                            & (1U << (puzzle & 31))) ? 1 : 0;
                        if (played == 0) {
                            Ov005_SetItemState(puzzles->tree, i, ITEM_UNPLAYED);
                        } else {
                            Ov005_ClearItemState(puzzles->tree, i, ITEM_UNPLAYED);
                        }
                        while (above != 0) {
                            found = 0;
                            child = Ov005_GetFirstChild(puzzles->tree, above, &walk);
                            while (child != 0) {
                                if (Ov005_GetItemState(puzzles->tree, child, ITEM_UNPLAYED) != 0) {
                                    if (Ov005_GetItemState(puzzles->tree, child, ITEM_SHOWN)
                                        != 0) {
                                        found = 1;
                                        break;
                                    }
                                }
                                child = Ov005_GetNextChild(puzzles->tree, &walk);
                            }
                            if (found == 1) {
                                Ov005_SetItemState(puzzles->tree, above, ITEM_UNPLAYED);
                            } else {
                                Ov005_ClearItemState(puzzles->tree, above, ITEM_UNPLAYED);
                            }
                            above = Ov005_GetItemParent(puzzles->tree, above);
                        }
                    }
                }
            }
            if (Ov005_GetChildCount(puzzles->tree, i) > 0) {
                Ov005_ClearItemState(puzzles->tree, i, ITEM_OPEN);
            }
        }

        /* All texts, each at a multiple of four bytes. */
        size = 0;
        for (i = 0; i < TEXTS; i++) {
            puzzles->textOffsets[i] = size;
            size = (size + Strlen(GameText_Get(i + FIRST_TEXT)) + 4) & ~3;
        }
        puzzles->texts = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, puzzles->texts, size);
        ids = difficultyIds;
        size = 0;
        for (i = 0; i < DIFFICULTIES; i++) {
            puzzles->difficultyOffsets[i] = size;
            size = (size + Strlen(GameText_Get(ids.ids[i])) + 4) & ~3;
        }
        puzzles->difficulties = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, puzzles->difficulties, size);
        for (i = 0; i < TEXTS; i++) {
            STD_CopyString(puzzles->texts + puzzles->textOffsets[i],
                GameText_Get(i + FIRST_TEXT));
        }
        for (i = 0; i < DIFFICULTIES; i++) {
            STD_CopyString(puzzles->difficulties + puzzles->difficultyOffsets[i],
                GameText_Get(ids.ids[i]));
        }

        Ov005_InitTreeList(puzzles->list, puzzles->tree, &area, 0, 15, Ov010_GetPuzzleRow);
        puzzles->list->levels = 2;
        Ov005_SetTouchCallback(puzzles->list, Ov010_OnPuzzleTouched);
        Ov005_SetScrollCallback(puzzles->list, Ov010_OnPuzzleScrolled);
        if (gSharedState.duelResult != 0) {
            int i, count, name, puzzle, id;

            count = 0;              /* the row of the puzzle, but nothing uses it */
            for (i = 1; i <= Ov005_GetTreeItemCount(puzzles->tree); i++) {
                name = Ov005_GetItemValue(puzzles->tree, i);
                Ov005_GetItemGroup(puzzles->tree, i);
                puzzle = (u16)Ov005_GetItemGroup(gOv010_Puzzles.tree, i);
                if (name != 0 && puzzle == gSharedState.puzzle) {
                    count += Ov010_CountShownPuzzles(puzzles->tree, i);
                    break;
                }
            }
            if (i <= Ov005_GetTreeItemCount(puzzles->tree)) {
                id = Ov005_GetItemParent(puzzles->tree, i);
                while (id != 0) {
                    Ov005_SetItemState(puzzles->tree, id, ITEM_OPEN);
                    count += Ov010_CountShownPuzzles(puzzles->tree, id);
                    id = Ov005_GetItemParent(puzzles->tree, id);
                }
            }
            gSharedState.duelResult = 0;
        }
        puzzles->page = 0;
        return 1;
    }
}

/* Loads the pictures, places the parts of the lower screen and starts the music. */
int Ov010_LoadPuzzleGraphics(void) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int i;

    Ov010_LoadSpriteGraphics(VRAM_2D_SUB, 0, 0);
    Ov010_LoadSpriteBanks(&gOv010_Puzzles.animationFile, &gOv010_Puzzles.cellFile,
        &gOv010_Puzzles.animationBank, &gOv010_Puzzles.cellBank);
    for (i = 0; i < ICONS; i++) {
        switch (i) {
        case ICON_NEW:
            NNS_G2dInitCellAnimation(&puzzles->newIcon,
                NNS_G2dGetAnimSequenceByIdx(puzzles->animationBank,
                    listIcons[gSave.language][i]),
                puzzles->cellBank);
            NNS_G2dSetCellAnimationSpeed(&puzzles->newIcon, FX(1));
            puzzles->newIcon.control.active = 1;
            puzzles->iconCells[i] = puzzles->newIcon.cell;
            break;
        default:
            puzzles->iconCells[i] = NNS_G2dGetCellDataByIdx(puzzles->cellBank,
                listIcons[gSave.language][i]);
            break;
        }
    }
    Ov005_SetTreeListIcons(puzzles->list, ICONS_PER_ROW, puzzles->iconCells, puzzles->animationBank,
        puzzles->cellBank);
    {
        BarCells cells = barCells;

        Ov010_PlaceScrollBarPart(puzzles->bar, BAR_PART_BACK, BAR_X, 35);
        Ov010_PlaceScrollBarPart(puzzles->bar, BAR_PART_ON, BAR_X, 164);
        Ov010_PlaceScrollBarPart(puzzles->bar, BAR_PART_TRACK, BAR_X, 35);
        Ov010_SetScrollRange(puzzles->bar, 0, Ov010_GetPuzzleScrollMax());
        Ov010_SetScrollPage(puzzles->bar, LIST_HEIGHT);
        Ov010_SetScrollBarCells(puzzles->bar, puzzles->cellBank, cells.cells);
    }
    {
        ButtonCells cells = returnButtonCells;

        Ov010_SetButtonCells(&puzzles->returnButton, puzzles->cellBank, cells.cells);
        Ov010_SetButtonArea(&puzzles->returnButton, BAR_X, 4, 24, 24);
        Ov010_SetButtonCallback(&puzzles->returnButton, Ov010_OnPuzzleReturn, CALL_ON_RELEASE);
        Ov010_SetButtonKind(&puzzles->returnButton, BUTTON_PUSH);
    }
    {
        ButtonCells cells = startButtonCells;

        Ov010_SetButtonCells(&puzzles->startButton, puzzles->cellBank, cells.cells);
        Ov010_SetButtonArea(&puzzles->startButton, 7, 144, 218, 16);
        Ov010_SetButtonCallback(&puzzles->startButton, Ov010_OnPuzzleStart, CALL_ON_RELEASE);
        Ov010_SetButtonKind(&puzzles->startButton, BUTTON_PUSH);
    }
    {
        Area area = cursorArea;

        Ov010_InitCursor(&puzzles->cursor, puzzles->animationBank, puzzles->cellBank);
        Ov010_SetCursorArea(&puzzles->cursor, &area);
        puzzles->cursor.disabled = 0;
        Ov005_ReadTreeRows(puzzles->list);
        Ov005_DrawTreeList(puzzles->list);
        Ov005_WriteTreeListMap(puzzles->list);
    }
    {
        TileArea area = titleArea;

        Ov010_DrawTitle(TITLE_PUZZLE, SUB_BG1, &area, 1, 1);
    }

    /* The same picture on two layers: BG2 covers what the list has outside its window. */
    Ov010_LoadBackground(SUB_BG2, 1, BG_FILE_PUZZLE);
    Ov010_LoadBackground(SUB_BG3, 1, BG_FILE_PUZZLE);
    REG_DB_WININ = (REG_DB_WININ & ~WINDOW_0_MASK)
        | (PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ | WINDOW_EFFECTS);
    REG_DB_WINOUT = (REG_DB_WINOUT & ~WINDOW_0_MASK) | ALL_PLANES;
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = WINDOW_LIMITS(LIST_TOP, LIST_BOTTOM);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    puzzles->bar->disabled = 1;
    puzzles->cursor.disabled = 1;
    Sound_PlayMusic(SysWork_GetPartOfDay() + MUSIC_MA1, 1, 0, -1);
    return 1;
}

/* The lower screen comes out of black as bright as the upper one. */
int Ov010_FadePuzzlesIn(void) {
    int used = 0;
    Sprite *out = gOv010_PuzzleSprites.entries;
    Puzzles *puzzles = &gOv010_Puzzles;
    int brightness = GXx_GetMasterBrightness_(REG_MASTER_BRIGHT);

    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(ALL_PLANES);
    ((volatile BgPriority *)&REG_DB_BG0CNT)->priority = 2;
    ((volatile BgPriority *)&REG_DB_BG1CNT)->priority = 0;
    ((volatile BgPriority *)&REG_DB_BG2CNT)->priority = 1;
    ((volatile BgPriority *)&REG_DB_BG3CNT)->priority = 3;
    REG_DB_BG0OFS = SCROLL_Y(-LIST_TOP);
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    REG_DB_DISPCNT |= DISPLAY_ON;
    NNS_G2dApplyOamManagerToHW(&gOv010_Puzzles.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Puzzles.sprites);
    used += Ov010_UpdatePuzzleList(&out);
    used += Ov010_UpdateButton(&gOv010_Puzzles.returnButton, &gOv010_Puzzles.sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&puzzles->sprites, gOv010_PuzzleSprites.entries, (u16)used);
    }
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (gOv010_Scene.fade == 0) {
        int page = PAGE_LIST;

        puzzles->bar->disabled = 0;
        puzzles->cursor.disabled = 0;
        puzzles->page = page;
    }
    return 1;
}

static inline void startFade(int length) {
    gOv010_Puzzles.fade = gOv010_Puzzles.fadeLength = length;
}

/* Runs until the player leaves the list or starts a puzzle: drawing, keys, and the way from page to
 * page. */
int Ov010_UpdatePuzzles(void) {
    Puzzles *puzzles = &gOv010_Puzzles;
    int used = 0;
    Sprite *out = gOv010_PuzzleSprites.entries;
    int left = used;
    int page = gOv010_Puzzles.page;

    NNS_G2dApplyOamManagerToHW(&gOv010_Puzzles.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Puzzles.sprites);
    switch (gOv010_Puzzles.page) {
    case PAGE_LIST:
        used += Ov010_UpdatePuzzleList(&out);
        break;
    case PAGE_LIST_CLOSES:
        if (Ov010_ClosePuzzleWindow(ONE_FRAME) == 0) {
            used += Ov010_UpdatePuzzleList(&out);
        } else {
            int id = Ov005_GetItemInRow(puzzles->list, puzzles->cursor.row);
            int name = Ov005_GetItemValue(puzzles->tree, id);
            char *text;
            char *vram;
            TileArea area;

            Ov005_GetItemGroup(puzzles->tree, id);
            Ov005_GetItemGroup(gOv010_Puzzles.tree, id);
            text = puzzles->texts + puzzles->textOffsets[name - FIRST_TEXT];
            vram = Vram_GetBankBaseCD();
            Text_GetWidth(text, 14);
            Ov010_ClearTiles(SUB_BG0, 0, 0x400);
            Ov010_ClearMap(SUB_BG0);
            Text_InitArea(&gTextState, PAGE_WIDTH, PAGE_HEIGHT);
            Text_SetLanguage(gSave.language);
            gTextState.flags &= ~TEXT_ONE_LINE;
            Text_SetDelay(&gTextState, 4);
            Text_StartTyping(&gTextState, text, vram + TILE_SIZE, 4, 20, 14, Text_DrawWithOutline);
            /* The name has other colours than the lines further down. */
            area.x = 1;
            area.y = 4;
            area.width = PAGE_WIDTH;
            area.height = 6;
            Ov010_WriteMap(SUB_BG0, &area, 1, 13);
            area.x = 1;
            area.y = 10;
            area.width = PAGE_WIDTH;
            area.height = 13;
            Ov010_WriteMap(SUB_BG0, &area, 1 + 6 * PAGE_WIDTH, 15);
            REG_DB_BG0OFS = 0;
            page = PAGE_PUZZLE_OPENS;
        }
        break;
    case PAGE_PUZZLE_OPENS:
        startFade(ONE_FRAME);       /* opens the window at once */
        while (Ov010_OpenPuzzleWindow(ONE_FRAME) == 0) {
        }
        if (Text_UpdateTyping(&gTextState) == 1) {
            char *vram = Vram_GetBankBaseCD();
            char *text;
            int x;

            Text_InitArea(&gTextState, PAGE_WIDTH, PAGE_HEIGHT);
            Text_SetLanguage(gSave.language);
            gTextState.flags &= ~TEXT_ONE_LINE;
            text = puzzles->texts + puzzles->textOffsets[TEXT_TRY];
            Text_Draw(&gTextState, text, vram + TILE_SIZE, 4, 60, 12);
            CardData_SetWork(&puzzles->gameText);
            puzzles->gameText.language = gSave.language;
            text = GameText_Get(TEXT_OK);
            x = ((218 - Text_GetWidth(text, 14)) >> 1) - 5;
            Text_DrawWithDropShadow(&gTextState, text, vram + TILE_SIZE, x, 112, 14);
            page = PAGE_PUZZLE;
        }
        break;
    case PAGE_PUZZLE:
        used += Ov010_UpdateStartButton(&out);
        break;
    case PAGE_PUZZLE_CLOSES:
        if (Ov010_ClosePuzzleWindow(ONE_FRAME) == 0) {
            used += Ov010_UpdateStartButton(&out);
        } else if (puzzles->puzzle == NO_PUZZLE) {
            Ov010_ClearMap(SUB_BG0);
            puzzles->flags.redraw = 1;
            Ov005_ReadTreeRows(puzzles->list);
            puzzles->bar->disabled = 0;
            puzzles->cursor.disabled = 0;
            page = PAGE_LIST_OPENS;
            startFade(PAGE_FADE);
        } else {
            Ov005_GetItemInRow(puzzles->list, puzzles->cursor.row);
            Duel_SetUpPuzzle(puzzles->puzzle, puzzles->level);
            gOv010_Scene.next = Duel_RunScene;
            page = PAGE_LEFT;
            left = 1;
        }
        break;
    case PAGE_LIST_OPENS:
        used += Ov010_UpdatePuzzleList(&out);
        if (Ov010_OpenPuzzleWindow(ONE_FRAME) == 1) {
            page = PAGE_LIST;
        }
        break;
    }
    used += Ov010_UpdateButton(&puzzles->returnButton, &puzzles->sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&puzzles->sprites, gOv010_PuzzleSprites.entries, (u16)used);
    }
    if (Touch_IsHeld() == 0) {
        switch (puzzles->page) {
        case PAGE_LIST:
            page = Ov010_ReadPuzzleListKeys();
            break;
        case PAGE_PUZZLE:
            page = Ov010_ReadPuzzlePageKeys();
            break;
        }
    }
    if (puzzles->flags.back == 1) {
        PLAY_SOUND(SOUND_RETURN);
        puzzles->flags.back = 0;
        switch (puzzles->page) {
        case PAGE_LIST:
            puzzles->bar->disabled = 1;
            left = 1;
            puzzles->cursor.disabled = 1;
            puzzles->page = PAGE_LIST_CLOSES;   /* the last line of the function undoes this */
            break;
        case PAGE_PUZZLE:
            puzzles->puzzle = NO_PUZZLE;
            startFade(PAGE_FADE);
            page = PAGE_PUZZLE_CLOSES;
            break;
        }
    }
    if (puzzles->flags.confirm == 1) {
        int id, row, puzzle;

        row = puzzles->cursor.row;
        id = Ov005_GetItemInRow(puzzles->list, row);
        Ov005_GetItemValue(puzzles->tree, id);
        Ov005_GetItemGroup(puzzles->tree, id);
        puzzle = (u16)Ov005_GetItemGroup(gOv010_Puzzles.tree, id);
        puzzles->flags.confirm = 0;
        switch (puzzles->page) {
        case PAGE_LIST:
            if (Ov005_GetChildCount(puzzles->tree, id) == 0) {
                startFade(PAGE_FADE);
                puzzles->bar->disabled = 1;
                puzzles->cursor.disabled = 1;
                PLAY_SOUND(SOUND_DECIDE);
                page = PAGE_LIST_CLOSES;
            } else {
                Ov010_TogglePuzzleBranch(row, -1);
            }
            break;
        case PAGE_PUZZLE: {
            int solved = 1;

            if (!(gSave.puzzlesSolved[puzzle >> 5] & (1U << (puzzle & 31)))) {
                solved = 0;
            }
            puzzles->puzzle = puzzle;
            if (solved != 0) {
                puzzles->level = 0;
            } else {
                puzzles->level = Ov010_GetPuzzleDifficulty(id) + 1;
            }
            startFade(PAGE_FADE);
            PLAY_SOUND(SOUND_DECIDE);
            page = PAGE_PUZZLE_CLOSES;
            break;
        }
        }
    }
    NNS_G2dTickCellAnimation(&puzzles->newIcon, ONE_FRAME);
    puzzles->iconCells[ICON_NEW] = puzzles->newIcon.cell;
    puzzles->page = page;
    return left;
}

int Ov010_FadePuzzlesOut(void) {
    int brightness;
    Puzzles *puzzles = &gOv010_Puzzles;
    Sprite *out;
    int used;

    brightness = GXx_GetMasterBrightness_(REG_MASTER_BRIGHT);
    out = gOv010_PuzzleSprites.entries;
    used = 0;
    NNS_G2dApplyOamManagerToHW(&gOv010_Puzzles.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Puzzles.sprites);
    switch (gOv010_Puzzles.page) {
    case PAGE_LIST_CLOSES:
        used += Ov010_UpdatePuzzleList(&out);
        break;
    case PAGE_LEFT:
        used += Ov010_UpdateStartButton(&out);
        break;
    }
    used += Ov010_UpdateButton(&puzzles->returnButton, &puzzles->sprites, &out);
    if (used > 0) {
        NNS_G2dEntryOamManagerOam(&puzzles->sprites, gOv010_PuzzleSprites.entries, (u16)used);
    }
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (gOv010_Scene.fade == 0) {
        REG_DB_DISPCNT &= ~PLANES_MASK;
    }
    return 1;
}

static inline int hasBit(u32 *bits, int id) {
    return (bits[id >> 5] & (1 << (id & 31))) ? 1 : 0;
}

/* Marks the difficulties whose puzzles are all solved, and frees what the scene loaded. */
int Ov010_FinishPuzzles(void) {
    ChildCursor walk;
    u16 difficulties[4];
    Puzzles *puzzles = &gOv010_Puzzles;
    Save *save = &gSave;
    int count, i, id, j, done;
    u16 puzzle;

    Ov010_FreeSpriteBanks(&gOv010_Puzzles.animationFile, &gOv010_Puzzles.cellFile,
        &gOv010_Puzzles.animationBank, &gOv010_Puzzles.cellBank);
    count = 0;
    difficulties[0] = Ov005_GetFirstChild(gOv010_Puzzles.tree, count, &walk);
    do {
        count++;
        difficulties[count] = Ov005_GetNextChild(puzzles->tree, &walk);
        if (difficulties[count] == 0) {
            break;
        }
    } while (count < 4);
    save->puzzlesComplete |= -1;
    for (i = 1; i <= Ov005_GetTreeItemCount(puzzles->tree); i++) {
        Ov005_GetItemGroup(puzzles->tree, i);
        puzzle = Ov005_GetItemGroup(gOv010_Puzzles.tree, i);
        done = 1;
        if (Ov005_GetChildCount(puzzles->tree, i) > 0) {
            continue;
        }
        if (Ov005_GetItemState(puzzles->tree, i, ITEM_UNPLAYED) != 0) {
            done = 0;
        }
        if (hasBit(gSave.puzzlesSolved, puzzle) == 0) {
            done = 0;
        }
        if (done) {
            continue;
        }
        id = Ov005_GetItemParent(puzzles->tree, i);
        while (Ov005_GetItemParent(puzzles->tree, id) > 0) {
            id = Ov005_GetItemParent(puzzles->tree, id);
        }
        for (j = 0; j < count; j++) {
            if (id == difficulties[j]) {
                save->puzzlesComplete &= ~(1 << j);
                break;
            }
        }
    }
    Ov005_FreeTreeList(puzzles->list);
    Ov005_FreeTree(puzzles->tree);
    Memory_FreeBlock(puzzles->texts);
    Memory_FreeBlock(puzzles->difficulties);
    return 1;
}

/* Does nothing, as the three destructors are empty. */
Puzzles *Ov010_DestructPuzzles(Puzzles *puzzles) {
    Ov010_DestructCursor(&puzzles->cursor);
    Ov010_DestructButton(&puzzles->startButton);
    Ov010_DestructButton(&puzzles->returnButton);
    return puzzles;
}
