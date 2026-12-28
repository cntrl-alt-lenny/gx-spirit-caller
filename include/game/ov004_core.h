/* game/ov004_core.h: overlay 4, the scenes of the game that connect two consoles.
 *
 * The wireless scene lists the consoles nearby. When two have agreed, both get a menu: a duel, a
 * match, a trade of cards, or a deck recipe to send. The Wi-Fi scene connects to Nintendo's service
 * with a task of its own (ov004_wifi_task.h), and then finds an opponent or calls a friend. A third
 * scene runs Nintendo's program for the Wi-Fi settings, the rest of this overlay.
 *
 * The main engine has the upper screen, the sub engine the lower one, which is touched. The files
 * are in /WiFi ("ue" upper, "sita" lower, "ita" panel, "musen" wireless), /Common and
 * /Duel2D/MOBJ. "NT" in a name is "Nightmare Troubadour", the game before this one: it can only
 * trade cards with this game. */
#ifndef GAME_OV004_CORE_H_
#define GAME_OV004_CORE_H_

#include "game/card_files.h"
#include "friend.h"
#include "ov000_curve.h"
#include "scene2d.h"
#include <nitro/dwc_friend.h>
#include <nitro/os_cache.h>

enum { PLAYER_SELF, PLAYER_OPPONENT, PLAYERS };

/* A loaded set of sprites. */
typedef struct SpriteSheet {
    int paletteSlot;
    int pictureOffset;
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[32];     /* 0x10 */
    void *files[2];                 /* 0x90 */
} SpriteSheet;                      /* 0x98 bytes */

/* One row of a list. */
enum {
    ROW_EMPTY,
    ROW_OLD_GAME,                   /* a console with "Nightmare Troubadour" */
    ROW_STANDBY,
    ROW_BUSY,                       /* being asked, or in a duel */
    ROW_SELF = 5,                   /* this console, while it waits */
    ROW_FREE,
    ROW_FIRST_CARD = 4000           /* from here on: a card that somebody gives away */
};
typedef struct {
    u32 kind;                       /* ROW_... or the number of a card */
    union {
        u32 looks;                  /* LOOKS_... */
        struct { s8 language; s8 unk1; u8 name[2]; } oldGame;   /* the name goes on in the next */
    };
    s8 language;
    struct { u8 text[0x15]; } name;
} ListRow;                          /* 0x20 bytes */
#define LIST_ROWS 5                 /* kept in memory: the rows on the screen */
#define MAX_ROWS 32
#define ROW_HEIGHT 48

/* The settings of a search for an opponent. */
enum { SEARCH_DUEL_TYPE, SEARCH_WORLD, SEARCH_LEVEL, SEARCH_LIMIT, SEARCH_SETTINGS };

/* Scene.screen. The first screens differ in the two scenes; from SCREEN_DUEL on the number says
 * where the player goes after the scene. */
enum {
    SCREEN_LIST,                    /* consoles or friends */
    SCREEN_MENU,                    /* what to do with the other console; Wi-Fi: how to search */
    SCREEN_FRIEND_MENU,             /* Wi-Fi: what to do with a friend */
    SCREEN_TRADE,
    SCREEN_NEW_CARD,                /* somebody gave a card away */
    SCREEN_DUEL,
    SCREEN_NEXT_DUEL,               /* of a match */
    SCREEN_TRUNK,                   /* chooses the cards to trade */
    SCREEN_RECIPE,
    SCREEN_DECK,                    /* deck construction */
    SCREEN_NAME,                    /* the service refused the player's name */
    SCREEN_LEAVE
};

/* What the two consoles do. The scenes after this one keep it in Wireless_GetActivity. */
enum {
    LINK_NOTHING, LINK_DUEL, LINK_MATCH,
    LINK_TRADE,     /* Also set when leaving Wi-Fi for deck construction. */
    LINK_SEND_RECIPE, LINK_RECEIVE_RECIPE,
    LINK_NEW_NAME
};

/* Scene.step. The wireless list: */
enum { STEP_RESTART, STEP_LOOK, STEP_WAIT, STEP_REQUEST };
/* the menus: */
enum {
    STEP_MENU_START = 4, STEP_MENU,
    STEP_DUEL_START = 7, STEP_DUEL_SENT,
    STEP_NEXT_DUEL_START, STEP_NEXT_DUEL_SENT,
    STEP_RECIPE = 18, STEP_RECIPE_CHOSEN, STEP_RECIPE_WAIT, STEP_RECIPE_RECEIVED = 22
};
/* the trade: */
enum { STEP_TRADE = 14, STEP_TRADE_AGREE, STEP_TRADE_PAID, STEP_TRADE_START };
enum { STEP_NEW_CARD = 23 };
/* a friend's menu has the first two of the other menu, and: */
enum { STEP_FRIEND_NEXT_DUEL = 2 };
/* and the search over Wi-Fi: */
enum {
    STEP_SEARCH_OFF, STEP_SEARCH_WAIT, STEP_SEARCH_COMING, STEP_SEARCH_MENU, STEP_SEARCH_GOING,
    STEP_SEARCH_TO_SETTINGS, STEP_SEARCH_SETTINGS
};

