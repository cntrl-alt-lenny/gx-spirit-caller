/* game/ov016_core.h: overlay 16, the friend menu.
 *
 * The menu on the lower screen leads to two pages. On the first one the player types the friend
 * code of somebody ("fc" in the file names), and the upper screen shows it below the player's own
 * code. The second one is the roster: the friends with the duels won, lost and drawn against them;
 * the upper screen shows the chosen friend like overlay 17 shows the player. A friend can be
 * erased there. When the player leaves, a changed list is saved.
 *
 * The files are in /FriendMenu ("Tomodati" is friend, "ue" upper, "sita" lower) and /CharaMake;
 * the table of scenes in main (gSceneTable) calls the scene "friend menu". */
#ifndef GAME_OV016_CORE_H_
#define GAME_OV016_CORE_H_

#include "../game/friend_key.h"
#include "../game/destructor.h"
#include "../game/card_files.h"
#include "game/friend.h"
#include "pda_screen.h"
#include <nitro/dwc_friend.h>

typedef unsigned long long u64;

/* Texts of the game. */
enum {
    TEXT_YES = 0x1d,
    TEXT_NO = 0x1e,
    TEXT_ROSTER_FULL = 0x676,
    TEXT_INVALID_CODE = 0x677,
    TEXT_NO_OWN_CODE = 0x678,
    TEXT_CHECK_ROSTER = 0x6af,
    TEXT_CHECK_CODE = 0x6b0,
    TEXT_CODE_RECORDED = 0x6b1,
    TEXT_CODE_KNOWN = 0x6b2,        /* it has been recorded already */
    TEXT_SAVING = 0x6b3,
    TEXT_ERASE = 0x6b4,             /* asks if the friend has to be erased */
    TEXT_NO_FRIENDS = 0x6b5,
    TEXT_OWN_CODE = 0x6b6,
    TEXT_CODE_SO_FAR = 0x6b7,       /* "Friend Code mid-input" */
    TEXT_FRIEND_MENU = 0x6b8,
    TEXT_ROSTER = 0x6b9,
    TEXT_CODE_INPUT = 0x6ba,
    TEXT_MENU_HELP = 0x6bb,         /* one for each choice of the menu */
    TEXT_OTHER_CONSOLE = 0x6bd,     /* the Wi-Fi data belong to another console */
    TEXT_SCHOOL_LEVEL = 0x6c6,
    TEXT_WIFI_LEVEL = 0x6c7,
    TEXT_NAME = 0x6cc,              /* and then "Deck" and "Title" */
    TEXT_TITLES = 0x76c             /* + 1 to 44 */
};

#define CODE_DIGITS 12

extern Friend gOv016_Friends[MAX_FRIENDS];  /* those in use come first */

/* The number of the step, and the variables that follow it: some functions reach the friends from
 * here. That does not make them one object: the compiler does this for variables of one file. */
typedef struct {
    SceneState scene;
    CardFiles gameText;
    Friend friends[MAX_FRIENDS];    /* 0x44 */
    int friendsChanged;             /* 0x13f4: they have to be saved */
} FriendMenuData;
extern FriendMenuData gOv016_SceneState;
extern CardFiles gOv016_GameText;
extern SceneStep gOv016_FriendMenuSteps[];

/* FriendMenu.state, page and choice. */
enum { MENU_FADE_IN, MENU_RUN, MENU_FADE_OUT };
enum { PAGE_MENU, PAGE_CODE_INPUT, PAGE_ROSTER };
enum { CHOICE_CODE_INPUT, CHOICE_ROSTER };

/* Ov016_DoMenuAction; the buttons of the menu have the same order. */
enum { MENU_BACK, MENU_CODE_INPUT, MENU_ROSTER };

typedef struct FriendMenu {
    int state;
    int page;
    int timer;
    int choice;
    int shownChoice;                /* its help is on the upper screen */
    PdaSprites sprites;             /* 0x14: en_sita, fc_sita or PDA_Obj, as the page wants */
    u16 flags;                      /* 0x98 */
} FriendMenu;                       /* 0x9c bytes */
#define MENU_ASKS_TO_ERASE 2        /* flags: what the open dialog is about */
extern FriendMenu gOv016_Menu;
extern Button gOv016_MenuButtons[3];

