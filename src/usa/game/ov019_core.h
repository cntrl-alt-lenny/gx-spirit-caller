/* game/ov019_core.h: overlay 19, the list of duelists.
 *
 * The lower screen lists the people the player has met in a duel, with the number of duels won,
 * lost and drawn, and an icon for the place where they are. The upper screen shows the portrait,
 * the name, the deck and the strength of the chosen one. With the "go" button the player walks
 * there: the scene ends and the map takes the duelist from gSharedState. Without duelists a dialog
 * says so and the scene ends.
 *
 * The files are in /MyRoom/PDA ("senseki" is a record of results); the table of scenes in main
 * (gSceneTable) calls the scene "duelist list". A duelist is a number from 1 to 95; game text
 * 0x578 + the number is the name. */
#ifndef GAME_OV019_CORE_H_
#define GAME_OV019_CORE_H_

#include "../game/system_calls.h"
#include "../game/story_events.h"
#include "../game/duelist.h"
#include "../game/deck.h"
#include "../game/card_files.h"
#include "pda_screen.h"

/* Some duelists. They get another number when the story changes them. */
enum {
    DUELIST_JADEN = 1,
    DUELIST_SYRUS = 2,
    DUELIST_CHUMLEY = 3,
    DUELIST_CHAZZ = 5,
    DUELIST_ZANE = 7,
    DUELIST_HASSLEBERRY = 0x13,
    DUELIST_CROWLER = 0x19,
    DUELIST_BLAIR = 0x2d,
    DUELIST_DON_ZALOOG = 0x37,
    DUELIST_DARK_ZANE = 0x3f,
    DUELIST_BANNER = 0x48,
    DUELIST_BLAIR_2 = 0x49,
    DUELIST_SYRUS_2 = 0x4a,
    DUELIST_CHAZZ_2 = 0x4b,
    DUELIST_WINGED_KURIBOH = 0x5c,
    DUELIST_OJAMA_YELLOW = 0x5d,
    DUELIST_CHUMLEY_2 = 0x5e,
    DUELIST_NUMBERS = 0x60
};

/* The three numbers of Duelist_GetRecord. */
enum { RECORD_WINS, RECORD_LOSSES, RECORD_DRAWS };

/* Texts of the game. */
enum {
    TEXT_DUELISTS = 0x578,          /* the names */
    TEXT_SHORT_DUELISTS = 0x5dc,
    TEXT_NAME = 0x6cc,
    TEXT_DECK = 0x6cd,
    TEXT_DUELIST_INFO = 0x6cf,
    TEXT_STRENGTH = 0x6d0,
    TEXT_NO_DUELISTS = 0x6d2        /* "There is no duelist info." */
};

typedef struct {
    u16 duelist;
    u16 pad02;
    int showPlace;                  /* the player may see where the duelist is, and go there */
    u16 place;                      /* 0: not known; up to 15: outside; from 16: inside */
    u16 pad0a;
} ListEntry;

/* DuelistList.state and what Ov019_DoListAction can do. */
enum { LIST_FADE_IN, LIST_RUN, LIST_FADE_OUT };
enum { LIST_BACK, LIST_GO, LIST_SHOW_INFO };

/* DuelistList.button: the button with the frame, chosen with the keys. */
enum { BUTTON_NONE, BUTTON_GO, BUTTON_BACK };

#define ROWS 6                      /* on the screen */
#define LIST_ENTRIES 88
typedef struct DuelistList {
    int state;
    int timer;
    int count;
    int top;                        /* the entry in the first row */
    int cursor;                     /* the chosen row */
    ListEntry entries[LIST_ENTRIES];
    int button;                     /* 0x434 */
    int scrolling;                  /* SCROLL_..., while the scroll bar is touched */
    int cursorCopy;                 /* 0x43c: not updated by a touch; never read */
    PdaSprites sprites;             /* 0x440 */
} DuelistList;                      /* 0x4c4 bytes */
extern DuelistList gOv019_List;

/* The rows of the list. They are sprites; tiles count in steps of 128 bytes. */
#define ROW_HEIGHT 24
#define DRAWN_ROWS 8                /* there are tiles for so many: entry % 8 */
#define NAMES_TILE 0x348
#define NAME_TILES 12               /* of one row */
#define NUMBERS_TILE 0x3a8          /* three for each row: won, lost, drawn */
#define FIRST_PLACE_INSIDE 16       /* recorded area */

/* The number of rows that show an entry. */
#define SHOWN_ROWS(list) ((list)->count > ROWS ? ROWS : (list)->count)

typedef struct DuelistInfo {
    FigureSprites portrait;
    FigureSprites spirit;           /* 0x5c: beside Jaden or Chazz */
    int duelistChanged;             /* 0xb8: the texts have to be drawn */
    int portraitChanged;            /* 0xbc: after that, the portrait has to be loaded */
    int duelist;                    /* 0xc0 */
    int x;                          /* 0xc4: the portrait slides in from the left */
    int unkc8;
} DuelistInfo;                      /* 0xcc bytes */
extern DuelistInfo gOv019_Info;
/* Its texts: tiles of BG1 of the main engine. */
#define INFO_COLUMNS 20
#define INFO_NAME_TILE 44
#define INFO_DECK_TILE 84
#define INFO_STARS_TILE 124
#define INFO_STARS_COLUMNS 10

#define PORTRAIT_PICTURE_OFFSET 0x1e00
#define PORTRAIT_X 80
#define PORTRAIT_START_X -128

extern Dialog gOv019_Dialog;
extern CardFiles gOv019_GameText;
extern char gOv019_TextBuffer[0x500];
extern char *gOv019_PortraitPalettes[2];    /* nclr files, until the vertical blank */