/* The rows of the menu, and of the friend's menu. */
enum { MENU_DUEL, MENU_MATCH, MENU_TRADE, MENU_SEND_RECIPE, MENU_RECEIVE_RECIPE };
#define FRIEND_MENU_ROWS 2
#define FRIEND_MENU_TOP 88
#define FRIEND_MENU_ROW_HEIGHT 26
#define NO_CHOICE 0xffff            /* in PACKET_DECIDED: the other player leaves */

/* Scene.chosen in the Wi-Fi scene's menu; -1: the player leaves */
enum { SEARCH_MENU_SEARCH = 1, SEARCH_MENU_FRIEND, SEARCH_MENU_DECK };

/* That menu, on the screen, and where its texts are. */
#define SEARCH_ROWS 3
#define SEARCH_TOP 7
#define SEARCH_ROW_HEIGHT 52
#define SEARCH_TEXT_PICTURES 0xc80

/* SharedState.duelResult */
enum { DUEL_WON = 1, DUEL_LOST, DUEL_DRAWN };

/* More sound effects. */
enum { SOUND_OPPONENT_MOVES = 0x48, SOUND_CONNECTED = 0x54 };

/* Scene.answer */
enum { ANSWER_NONE, ANSWER_YES, ANSWER_NO };

/* Scene.cursorRow in the trade */
enum { TRADE_ROW_THEIRS, TRADE_ROW_OWN, TRADE_ROW_BUTTON, TRADE_ROW_BUTTON_2 };

#define TRADE_CARDS 10
#define TRADE_CARD_PICTURES 0x10000
#define DECISION_FRAMES 30          /* a choice of both players stands that long before it counts */
#define TRADE_FRAMES 128            /* the two cards change places */
#define TRADE_END_FRAMES 192

/* Texts of the game, for GameText_Get. "+" means that a number follows from here on. */
enum {
    TEXT_YES = 29,
    TEXT_NO,
    TEXT_OK,
    TEXT_CANCEL,
    TEXT_TRANSMITTING = 212,
    TEXT_CONNECTING,
    TEXT_DISCONNECTED,
    TEXT_CARDS_RECEIVED = 216,      /* "You got %d copie(s) of "%s"." */
    TEXT_REQUEST,                   /* "has sent request.", then "Accept request?" */
    TEXT_STATUS = 219,              /* + STATUS_... */
    TEXT_WAITING_FOR_OPPONENT = 222,
    TEXT_WAITING_FOR_RESPONSE,
    TEXT_DUEL_SETTINGS,
    TEXT_SELECT_ACTION,
    TEXT_MENU,                      /* + MENU_... */
    TEXT_RECIPE = 229,              /* + 0 send, 1 receive */
    TEXT_SAVING = 232,
    TEXT_PLEASE_WAIT,
    TEXT_OPPONENT_CHOOSES,          /* "Opponent selecting menu..." */
    TEXT_CHOSEN,                    /* "Selection complete." */
    TEXT_OLD_GAME = 256,            /* "Link to "Nightmare Troubadour"" */
    TEXT_OLD_GAME_HELP,
    TEXT_CARD_PRICE = 449,          /* asks if the player pays */
    TEXT_CARD_TOO_EXPENSIVE,
    TEXT_LIST = 950,                /* + 0: "Wait for opponent" or "Look for opponent" */
    TEXT_ROW = 952,                 /* + 0: what the console of a row offers */
    TEXT_REQUEST_BUTTONS = 955,     /* "Accept", "Refuse" */
    TEXT_FROM_TRUNK = 958,          /* "Select from the Trunk" */
    TEXT_AGREE_TO_TRADE = 963,      /* "Agree to the trade?" */
    TEXT_CONNECTION = 970,          /* + 0 wireless, 1 Wi-Fi */
    TEXT_SEARCH_MENU = 964,         /* + 0: its three rows */
    TEXT_SEARCH_SETTINGS = 980,     /* + SEARCH_..., and then the button */
    TEXT_DUEL_TYPES = 985,          /* + the setting; the same below */
    TEXT_WORLDS = 987,              /* + SharedState.version */
    TEXT_WHOLE_WORLD = 990,
    TEXT_LEVELS,
    TEXT_LIMITS = 993,
    TEXT_WIFI = 1601,               /* + WIFI_TEXT_..., the texts that every game has */
    TEXT_COMMUNICATION_ERROR = 1613,
    TEXT_NEW_FRIEND_CODE = 1641,
    TEXT_UPDATING_FRIENDS,          /* "Transmitting... Please wait." */
    TEXT_NO_FRIENDS,
    TEXT_SEARCHING,
    TEXT_CONNECTING_TO_FRIEND,
    TEXT_CANCELLED,                 /* "You cancelled." */
    TEXT_FRIEND_NOT_CONNECTED = 1650,
    TEXT_FRIEND_HAS_TOO_MANY,       /* connections */
    TEXT_ERROR,
    TEXT_FATAL_ERROR,               /* tells the player to turn the power off */
    TEXT_SCHOOL_LEVEL = 1734,
    TEXT_WIFI_LEVEL
};
/* "You can select from the Trunk.", and in the opponent's row "Select the card you want." */
#define TRADE_HELP_TEXT(row) (((row) ? 9 : 12) + TEXT_LIST)
/* Scene.status in the lists */
enum { STATUS_NONE, STATUS_SEARCHING, STATUS_SELECT, STATUS_WAITING, STATUS_ASKED };