/* The sprites of the menu: animation 0 of en_sita. */
enum { MENU_FRAME_PLATE, MENU_FRAME_PLATE_TOUCHED, MENU_FRAME_CURSOR, MENU_FRAME_BACK,
    MENU_FRAME_BACK_TOUCHED };
/* And its texts, sprites as well: tiles in steps of 128 bytes. */
#define TITLE_TILE 0x27c
#define CHECK_CODE_TILE 0x288
#define CHECK_ROSTER_TILE 0x298

#define SCREEN_TITLE_COLUMNS 22     /* the title of the upper screen, tiles of BG0 */

/* The help on the upper screen: tiles of BG1. */
#define HELP_TILE 0x106
#define HELP_COLUMNS 30
#define HELP_ROWS 14

/* The input of a code. A code has one digit in four bits, the first four digits in the high word;
 * a digit that is missing is 15. */
enum { INPUT_LOAD, INPUT_RUN, INPUT_DONE };
#define NO_DIGIT 0xf
typedef struct CodeInput {
    int state;
    u32 ownLow, ownHigh;
    u32 low, high;
    int position;                   /* the digit to type next */
    int column, row;                /* 0x18: the chosen key */
    int friendAdded;                /* 0x20: leave after the dialog */
    AnimationBank *animationBank;   /* fc_ue: the digits on the upper screen */
    CellBank *cellBank;
    CellAnimation *sprites[3];
    void *files[2];                 /* 0x38 */
} CodeInput;                        /* 0x40 bytes */
extern CodeInput gOv016_CodeInput;

/* Digits of a code on the upper screen, counted from the right; `group` is index / 4. */
#define CODE_DIGIT_X(index, group) (218 - (index) * 17 - (group) * 4)

/* The buttons of the page, one table; the digits follow the last one, in the order 0 to 9. */
extern Button gOv016_CodeButtons[], gOv016_LeftButton, gOv016_RightButton, gOv016_OkButton;
typedef struct {
    Button eraseAll;
    Button digits[10];
    u16 padding;
} CodeButtonTail;
extern CodeButtonTail gOv016_EraseAllButton;
enum {
    BUTTON_BACK, BUTTON_LEFT, BUTTON_RIGHT, BUTTON_OK, BUTTON_ERASE_ALL, BUTTON_DIGITS,
    CODE_BUTTONS = 15
};
/* The colours that pulse. */
#define CURSOR_COLOURS 5
typedef struct {
    u16 colours[CURSOR_COLOURS];
} CursorColours;

/* The keys as Ov016_GetChosenKey counts them. The rows are 1 2 3, 4 5 6 and "erase all", 7 8 9 and
 * OK, and 0, left, right; the two big ones are in column 3. */
enum { KEYPAD_LEFT = 10, KEYPAD_RIGHT, KEYPAD_OK, KEYPAD_ERASE_ALL };

/* The roster. Roster.state and Ov016_DoRosterAction. */
enum { ROSTER_COMING, ROSTER_RUN, ROSTER_GOING };
enum { ROSTER_BACK, ROSTER_ASK_ERASE, ROSTER_SHOW_FRIEND };
#define SLIDE_FRAMES 10             /* the texts of the upper screen come and go */
#define ROWS 6                      /* on the screen */
typedef struct Roster {
    int state;
    int timer;
    int count;
    int top;                        /* the friend in the first row */
    int cursor;                     /* the chosen row */
    int shown;                      /* the friend on the upper screen before the scroll bar moved */
    int unk18, unk1c;
    int scrolling;                  /* 0x20: SCROLL_..., while the scroll bar is touched */
    int cursorCopy;                 /* 0x24: not updated by a touch; never read */
} Roster;                           /* 0x28 bytes */
extern Roster gOv016_Roster;
extern Button gOv016_RosterBackButton;
extern Button gOv016_RosterButtons[3];  /* erase, and the arrows of the scroll bar; not used */

/* The number of rows that show a friend. */
#define SHOWN_ROWS(roster) ((roster)->count > ROWS ? ROWS : (roster)->count)