extern SceneState gOv019_SceneState;
extern SceneStep gOv019_DuelistListSteps[];

extern Button gOv019_BackButton;
extern Button gOv019_GoButton[3];   /* the other two are the arrows of the scroll bar; not used */

extern const SpriteFiles gOv019_PdaSpriteFiles;
extern const ScrollBarArea gOv019_ScrollBarAreas[SCROLL_AREAS];
extern const int gOv019_FloatOffsets[8];    /* pixels */
typedef struct {
    char *texts[6];
} Strengths;
extern const Strengths gOv019_Strengths;            /* no star to five stars */

/* Paths: /MyRoom/PDA/..., /Common/dialog_..., and the portraits, /Bustup/bu%03d, with a
 * Japanese (J) and another (E) version for one duelist. */
extern char gOv019_PathSensekiUe[];         /* upper background */
extern char gOv019_PathSensekiSita[];       /* lower background */
extern char gOv019_PathSensekiIta[];        /* the plate of a row */
extern char gOv019_PathNameBar[];
extern char gOv019_PathTuyosaBar[];         /* "tsuyosa" is strength */
extern char gOv019_PathBustupNcer[], gOv019_PathBustupNanr[], gOv019_PathBustupNcgr[],
    gOv019_PathBustupNclr[];
extern char gOv019_PathBustupJNcer[], gOv019_PathBustupJNanr[], gOv019_PathBustupJNcgr[],
    gOv019_PathBustupJNclr[];
extern char gOv019_PathBustupENcer[], gOv019_PathBustupENanr[], gOv019_PathBustupENcgr[],
    gOv019_PathBustupENclr[];
extern char gOv019_PathDialogBase[], gOv019_PathDialogUnite[];
extern char gOv019_NumberFormat[];          /* "%02d" */

/* The steps, in order. */
extern int Ov019_InitDuelistList(void);
extern int Ov019_UpdateDuelistList(void);
extern int Ov019_FinishDuelistList(void);

extern int Ov019_IsTouchInRect(Button *button);
extern int Ov019_IsReleaseInRect(Button *button);
extern void Ov019_DrawNumber(char *tiles, int number);
extern void Ov019_AddNumberSprite(int x, int y, int priority, int number, int palette);
extern void Ov019_DrawSpriteText(int tile, char *buffer, char *text, int size);
extern void Ov019_AddTextSprites(int x, int y, int tile, int palette, int width);

/* The list. */
extern int Ov019_InitList(DuelistList *list);
extern int Ov019_FreeListSprites(DuelistList *list);
extern int Ov019_AddListSprites(DuelistList *list);
extern int Ov019_UpdateList(DuelistList *list);
extern int Ov019_ReadListInput(DuelistList *list);
extern int Ov019_DoListAction(DuelistList *list, int action);
extern void Ov019_CollectDuelists(DuelistList *list);
extern int Ov019_CanListDuelist(DuelistList *list, int duelist, int count);
extern void Ov019_DrawListRow(DuelistList *list, int duelist, int slot);
extern int Ov019_SetScrollBar(DuelistList *list);
extern int Ov019_GetTouchedRow(DuelistList *list);
/* A frame of -1 plays the animation. */
extern void Ov019_AddSprite(DuelistList *list, int animation, int frame, Button *place);
extern void Ov019_AddSpriteAt(DuelistList *list, int animation, int frame, u16 x, int y,
    int priority, int order);
extern void Ov019_AddButtonSprite(DuelistList *list, int animation, int frame, Button *button,
    int dx, int dy);

/* The upper screen. */
extern int Ov019_InitInfo(DuelistInfo *info);
extern int Ov019_FreePortraits(DuelistInfo *info);
extern int Ov019_AddPortraitSprites(DuelistInfo *info);
extern int Ov019_UpdateInfo(DuelistInfo *info);
extern void Ov019_DrawInfo(DuelistInfo *info);
extern int Ov019_HasSpirit(DuelistInfo *info, int duelist);
extern int Ov019_GetPortrait(DuelistInfo *info);
extern void Ov019_LoadPortraits(DuelistInfo *info);
extern void Ov019_SendPortraitPalettes(void);
extern void Ov019_ShowTiles(u16 *map, u16 tile, int width, int height, int palette);

/* The dialog. */
extern int Ov019_OpenDialog(Dialog *dialog, int flags, char *text);
extern int Ov019_CloseDialog(Dialog *dialog);
extern int Ov019_UpdateDialog(Dialog *dialog);
extern int Ov019_AddDialogSprites(Dialog *dialog);

extern int Duelist_GetRecord(int duelist, int result);
extern int Duelist_GetPerson(int duelist);      /* the same number for all numbers of one person */
/* Duelist_IsPlaceVisible  ListEntry.showPlace */
extern int Duelist_GetRecordedArea(int duelist);      /* recorded area */
/* Story_GetPhase  one of eight parts, from 1 */
extern int Deck_ChooseForPerson(int person, int phase, int chapter, int part, int firstOnly);
extern char *Deck_GetName(int index);       /* its name */
/* Deck_GetLevel  its level */
extern int Deck_LevelToStars(int level);        /* the number of stars */

/* SysWork_GetTime  the time of the day */
#define DAY_OVER 0xff

/* What it stands for is not known; with it the player can still go out when the day is over. */
#define SYSTEM_FLAG_24() (GetSystemWork()->staysUp)

extern void Ov019_ConstructDialog(void *obj);
extern void Ov019_ConstructInfo(void *obj);
extern void Ov019_ConstructList(void *obj);
extern void Ov019_DestructDialog(void *unused);
extern void Ov019_DestructInfo(void *unused);
extern void Ov019_DestructList(void *unused);

#endif /* GAME_OV019_CORE_H_ */