/* The state of all three scenes. The size is known from the three functions that clear it with one
 * call; some screens use a word for something of their own. */
typedef struct {
    int frame;
    CardFiles cardData;               /* 0x0004: for CardData_SetWork */
    int isWifi;                     /* 0x0040 */
    int isOldGame;                  /* the other console has "Nightmare Troubadour" */
    int nextScreen;                 /* 0x0048 */
    int screen;
    int lastScreen;                 /* 0x0050 */
    int step;                       /* 0x0054 */
    int transition;                 /* 0x0058: frames, or a distance */
    int fade;                       /* 0x005c: 16 is black */
    int isCursorHidden;             /* 0x0060: the stylus is beside the rows */
    int isLeaving;                  /* 0x0064: the player ended it, no message is necessary */
    int panelSlide[PLAYERS];        /* 0x0068: 0 to 256, below 0 it goes away */
    int retryTimer;                 /* 0x0070 */
    int isOpponentKnown;            /* 0x0074: name and looks have come */
    int answer;                     /* 0x0078: ANSWER_...; Wi-Fi: the decks have come */
    int unk7c;
    int unk80;
    int status;                     /* 0x0084: the line on the upper screen */
    int chosen;                     /* 0x0088: the row, or what was chosen in the menu */
    int slide;                      /* 0x008c: of the list, to 512 while this console waits */
    int cursor;                     /* 0x0090: a row; -1 is the button above the list */
    int requestFrames;              /* 0x0094: the window with a request opens */
    int rows;                       /* 0x0098 */
    int pressed;                    /* 0x009c: the main button; -1 and 1: arrows */
    int isReturnPressed;            /* 0x00a0 */
    int scroll;                     /* 0x00a4: pixels */
    int pressedRow;                 /* 0x00a8 */
    int lastPressedRow;
    int requestPressed;             /* 0x00b0: 1 accept, 2 refuse */
    int unkb4;
    ListRow list[LIST_ROWS];        /* 0x00b8 */
    ListRow drawn[LIST_ROWS];       /* 0x0158: what is on the screen now */
    Ov000Curve scrollBar;           /* 0x01f8 */
    int isRowOldGame[LIST_ROWS];    /* 0x020c */
    int isOpponentReady;            /* 0x0220: the menu is open there */
    int decided;                    /* 0x0224: frames since the player decided, 0: not yet */
    int opponentDecided;            /* 0x0228: the same */
    int choice;                     /* 0x022c: MENU_... */
    int opponentChoice;
    int isChoicePressed;            /* 0x0234 */
    int canReceiveRecipe;           /* 0x0238: the last row says "Receive Recipe" */
    char pad23c[0x399c];
    int unk3bd8;
    char pad3bdc[0x30];
    int cardCount[PLAYERS];         /* 0x3c0c: for the trade */
    int cards[PLAYERS][TRADE_CARDS];            /* 0x3c14 */
    int selectedCard[PLAYERS];      /* 0x3c64 */
    int hasSelected[PLAYERS];       /* 0x3c6c: frames since then: the player chose a card there */
    int hasAgreed[PLAYERS];         /* 0x3c74: the same */
    int isOpponentInTrunk;          /* 0x3c7c */
    int cursorColumn;               /* 0x3c80 */
    int cursorRow;                  /* 0x3c84: TRADE_ROW_... */
    int unk3c88;
    int pressedPart;                /* 0x3c8c: the sign for the next page; a button at the edge */
    int isWaiting;                  /* 0x3c90: the player lets friends come */
    int settings[SEARCH_SETTINGS];  /* 0x3c94 */
    union {
        int textWidths[10];         /* 0x3ca4 */
        struct {
            int unk3ca4[9];
            int hasForbiddenCard;   /* 0x3cc8: SEARCH_LIMIT cannot be changed */
        };
    };
    int needsNewName;               /* 0x3ccc */
    int friendsChanged;             /* 0x3cd0: they have to be saved */
    Friend opponent;                /* 0x3cd4 */
    Friend friends[MAX_FRIENDS];    /* 0x3d28 */
    u16 panelMap[6][MAP_COLUMNS];   /* 0x50d8: of a row */
    u16 windowMap[2][0x80];         /* 0x5258: of the request; two animations in the trade */
    char pad5458[0x80];
    u16 upperMap[0x500];            /* 0x54d8: of the pictures on the upper screen */
    u16 cursorPalette[16];          /* 0x5ed8 */
    SpriteSheet upperSprites;       /* 0x5ef8 */
    SpriteSheet sprites;            /* 0x5f90 */
    Allocator allocator;            /* 0x6028: for the 3D library */
    void *cardModelFiles[3];        /* 0x6038 */
    void *cardModel;                /* 0x6044 */
    char cardObject[0x54];          /* 0x6048: state used to draw the card */
} ConnectScene;                     /* 0x609c bytes */
extern ConnectScene gOv004_Scene;