/* The rows. They are sprites; tiles count in steps of 128 bytes. */
#define ROW_HEIGHT 24
#define DRAWN_ROWS 8                /* there are tiles for so many: friend % 8 */
#define NAMES_TILE 0x27c
#define NAME_TILES 12               /* of one row */
#define NUMBERS_TILE 0x2dc          /* three for each row: won, lost, drawn */

/* The friend on the upper screen. */
enum { PART_HAIR, PART_FACE, PART_CLOTHES, PART_DISK, PART_SPIRIT, PARTS };
typedef struct FriendInfo {
    FigureSprites parts[PARTS];
    u8 hair, face, clothes, disk;   /* 0x1cc */
    u16 spirit;
    int title;                      /* 0x1d4 */
    u16 changed;                    /* 0x1d8: another friend has to be loaded; hidden until then */
    int friend;                     /* 0x1dc */
    int x, y;                       /* the figure and its spirit slide in from the left */
    int spiritX, spiritY;
    int leaving;                    /* 0x1f0 */
} FriendInfo;                       /* 0x1f4 bytes */
extern FriendInfo gOv016_FriendInfo;
#define FIGURE_X 80
#define SPIRIT_X 24
/* New friends start here. */
#define FIGURE_START_X -128
#define SPIRIT_START_X -184

/* Where the parts are in the video memory for sprites. */
enum {
    FACE_PICTURE_OFFSET = 0x6000,
    CLOTHES_PICTURE_OFFSET = 0xa000,
    DISK_PICTURE_OFFSET = 0x12000,
    SPIRIT_PICTURE_OFFSET = 0x16000
};
#define SPIRIT_PORTRAITS 75         /* the portrait of a spirit is this + its number */

/* Shows another friend on the upper screen. */
#define SHOW_FRIEND(index) \
    gOv016_FriendInfo.friend = (index); \
    gOv016_FriendInfo.changed = 1; \
    gOv016_FriendInfo.x = FIGURE_START_X; \
    gOv016_FriendInfo.spiritX = SPIRIT_START_X

/* Their texts: tiles of BG1 of the main engine. */
#define INFO_LABELS_TILE 0x1e0      /* "Name", "Deck", "Title": 12 tiles each */
#define INFO_NAME_TILE 0x204
#define INFO_NAME_COLUMNS 16
#define INFO_DECK_TILE 0x224
#define INFO_TITLE_TILE 0x24c
#define INFO_COLUMNS 20             /* of the deck and the title */
#define INFO_LEVEL_LABEL_TILE 0x274
#define INFO_WIFI_LABEL_TILE 0x28e
#define INFO_LEVEL_TILE 0x2a8
#define INFO_WIFI_TILE 0x2b0
#define INFO_LEVEL_COLUMNS 4

extern Dialog gOv016_Dialog;
extern char gOv016_TextBuffer[0x500];
extern char gOv016_NameBuffer[0x18];
extern char gOv016_NcerPath[64], gOv016_NanrPath[64], gOv016_NcgrPath[64], gOv016_NclrPath[64];

extern char *gOv016_FriendPalettes[PARTS];  /* nclr files, until the vertical blank */
/* The same behind the variable before it, which registers the destructor of gOv016_FriendInfo: the
 * code that loads a part starts from there. */
extern struct {
    DestructorNode destructor;
    char *palettes[PARTS];
} gOv016_FriendInfoDestructor;
extern SpriteFiles gOv016_FriendSpriteFiles;     /* the four path buffers above */
/* The figure of somebody without looks; "misettei" is "not set". */
extern char gOv016_PathMisetteiNcer[], gOv016_PathMisetteiNanr[], gOv016_PathMisetteiNcgr[],
    gOv016_PathMisetteiNclr[];
extern void Ov016_LoadFriendPictures(FriendInfo *info, Friend *friend);      /* loads all parts */
extern void Ov016_LoadFace(FriendInfo *info, SpriteFiles *paths);
extern void Ov016_LoadHair(FriendInfo *info, SpriteFiles *paths);
extern void Ov016_LoadClothes(FriendInfo *info, SpriteFiles *paths);
extern void Ov016_LoadDisk(FriendInfo *info, SpriteFiles *paths);
extern void Ov016_LoadSpirit(FriendInfo *info, SpriteFiles *paths);

