/* game/ov017_core.h: overlay 17, the closet.
 *
 * The upper screen shows the player with their clothes, duel disk and spirit, and beside them the
 * name, the deck and the title. The lower screen shows the status (points, levels, the effect of
 * the spirit, the play time) and five buttons. Four of them open a list to choose other clothes,
 * another disk, spirit or title; the last one ends the scene, and the choice is saved.
 *
 * The files are in /Closet and /CharaMake: "huku" is clothes, "seirei" spirit, "syougo" title. */
#ifndef GAME_OV017_CORE_H_
#define GAME_OV017_CORE_H_

#include "game/card_files.h"
#include "pda_screen.h"

/* Texts of the game. */
enum {
    TEXT_STATUS = 0x6c3,
    TEXT_YOUR_DP = 0x6c4,
    TEXT_SPIRIT = 0x6c5,
    TEXT_SCHOOL_LEVEL = 0x6c6,
    TEXT_WIFI_LEVEL = 0x6c7,
    TEXT_NEXT_LEVEL = 0x6c8,
    TEXT_DP = 0x6c9,                /* "%d DP" */
    TEXT_EXPERIENCE = 0x6cb,        /* "%d EXP." */
    TEXT_NAME = 0x6cc,              /* and then "Deck" and "Title" */
    TEXT_NEW_TITLE = 0x6d1,         /* "Acquired new title." */
    TEXT_TITLES = 0x76c,            /* + 1 to 44 */
    TEXT_SPIRIT_EFFECTS = 0x79f,    /* + 1 to 16; 0 is "None" */
    TEXT_CLOTHES = 0x7bc,           /* + 1 to 12 */
    TEXT_DISKS = 0x7d0              /* + 1 to 8 */
};

/* PlayerTitle_Unlock: the number of a title from 0. */
enum {
    TITLE_CARD_COMPLETER = 4,
    TITLE_SPELL_COLLECTOR,
    TITLE_TRAP_COLLECTOR,
    TITLE_MONSTER_COLLECTOR,
    TITLE_SPIRIT_FRIEND = 12,
    TITLE_SPIRIT_MESSENGER,
    TITLE_SPIRIT_SUMMONER,
    TITLE_SPIRIT_KING,
    TITLE_PRINCE_OF_SUMMONING = 18,
    TITLE_KING_OF_SUMMONING,
    TITLE_PRINCE_OF_SPELLS,
    TITLE_KING_OF_SPELLS,
    TITLE_PRINCE_OF_TRAPS,
    TITLE_KING_OF_TRAPS,
    TITLE_DUEL_ADMIRER = 25,
    TITLE_KING_OF_DUELS,
    TITLE_DROPOUT_BOY,
    TITLE_NOVICE_DUELIST,
    TITLE_MID_CLASS_DUELIST,
    TITLE_FIRST_CLASS_DUELIST,
    TITLE_CHARISMATIC_DUELIST,
    TITLE_PRO_DUELIST,
    TITLE_DISK_COLLECTOR = 34,
    TITLE_DISK_USER,
    TITLE_CLOTHES_COLLECTOR,
    TITLE_FASHIONABLE_DUELIST
};

#define CLOTHES_KINDS 12
#define DISK_KINDS 8
#define SPIRITS 16
#define TITLE_BITS 64

/* With these two coats the player has no duel disk. */
enum { CLOTHES_DUEL_COAT = 6, CLOTHES_TITAN_COAT = 11 };
#define HIDES_DISK(clothes) ((clothes) == CLOTHES_DUEL_COAT || (clothes) == CLOTHES_TITAN_COAT)