/* The original reaches these two as words of the whole scene, and with the members a loop compiles
 * differently. */
#define SCENE_WORD(member) ((u32)&((ConnectScene *)0)->member / 4)
#define CARD_COUNT(scene, player) ((int *)(scene))[(player) + SCENE_WORD(cardCount)]
#define TRADE_CARD(scene, player, index) \
    ((int *)((int (*)[TRADE_CARDS])(scene) + (player)) + (u32)(index) + SCENE_WORD(cards))

static inline int IsOldGame(void) {
    return gOv004_Scene.isOldGame;
}

/* A window that comes down over the lower screen: the text is on BG0, the frame on BG1. */
enum { DIALOG_CLOSED, DIALOG_COMING, DIALOG_OPEN, DIALOG_GOING };
/* The buttons. DIALOG_AT_ONCE has none, and the window is there without a movement. */
enum { DIALOG_NO_BUTTON, DIALOG_AT_ONCE, DIALOG_OK, DIALOG_CANCEL, DIALOG_YES_NO };
#define DIALOG_BUTTONS 0xf
#define DIALOG_SECOND_LOOK 0x10     /* a flag beside the buttons: the other pair of pictures */
enum { CHOICE_YES, CHOICE_NO };
typedef struct {
    int state;
    int isTouched;                  /* a button is */
    int choice;                     /* CHOICE_... */
    int height;                     /* pixels */
    int buttonY;
    int timer;
    int flags;
} Dialog;                           /* 0x1c bytes */
extern Dialog gOv004_Dialog;
#define DIALOG_STEPS 8
#define DIALOG_FRAME_TILES 0x4020
#define DIALOG_BUTTON_WIDTH 56
#define DIALOG_WIDE_BUTTON_WIDTH 76             /* "Cancel" in the longer languages */
#define SCREEN_HEIGHT 192

static inline u32 IsDialogOpen(void) {
    int isOpen;

    if (gOv004_Dialog.state != DIALOG_CLOSED) {
        isOpen = 1;
    } else {
        isOpen = 0;
    }
    return isOpen;
}

/* The first halfword of a packet. */
enum {
    PACKET_PLAYER,                  /* name, looks and friend code; asks for a connection */
    PACKET_ACCEPT,                  /* the same, from the console that was asked */
    PACKET_READY,                   /* the menu is open */
    PACKET_CHOICE,                  /* the cursor is on this row of the menu */
    PACKET_DECIDED,
    PACKET_DECK = 6,                /* these four exchange the decks, and a random number */
    PACKET_DECK_ANSWER,
    PACKET_RANDOM,
    PACKET_RANDOM_ANSWER,
    PACKET_TRADE_END,
    PACKET_TRUNK,                   /* chooses cards for the trade */
    PACKET_TRADE_CARDS,
    PACKET_TRADE_CHOICE = 14,       /* the card that the player wants */
    PACKET_TRADE_AGREE,
    PACKET_TRADE_DONE,
    PACKET_RECIPE,
    PACKET_NO_RECIPE,
    PACKET_REFUSE,
    PACKET_ASK_TITLES,              /* sent by "Nightmare Troubadour", it seems */
    PACKET_TITLES,
    PACKET_ASK_CARDS,
    PACKET_CARDS                    /* one bit for each card: does the player have it */
};
/* Channels of the link. */
enum { CHANNEL_LIST = 2, CHANNEL_MENU, CHANNEL_TRADE = 6 };
#define DECK_PACKET_SIZE 0x126