extern const SpriteFiles gOv016_EnSitaFiles, gOv016_FcSitaFiles, gOv016_FcUeFiles,
    gOv016_PdaSpriteFiles;
extern const CursorColours gOv016_CursorColours;
extern const ScrollBarArea gOv016_ScrollBarAreas[SCROLL_AREAS];
extern const int gOv016_FloatOffsets[8];    /* pixels */
extern char gOv016_FriendCodeFormat[];    /* "%04d-%04d-%04d" */
extern char gOv016_CountFormat[];           /* "%02d" */
extern char gOv016_NumberFormat[];          /* "%d" */

/* Paths. */
extern char gOv016_PathTomodatiUeBg[];      /* upper background */
extern char gOv016_PathTomodatiSitaBg[], gOv016_PathRosterSitaBg[];     /* lower, the same file */
extern char gOv016_PathEnDescback[];        /* behind the help */
extern char gOv016_PathEnEntrance[];        /* the lower screen of the menu */
extern char gOv016_PathBgMycode[], gOv016_PathBgNewcode[];
extern char gOv016_PathBgButtonframe[];     /* behind the keys */
extern char gOv016_PathCursor[], gOv016_PathCursorSita[];
extern char gOv016_PathTomodatiBarBg[], gOv016_PathTomodatiBar[];       /* the rows */
extern char gOv016_PathNameBar[], gOv016_PathLevelBar[];
extern char gOv016_PathDialogBase[], gOv016_PathDialogUnite[];
extern char gOv016_PathHairNcer[], gOv016_PathHairNanr[], gOv016_PathHairNcgr[],
    gOv016_PathHairNclr[];
extern char gOv016_PathFaceNcer[], gOv016_PathFaceNanr[], gOv016_PathFaceNcgr[],
    gOv016_PathFaceNclr[];
extern char gOv016_PathWearNcer[], gOv016_PathWearNanr[], gOv016_PathWearNcgr[],
    gOv016_PathWearNclr[];
extern char gOv016_PathDiskNcer[], gOv016_PathDiskNanr[], gOv016_PathDiskNcgr[],
    gOv016_PathDiskNclr[];
extern char gOv016_PathBustupNcer[], gOv016_PathBustupNanr[], gOv016_PathBustupNcgr[],
    gOv016_PathBustupNclr[];

/* The steps, in order. */
extern int Ov016_InitFriendMenu(void);
extern int Ov016_UpdateFriendMenu(void);
extern int Ov016_FinishFriendMenu(void);

extern void Ov016_SwapFriends(Friend *a, Friend *b);
extern int Ov016_CompareFriends(Friend *a, Friend *b);
extern void Ov016_SortFriends(Friend *friends, int count);
extern void Ov016_SortRoster(void);
extern int Ov016_IsTouchInRect(Button *button);
extern int Ov016_IsReleaseInRect(Button *button);
extern void Ov016_DrawCentredSpriteText(int tile, char *buffer, char *text, int size);
extern void Ov016_AddTextSprites(int x, int y, int tile, int palette, int width);

/* The menu. */
extern int Ov016_InitMenu(FriendMenu *menu);
extern int Ov016_FreeMenu(FriendMenu *menu);
extern int Ov016_AddMenuSprites(FriendMenu *menu);
extern int Ov016_UpdateMenu(FriendMenu *menu);
extern int Ov016_ReadMenuInput(FriendMenu *menu);
extern int Ov016_DoMenuAction(FriendMenu *menu, int action);
extern int Ov016_ClearPage(FriendMenu *menu);
extern int Ov016_LoadMenuPage(FriendMenu *menu);
extern void Ov016_LoadSprites(FriendMenu *menu, SpriteFiles *files);
extern void Ov016_DrawMenuHelp(FriendMenu *menu);
/* These three are for all pages. A frame of -1 plays the animation. */
extern void Ov016_AddSprite(FriendMenu *menu, int animation, int frame, Button *place);
extern void Ov016_AddSpriteAt(FriendMenu *menu, int animation, int frame, u16 x, int y,
    int priority, int order);