/* The player has a spirit, or could choose one. */
#define HAS_SPIRITS() \
    (((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) != 0 \
        || gSave.anySpirit != 0)

#define CARD_WHITE_MAGICIAN_PIKERU 0x1757
#define CARD_JERRY_BEANS_MAN 0x190d
#define CARD_MASKED_CHOPPER 0x1b7f

/* The buttons of the menu; the first four are also what a list shows. */
enum { CHOOSE_CLOTHES, CHOOSE_DISK, CHOOSE_SPIRIT, CHOOSE_TITLE, MENU_BACK, MENU_BUTTONS };

/* ClosetMenu.state and page. */
enum { MENU_FADE_IN, MENU_RUN, MENU_FADE_OUT };
enum { PAGE_STATUS, PAGE_LIST };

typedef struct ClosetMenu {
    int state;
    int page;
    int timer;                      /* of the fade; while a list is open: 1 when it closes */
    int button;
    PdaSprites sprites;
} ClosetMenu;                       /* 0x94 bytes */
extern ClosetMenu gOv017_Menu;

/* ChoiceList.state and the buttons under a list. */
enum { LIST_COMING, LIST_RUN, LIST_GOING };
enum { LIST_OK, LIST_BACK };

#define ROWS 5                      /* on the screen */
typedef struct ChoiceList {
    int state;
    u32 kind;                       /* CHOOSE_... */
    int timer;
    int top;                        /* the entry in the first row */
    int cursor;                     /* the chosen row */
    int count;
    int scrolling;                  /* SCROLL_..., while the scroll bar is touched */
    int chosen;                     /* the entry the player wears now */
    u8 choices[64];
    int before;                     /* what the player had when the list was opened */
    int onButtons;                  /* the keys choose a button now */
    int button;
} ChoiceList;                       /* 0x6c bytes */
extern ChoiceList gOv017_List;

/* The number of rows that show an entry. */
#define SHOWN_ROWS(list) ((list)->count > ROWS ? ROWS : (list)->count)

/* The rows of a list. They are sprites; tiles count in steps of 128 bytes. */
#define ROW_HEIGHT 24
#define DRAWN_ROWS 7                /* there are tiles for so many: (entry + 1) % 7 */
#define CHOICES_TILE 0x288
#define CHOICE_TILES 14             /* of one row */
#define LEVELS_TILE 0x2ea           /* the level of a spirit */
#define LEVEL_TILES 12
#define NAME_SIZE 0x700             /* bytes of tiles for a text */
#define SPIRIT_NAME_SIZE 0x600
#define LEVEL_SIZE 0x200

#define CHOICE_AT_CURSOR(list) (((list)->choices + (list)->top)[(list)->cursor])

/* Ov017_DrawSpriteText: how to align the text; the bits above are a font size, 0 for 12. */
enum { TEXT_LEFT, TEXT_CENTRE, TEXT_RIGHT };

/* The play time: sprites of one character. */
#define TIME_TILE 0x27c
#define TIME_COLON_TILE (TIME_TILE + 10)
#define TIME_ICON_TILE 0x287

/* The effect of a spirit: tiles of BG1 of the main engine. */
#define EFFECT_TILE 0x96
#define EFFECT_COLUMNS 28
#define EFFECT_ROWS 5

/* And the title of the player. */
#define TITLE_TILE 0x6e
#define TITLE_COLUMNS 20

#define SPIRIT_PORTRAITS 75         /* the portrait of a spirit is this + its number */

/* ClosetPlayer.changed and toLoad */
enum { CHANGED_CLOTHES = 4, CHANGED_DISK = 8, CHANGED_SPIRIT = 0x10, CHANGED_TITLE = 0x40 };

enum { PART_HAIR, PART_FACE, PART_CLOTHES, PART_DISK, PART_SPIRIT, PARTS };

typedef struct ClosetPlayer {
    FigureSprites parts[PARTS];
    u8 hair, face, clothes, disk;   /* 0x1cc */
    u16 spirit;
    int title;                      /* 0x1d4 */
    u16 changed;                    /* hidden for this frame ... */
    u16 toLoad;                     /* ... and loaded in the next one */
    int x, y, targetX, step;        /* 0x1dc: the player moves aside for a list */
    int spiritX, spiritY, spiritTargetX, spiritStep;
} ClosetPlayer;                     /* 0x1fc bytes */
extern ClosetPlayer gOv017_Player;
#define MOVE_STEPS 10
#define PLAYER_X 80
#define SPIRIT_X 24

/* Where the parts of the player are in the video memory for sprites. */
enum {
    FACE_PICTURE_OFFSET = 0x6000,
    CLOTHES_PICTURE_OFFSET = 0xa000,
    DISK_PICTURE_OFFSET = 0x12000,
    SPIRIT_PICTURE_OFFSET = 0x16000
};

extern Dialog gOv017_Dialog;
extern CardFiles gOv017_GameText;
extern char gOv017_ChoiceName[256];
extern char *gOv017_PlayerPalettes[3];  /* nclr files of clothes, disk and spirit */
extern char gOv017_NcerPath[64], gOv017_NanrPath[64], gOv017_NcgrPath[64], gOv017_NclrPath[64];
extern SpriteFiles gOv017_PathBuffers;  /* those four */

extern SceneState gOv017_SceneState;
extern SceneStep gOv017_ClosetSteps[];

extern Button gOv017_ClothesButton, gOv017_DiskButton, gOv017_SpiritButton, gOv017_TitleButton,
    gOv017_BackButton;                  /* one table */
extern Button gOv017_ListOkButton, gOv017_ListBackButton;

extern const SpriteFiles gOv017_PdaSpriteFiles;
extern const ScrollBarArea gOv017_ScrollBarAreas[SCROLL_AREAS];
extern const int gOv017_FloatOffsets[8];                    /* pixels */
extern const u32 gOv017_StatusSpiritCards[SPIRITS + 1];     /* the numbers of the spirits' cards */
extern const u32 gOv017_ListSpiritCards[SPIRITS + 1];       /* the same */
extern u8 gOv017_TimeCharacters[];                          /* "0123456789:" */

/* Paths. */
extern char gOv017_PathClosetUebg[];        /* upper background */
extern char gOv017_PathClosetSitabg[];      /* lower background */
extern char gOv017_PathClosetSitaAlpha[];   /* a transparent plate behind the status */
extern char gOv017_PathMenuBar[], gOv017_PathListBar[];     /* both closet_bar */
extern char gOv017_PathTimeIcon[];
extern char gOv017_PathHuku[], gOv017_PathDisck[], gOv017_PathSeirei[], gOv017_PathSyougo[];
extern char gOv017_PathNameBar[];
extern char gOv017_PathEffectWindow[], gOv017_PathMojiWaku2[];  /* both MojiWaku_2: a text frame */
extern char gOv017_PathHairNcer[], gOv017_PathHairNanr[], gOv017_PathHairNcgr[],
    gOv017_PathHairNclr[];
extern char gOv017_PathFaceNcer[], gOv017_PathFaceNanr[], gOv017_PathFaceNcgr[],
    gOv017_PathFaceNclr[];
extern char gOv017_PathWearNcer[], gOv017_PathWearNanr[], gOv017_PathWearNcgr[],
    gOv017_PathWearNclr[];
extern char gOv017_PathDiskNcer[], gOv017_PathDiskNanr[], gOv017_PathDiskNcgr[],
    gOv017_PathDiskNclr[];
extern char gOv017_PathBustupNcer[], gOv017_PathBustupNanr[], gOv017_PathBustupNcgr[],
    gOv017_PathBustupNclr[];
extern char gOv017_PathDialogBase[], gOv017_PathDialogUnite[];

/* The steps, in order. */
extern int Ov017_InitCloset(void);
extern int Ov017_UpdateCloset(void);
extern int Ov017_FinishCloset(void);

extern u32 Ov017_CountBits(u32 bits);
extern int Ov017_IsTouchInRect(Button *button);
extern int Ov017_IsReleaseInRect(Button *button);

/* The menu on the lower screen. */
extern int Ov017_InitMenu(ClosetMenu *menu);
extern int Ov017_FreeMenuSprites(ClosetMenu *menu);
extern int Ov017_AddMenuSprites(ClosetMenu *menu);
extern int Ov017_UpdateMenu(ClosetMenu *menu);
extern void Ov017_ShowStatus(ClosetMenu *unused0);     /* takes nothing, but its callers give it the menu */
extern int Ov017_ReadMenuInput(ClosetMenu *menu);
extern int Ov017_PressMenuButton(ClosetMenu *menu);
/* A frame of -1 plays the animation. */
extern void Ov017_AddSprite(ClosetMenu *menu, int animation, int frame, Button *place);
extern void Ov017_AddSpriteAt(ClosetMenu *menu, int animation, int frame, u16 x, int y,
    int priority, int order);
extern void Ov017_AddButtonSprite(ClosetMenu *menu, int animation, int frame, Button *button,
    int dx, int dy);
extern int Ov017_AddNumberSprites(ClosetMenu *menu, int number, int x, int y, int digits);
extern void Ov017_AddPlayTimeSprites(ClosetMenu *menu, int x, int y);
extern void Ov017_DrawSpriteText(int tile, char *buffer, char *text, int size, int flags);
extern void Ov017_AddTextSprites(int x, int y, int tile, int palette, int width);

/* A list. */
extern int Ov017_OpenList(ChoiceList *list, int kind);
extern int Ov017_CloseList(ChoiceList *unused0);       /* does not use it; its caller has the list in r0 */
extern int Ov017_AddListSprites(ChoiceList *list);
extern int Ov017_UpdateList(ChoiceList *list);
extern int Ov017_PressListButton(ChoiceList *list);
extern void Ov017_ShowEffectWindow(ChoiceList *list);
extern void Ov017_HideEffectWindow(ChoiceList *unused0);   /* does not use it; its caller has the list in r0 */
extern void Ov017_DrawSpiritEffect(ChoiceList *list);
extern char *Ov017_GetChoiceName(ChoiceList *list, int index);
extern int Ov017_GetTouchedRow(ChoiceList *list);
extern int Ov017_TryChoice(ChoiceList *list);
extern int Ov017_RestoreChoice(ChoiceList *list);
extern int Ov017_SetScrollBar(ChoiceList *list);

/* The player on the upper screen. */
extern int Ov017_InitPlayer(ClosetPlayer *player);
extern int Ov017_SavePlayer(ClosetPlayer *player);
extern int Ov017_AddPlayerSprites(ClosetPlayer *player);
extern int Ov017_UpdatePlayer(ClosetPlayer *player);
extern void Ov017_LoadClothes(ClosetPlayer *player, SpriteFiles *paths);
extern void Ov017_LoadDisk(ClosetPlayer *player, SpriteFiles *paths);
extern void Ov017_LoadSpirit(ClosetPlayer *player, SpriteFiles *paths);
extern void Ov017_DrawTitle(ClosetPlayer *player);
extern void Ov017_SendPlayerPalettes(void);

/* The dialog. */
extern int Ov017_OpenDialog(Dialog *dialog, int flags, char *text);
extern int Ov017_CloseDialog(Dialog *dialog);
extern int Ov017_UpdateDialog(Dialog *dialog);
extern int Ov017_AddDialogSprites(Dialog *dialog);

extern u32 Player_GetNextLevelExp(int level);   /* the experience for the level after this one */
#define HIGHEST_LEVEL 99

/* Cards. */
extern int gCardTableLength;                       /* how many there are, and one more */
extern u32 Card_GetId(int index);            /* the number of a card */
extern char *Card_GetName(int id);           /* its name */
extern int Card_GetFrame(int id);             /* its kind: 0 to 3 monster, 7 spell, 8 trap */
extern int Card_IsToken(int id);             /* it is a token */
extern int Card_WasObtained(int id);             /* not 0: the player has obtained it */
extern int Card_HasDuelUseMark(int card);             /* the player has used it; not certain */

extern void Runtime_SetRandomSeed(u32 seed);            /* starts the random numbers */
extern int rand(void);                 /* a random number */

#endif /* GAME_OV017_CORE_H_ */