/* The player's record as it is sent. */
typedef struct {
    u16 command;
    char friend[sizeof(Friend)];
} PlayerPacket;

/* ---- Main ---- */

/* The connection with a console nearby. */
enum {
    WIRELESS_OFF, WIRELESS_IDLE, WIRELESS_LOOKING = 3, WIRELESS_WAITING, WIRELESS_JOINED
};
typedef struct {
    char unk00[0x4b];
    u8 flags;                       /* 1: it lets others in */
    char unk4c[4];
    ListRow row;                    /* 0x50: what the console says about itself */
} FoundConsole;
extern void Wireless_ClearReceived(void);                /* forgets what has been received */
extern int Wireless_Receive(int channel, u16 *out);        /* receives; 0: nothing there */
extern int Wireless_Send(int channel, void *buffer, int size);  /* sends */
extern int Wireless_IsConnected(void);                 /* is there a connection? */
extern int Wireless_IsParent(void);                 /* is this the console that others joined? */
extern int Wireless_GetLinkLevel(void);                 /* the strength of the signal */
extern int Wireless_GetState(void);                 /* WIRELESS_... */
extern int Wireless_GetActivity(void);                 /* LINK_... */
extern void Wireless_SetActivity(int value);            /* sets it */
extern int Wireless_HasActivity(void);                 /* is it above 0? */
extern void Wireless_StartSearch(void);                /* looks for consoles */
extern FoundConsole *Wireless_GetParent(int index);
extern int Wireless_CountParents(void);                 /* how many there are */
extern void Wireless_JoinParent(int index);           /* joins one */
extern void Wireless_BecomeParent(void);                /* waits for others */
extern int Wireless_IsBusy(void);                 /* is it changing its state? */
extern void Wireless_Search(void);                /* Wireless_StartSearch */
extern void Wireless_RequestReset(void);                /* leaves, and looks again */
extern void Wireless_RequestStop(void);                /* turns it off */
extern void Wireless_Init(void);                /* starts it */
extern void Wireless_Close(void);                /* ends it */
extern int Wh_GetState(void);                 /* the state of the wireless part, 0: off */
/* What a console says about itself, while it waits or joins. */
extern void Wh_SetGameInfo(const void *info, int open);

/* The six give back the banks of video memory that GX_SetBankForBG and the others took. */
extern int Vram_ResetTexturePaletteBanks(void);
extern int Vram_ResetTextureBanks(void);
extern int Vram_ResetObjExtPaletteBanks(void);
extern int Vram_ResetBgExtPaletteBanks(void);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetBgBanks(void);

/* Either kind of connection. */
extern void Link_SetKind(int kind);            /* LINK_KIND_... */
extern int Link_GetKind(void);                 /* which one */
enum { LINK_KIND_NONE, LINK_KIND_WIRELESS, LINK_KIND_WIFI };
extern int Link_IsConnected(void);                 /* is it still connected? */
extern int Link_GetSignalStrength(void);                 /* the strength of the signal */
extern int Link_IsHost(void);                 /* is this console the first one? */
extern int Link_Send(int channel, void *data, int size);  /* sends */
extern int Link_Receive(int channel, void *out);            /* receives */

/* What the duel has to know about both players: the first index is the player's place there. */
extern s8 gSharedState_NameLanguages[PLAYERS];               /* the language of the next */
extern char gSharedState_PlayerNames[PLAYERS][26];       /* names */
extern char gSharedState_Player1Name[26];                  /* gSharedState_PlayerNames[1] */
extern int gDuelPlayerControls[PLAYERS];              /* 0 here, 2 on the other console */
typedef struct {
    u32 count;
    u32 extraCount;
    u32 sideCount;
    u16 cards[80];
    u16 extraCards[15];
    u16 sideCards[1];
    char unkCC[0x3c];
} Deck;                                         /* 0x108 bytes */
extern Deck gDuelDecks[PLAYERS];
struct NamedDeck;
/* The deck in a link packet starts two bytes in, without word alignment. */
extern void Duel_SetDeck(int player, const void *source);   /* a deck for the duel */
extern void Duel_GetDeck(int player, void *destination);
extern int Recipe_Load(int group, int index, char *recipe);   /* a recipe for a packet */

/* Parts of the saved game that the code reaches by their own addresses. The one without
 * a size gives the order of loads that the original has. */