extern void Ov016_AddButtonSprite(FriendMenu *menu, int animation, int frame, Button *button,
    int dx, int dy);

/* The input of a code. */
extern int Ov016_OpenCodeInput(CodeInput *input);
extern int Ov016_CloseCodeInput(CodeInput *input);
extern int Ov016_AddCodeSprites(CodeInput *input);
extern int Ov016_UpdateCodeInput(CodeInput *input);
extern int Ov016_PressCodeKey(CodeInput *input, int button);
extern void Ov016_SplitFriendCode(u16 *groups, u32 low, u32 high);
extern void Ov016_AddCodeSprite(CodeInput *input, int animation, int frame, Button *place);
extern void Ov016_AddCodeSpriteAt(CodeInput *input, int animation, int frame, int x, int y,
    int priority, int order);
extern void Ov016_AddCodeDigits(CodeInput *input, int isEntered, u64 code);
extern int Ov016_IsCodeKeyReleased(CodeInput *input);
extern int Ov016_FindTouchedCodeKey(CodeInput *input);
extern int Ov016_GetChosenKey(CodeInput *input);
extern int Ov016_GetKeyButton(CodeInput *input, int key);
extern int Ov016_PulseColours(int i, u16 *dest, const u16 *colours, int count, int unused);

/* The roster. */
extern int Ov016_OpenRoster(Roster *roster);
extern int Ov016_CloseRoster(Roster *roster);
extern int Ov016_AddRosterSprites(Roster *roster);
extern int Ov016_UpdateRoster(Roster *roster);
extern int Ov016_DoRosterAction(Roster *roster, int action);
extern void Ov016_EraseFriend(Roster *roster);
extern void Ov016_LoadRosterGraphics(Roster *roster);
extern void Ov016_DrawRosterRow(Roster *roster, Friend *friend, int slot, char *buffer, char *name);
extern int Ov016_SetScrollBar(Roster *roster);
extern int Ov016_GetTouchedRow(Roster *roster);
extern void Ov016_DrawSpriteText(int tile, char *buffer, char *text, int size);
extern void Ov016_DrawNumber(char *tiles, int number);
extern void Ov016_AddNumberSprite(int x, int y, int priority, int number);

/* The upper screen of the roster. */
extern int Ov016_InitFriendInfo(FriendInfo *info);
extern int Ov016_FreeFriendInfo(FriendInfo *info);
extern int Ov016_AddFriendSprites(FriendInfo *info);
extern int Ov016_UpdateFriendInfo(FriendInfo *info);
extern void Ov016_DrawFriendInfo(FriendInfo *info, Friend *friend);
extern void Ov016_SendFriendPalettes(void);

/* The dialog. */
extern int Ov016_OpenDialog(Dialog *dialog, int flags, char *text);
extern int Ov016_CloseDialog(Dialog *dialog);
extern int Ov016_UpdateDialog(Dialog *dialog);
extern int Ov016_AddDialogSprites(Dialog *dialog);

/* The Wi-Fi library. */
typedef struct DwcUserData DwcUserData;
/* DWC_CreateFriendKey  the player's own code, or 0 */
extern int DWC_CheckValidConsole(DwcUserData *userData);
extern int DWC_CheckFriendKey(DwcUserData *userData, u64 key);
extern void DWC_CreateFriendKeyToken(DwcRecord *self, u64 key);     /* starts a record */
extern u64 DWC_GetFriendKey(const void *friendData);

extern int Save_ReadFriends(Friend *friends);  /* loads the friends */
extern int Save_WriteFriends(Friend *friends);  /* saves them */
extern int Save_NextLastMetNumber(void);             /* the next number for Friend.lastMet */
extern void MI_CpuCopyBytes(const void *src, void *dst, int size);    /* copies bytes */

/* The original reaches friendsChanged from an address 0x1000 after gOv016_SceneState. */
extern struct {
    char pad00[0x3f4];
    int friendsChanged;
} gOv016_FriendsChangedBase;

#endif /* GAME_OV016_CORE_H_ */