extern char gSave_Name[];                    /* gSave.name */
extern u8 data_02105a4c[];                      /* .deckNameLanguage and the deck behind it */
extern char gSave_DeckName[];                    /* .deckName */
extern Deck data_02105a68;                      /* the deck */
extern struct {
    char pad00[0x52];
    u16 level;                                  /* gSave.level */
    u32 experience;
    u16 wifiLevel;
} data_0210594c[];
typedef struct DwcUserData WifiUserRecord;
extern WifiUserRecord gSave_DwcUserData;               /* for the Wi-Fi library */
/* Where scenes leave results for others, at the end of gSharedState. */
extern struct { char pad00[0x60]; u16 newCard; } data_02104dac;
extern struct { char pad00[0x68]; u16 wifiExperience, experience, points; } data_02104eac;

extern int Save_Write(void);                 /* saves the game */
extern int Save_HasError(void);                 /* not 0: that did not work */
extern int Save_ReadFriends(Friend *friends);      /* loads the friends */
extern int Save_WriteFriends(Friend *friends);      /* saves them */
extern int Save_NextLastMetNumber(void);                 /* the next number for Friend.lastMet */
extern void DWC_CreateExchangeToken(struct DwcUserData *userData, DwcRecord *key);
extern int DWC_IsEqualFriendData(const void *left, const void *right);

/* Cards */
extern char *Card_GetName(int id);           /* its name */
extern int Card_GetDeckLimit(int id);             /* how many a deck may have */
/* Both console and friend selection use the full return register. */
extern int Card_GetOwnedCount(int id);             /* how many the player has */
#define MAX_COPIES 3
extern void Card_Give(int id, int count); /* gives it to the player */
extern void Card_Take(int id, int count); /* takes it away */
extern void Card_SetOldGameTradeMark(int card, int enabled);
extern void *Card_LoadSmallPicture(int id);           /* loads its small picture; 0: the colours */
extern int Card_GetPasswordPrice(int card);             /* its price */
#define OLD_GAME_PRICE(card) (Card_GetPasswordPrice(card) * 7 / 10)

/* The page with the text of a card, on two layers. */
struct CardTextState;
extern struct CardTextState *CardText_GetState(void);                /* is it shown? then the card */
extern void CardText_Init(int background, int foreground);  /* sets it up */
extern int CardText_IsEnabled(void);                 /* there is a card */
extern int CardText_IsVisible(void);                 /* is it shown? */
extern void CardText_SetVisible(int active);           /* shows or hides it */
extern void CardText_SetCard(int id);            /* the text of this card */
extern int CardText_HasMore(void);                 /* is there more text? */
extern void CardText_TurnPage(void);                /* turns the page */
extern int CardText_Update(void);                 /* updates */
extern int CardText_Draw(void);                 /* draws */

/* More of the sprites, and other things. */
extern void Touch_GetStartPoint(int *x, int *y);      /* where the stylus was put down */
extern Sprite *SpriteList_GetAffine(int engine, int index);  /* the matrix of turned sprites */
extern int File_Exists(const char *path);     /* is there such a file? */
extern void Text_LoadFontsTo(int mask, char *dst, int unused);   /* loads them to that place */
#define FONT_MEMORY_SIZE 0x80000
extern void Text_LoadFonts(int mask);
struct GraphicsFile;
extern unsigned short *GraphicsFile_GetPalette(struct GraphicsFile *file);         /* the colours in a background file */
/* Like SpriteList_AddCell, but the next frame of an animation. */
extern Sprite *SpriteList_AddAnimation(int engine, CellAnimation *anim, int *position,
        u16 affineIndex,
    int doubleSize, void *matrix, int order, int priority, int pictureOffset, int palette,
    int mode, int mosaic);
extern void Scene_SetFunction(SceneStep scene);     /* goes to a scene */
extern void Overlay_Request(int first, int second, SceneStep start);     /* the same */
extern int Scene_ReturnToPrevious(void);                 /* back to the scene before */
extern int Duel_RunScene(void);                 /* the duel */
extern void MI_CpuCopy8(const void *src, void *dst, int size);

/* Pixels per step of the scroll bar. */
#define SCROLL_STEP 8

/* ---- This overlay ---- */

/* What all three scenes share. */
extern void Ov004_SetNextScreen(int screen);
extern int Ov004_IsMatchRunning(void);
extern void Ov004_PulsePalette(u16 *dst, const u16 *src, int count, int unused);
extern void Ov004_ShowStatusText(int text);
extern void Ov004_LoadSprites(SpriteSheet *sheet, const char *path, int engine, int pictureOffset,
    int paletteSlot);
extern void Ov004_FreeSprites(SpriteSheet *sheet);
extern void Ov004_DrawSprite(SpriteSheet *sheet, int engine, int x, int y, int priority,
    int frame);
extern void *Ov004_DrawAnimation(SpriteSheet *sheet, int engine, int x, int y, int priority,
    int index);
extern void Ov004_OpenUpperScreen(void);
extern void Ov004_DrawUpperScreen(void);
extern int Ov004_CloseUpperScreen(void);

/* The two panels on the upper screen, with name, level and picture. */
extern void Ov004_OpenPanel(int player);
extern void Ov004_ClosePanel(int player);
extern void Ov004_DrawPlayerPanels(void);          /* draws them */
extern void Ov004_LoadPanelText(int index, char *text);
extern void Ov004_DrawPanelText(int x, int y, int index);

/* A cursor is four corners: the same sprite with other flips. */
typedef struct { u32 attr01[4]; } CursorFlips;
#define CURSOR_TILE 0x18

/* Pictures of the lists. A row has a sprite with 64 by 64 pixels for the head. */
#define PORTRAIT_PICTURES 0x3080
#define PORTRAIT_SIZE 0x1000
#define ATTR01_PORTRAIT (ATTR01_64X64 | ATTR01_256_COLOURS)
#define REQUEST_MAP 0x200                       /* the place of its window in the map of BG2 */
#define REQUEST_MAP_SIZE 0x280

/* The number of the picture of a player's head, from LOOKS_...: hair and face. */
#define PORTRAIT(looks) \
    ((((looks) & LOOKS_FACE) >> LOOKS_FACE_SHIFT) - 1) * 10 + ((looks) & LOOKS_HAIR)

/* GraphicsLoadRequest.layer; as a bit field it changes the order of instructions much further on. */
#define LAYER_WORD(load) ((u16 *)&(load))[10]

/* Shows or hides layers. */
static inline void SetPlanes(volatile u32 *dispcnt, u32 mask, int isOn) {
    u32 planes = (*dispcnt & PLANES_MASK) >> 8;

    if (isOn) {
        *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes | mask);
    } else {
        *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes & ~mask);
    }
}

/* The dialog. */
extern int Ov004_LoadDialog(Dialog *dialog);
extern int Ov004_OpenDialog(Dialog *dialog, const char *text, int flags);
extern void Ov004_CloseDialog(Dialog *dialog);
extern int Ov004_HideDialog(Dialog *dialog);
extern int Ov004_UpdateDialog(Dialog *dialog);
extern int Ov004_DrawDialog(Dialog *dialog);

/* The list of consoles. */
extern void Ov004_OpenConsoles(void);
extern int Ov004_RunConsoles(void);
extern int Ov004_CloseConsoles(void);
extern int Ov004_ReadConsolesPacket(void);
extern void Ov004_RestartSearch(void);
extern void Ov004_ReadConsoles(void);
extern void Ov004_UpdateConsolesWaiting(void);
extern int Ov004_GetConsole(int index, ListRow *row);
extern void Ov004_ChooseConsole(int index);
extern void Ov004_SwitchConsolesWaiting(void);
extern int Ov004_ReadConsolesWaitButton(void);
extern int Ov004_ReadConsolesReturn(void);
extern void Ov004_ReadRequestButtons(void);
extern void Ov004_AcceptRequest(void);
extern void Ov004_RefuseRequest(void);
extern int Ov004_SendPlayerData(int command);
extern void Ov004_ShowConsolesStatus(int status);
extern void Ov004_LoadConsolesText(int index, char *text, int width);
extern void Ov004_LoadConsolesButton(int isWaiting);
extern void Ov004_DrawConsoles(void);
extern void Ov004_DrawConsole(int index);
extern void Ov004_DrawConsolePanel(int index, int palette);
extern void Ov004_ClearConsolePanel(int index);
extern void Ov004_DrawConsolesText(int x, int y, int index, int palette, int width);
extern void Ov004_DrawConsolesCursor(int x, int y, int width, int height);
extern void Ov004_DrawConsolesButton(void);
extern void Ov004_DrawRequest(void);

/* The menu for two connected consoles. */
extern void Ov004_OpenMenu(void);
extern int Ov004_RunMenu(void);
extern int Ov004_CloseMenu(void);
extern int Ov004_StoreOpponent(Friend *opponent);
extern int Ov004_ReadMenuPacket(void);
extern void Ov004_ReadMenu(void);
extern int Ov004_ReadMenuReturn(void);
extern int Ov004_ReadOldGameReturn(void);
extern void Ov004_MoveMenuCursor(int choice);
extern void Ov004_DecideMenu(void);
extern void Ov004_TakeBackMenu(void);
extern int Ov004_IsRecipeOffered(void);
extern int Ov004_DoMenuChoicesFit(void);
extern void Ov004_DrawMenu(void);
extern void Ov004_DrawOldGameReturn(void);

/* The trade. */
extern void Ov004_OpenTrade(void);
extern int Ov004_RunTrade(void);
extern int Ov004_CloseTrade(void);
extern int Ov004_ReadTradePacket(void);
extern void Ov004_ReadTrade(void);
extern void Ov004_DrawTrade(void);
extern void Ov004_ChooseTradeCard(void);
extern void Ov004_AgreeToTrade(void);
extern void Ov004_RefuseTrade(void);
extern void Ov004_FinishTrade(int isDone);
extern void Ov004_OpenTrunk(void);
extern void Ov004_LeaveTrade(void);
extern void Ov004_LoadTradeCard(int slot, int card);
extern void Ov004_LoadTradeText(int index, char *text);
extern void Ov004_DrawTradeText(int x, int y, int index);
extern void Ov004_DrawTradeCursor(int x, int y, int width, int height);
extern void Ov004_ShowTradeText(int text);
extern void Ov004_ShowTradeButtons(int isShown);
extern void Ov004_DarkenTradeRow(int isOn);
extern int Ov004_ReadOldGameTradePacket(void);
extern int Ov004_ReadOldGameTradeReturn(void);
extern int Ov004_DrawOldGameTrade(void);
extern void Ov004_FinishOldGameTrade(int isDone);

/* The card on the upper screen: its picture on a 3D card, and its text. */
extern void Ov004_OpenCardView(void);
extern void Ov004_ShowCard(int card);
extern void Ov004_ReadNextPage(void);
extern void Ov004_DrawCardPicture(int width);
extern void Ov004_FreeCardModel(void **files);

/* A card that somebody gave away. */
extern void Ov004_OpenNewCard(void);
extern int Ov004_RunNewCard(void);
extern int Ov004_CloseNewCard(void);

/* The Wi-Fi scene. */
extern int Ov004_SendPlayerDataWifi(int command);
extern void Ov004_TakeOpponentData(int index, const char *packet);
extern int Ov004_FindFriend(Friend *unused);
extern void Ov004_MergeFriends(Friend *opponent);
extern int Ov004_SendDeck(int command);
extern int Ov004_ReadWifiPacket(void);
extern void Ov004_PulseDialogColour(void);

/* Its menu: how to find an opponent. */
extern void Ov004_OpenSearch(void);
extern int Ov004_RunSearch(void);
extern void Ov004_CloseSearch(void);
extern void Ov004_ShowSearchMenu(int isShown);
extern int Ov004_IsSearchMenuDone(void);
extern void Ov004_ReadSearchMenu(void);
extern void Ov004_ReadSearchSettings(void);
extern int Ov004_HasForbiddenCard(void);
extern void Ov004_LoadSearchText(int index, char *text, int width);
extern void Ov004_LoadSearchSettingText(int setting);
extern void Ov004_DrawSearchText(int x, int y, int index, int palette, int width);
extern void Ov004_DrawSearchCursor(int x, int y, int width, int height);
extern void Ov004_DrawSearchMenu(void);
extern void Ov004_DrawSearchSettings(void);

/* The list of friends, much like the one of consoles. */
extern void Ov004_OpenFriends(void);
extern int Ov004_RunFriends(void);
extern void Ov004_CloseFriends(void);
extern void Ov004_ReadFriends(void);
extern void Ov004_UpdateFriendsWaiting(void);
extern int Ov004_GetFriend(int index, ListRow *row);
extern void Ov004_ChooseFriend(int index);
extern void Ov004_SwitchFriendsWaiting(void);
extern int Ov004_ReadFriendsWaitButton(void);
extern int Ov004_ReadFriendsReturn(void);
extern void Ov004_ShowFriendsStatus(int status);
extern void Ov004_LoadFriendsText(int index, char *text, int width);
extern void Ov004_LoadFriendsButton(int isWaiting);
extern void Ov004_DrawFriends(void);
extern void Ov004_DrawFriend(int index);
extern void Ov004_DrawFriendPanel(int index, int palette);
extern void Ov004_ClearFriendPanel(int index);
extern void Ov004_DrawFriendsText(int x, int y, int index, int palette, int width);
extern void Ov004_DrawFriendsCursor(int x, int y, int width, int height);
extern void Ov004_DrawFriendsButton(void);

/* The menu for a friend: a single duel or a match. */
extern void Ov004_OpenFriendMenu(void);
extern int Ov004_RunFriendMenu(void);
extern void Ov004_CloseFriendMenu(void);
extern void Ov004_ReadFriendMenu(void);
extern int Ov004_ReadFriendMenuReturn(void);
extern void Ov004_MoveFriendMenuCursor(int choice);
extern void Ov004_DecideFriendMenu(void);
extern void Ov004_TakeBackFriendMenu(void);
extern int Ov004_DoFriendChoicesFit(void);
extern void Ov004_DrawFriendMenu(void);

#endif /* GAME_OV004_CORE_H_ */
