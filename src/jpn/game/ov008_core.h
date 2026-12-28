/* game/ov008_core.h: overlay 8, buying card packs.
 *
 * Here the sub engine has the lower screen. It shows one of three pages:
 *  - the pack list: up to six packs side by side; "all" and "none" order every copy or none;
 *  - the copies page: every copy of one pack, to be ordered one by one;
 *  - the opening page: the copies that were bought, three at a time, with their five cards each.
 * The upper screen (PackInfo) shows the chosen pack with its name, its text and how many of its
 * cards the player has, or the text of a card, or the script of a pack that opens.
 *
 * The files are in /Getpack and /Pack; the table of scenes in main (gSceneTable) calls the scene
 * "buy packs". */
#ifndef GAME_OV008_CORE_H_
#define GAME_OV008_CORE_H_

#include "game/card_files.h"
#include "scene2d.h"
#include "card_data.h"
#include "script_player.h"

#define PACKS 26
#define MAX_COPIES 64
#define CARDS_IN_PACK 5
#define MAX_PACK_CARDS 60           /* different cards of one pack, and room for the 0 at the end */

/* A kind of pack. Two words of 32 bits each have a bit for each copy in stock. */
typedef struct {
    u16 id;                         /* from 1; 0: this row is empty */
    u16 unk02;
    int percent;                    /* of its cards that the player has */
    u16 price;
    u16 state;                      /* PACK_... */
    u16 stock;                      /* 0x0c: copies */
    u16 unk0e;
    u32 ordered[2];                 /* 0x10: copies that the player wants */
    u32 rarities[4];                /* 0x18: two bits for each copy: RARITY_ of its fifth card */
    union {                         /* 0x28: two bits for each RARITY_, see Ov008_DealCards */
        u32 luck;
        struct {
            u32 commonLuck : 2, : 30;
        };
    };
    u32 opened[2];                  /* 0x2c: of the copies that were bought */
} Pack;                             /* 0x34 bytes */
/* Pack.state. Both kinds of "new" have a sign; how old they are is decided in main. */
enum { PACK_NOT_ON_SALE, PACK_OLD, PACK_NEW, PACK_NEWER, PACK_NEWEST };
/* The names are guesses; the cards of the last one have the kinds 1 and 2 in Card_GetRarity. */
enum { RARITY_COMMON, RARITY_RARE, RARITY_SUPER_RARE, RARITY_ULTRA_RARE };
#define TWO_BITS(n) ((n) * 2)
#define PACK_PRICE 150

/* A set of sprites and what was loaded for it. */
typedef struct {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *sprites[12];
    void *loaded[2];                /* 0x38 */
} SpriteSet;                        /* 0x40 bytes */

/* PackShop.step */
enum {
    STEP_LOAD,
    STEP_TURN_ON,
    STEP_PACK_LIST,
    STEP_OPEN_COPIES,
    STEP_COPIES,
    STEP_BACK_TO_LIST,
    STEP_PAY,
    STEP_OPENING,
    STEP_CLOSE_OPENING,
    STEP_LIST_AGAIN,
    STEP_LEAVE
};

/* The scene. */
typedef struct {
    u16 step;
    u16 timer;
    u16 busy;                       /* only cleared: the opening page runs while it is 0 */
    u16 unk06;
    u32 random;                     /* 0x08: Ov008_Rand */
    u32 packsOnSale;                /* 0x0c: a bit for each kind of pack */
    Pack packs[PACKS];              /* 0x10: only those on sale */
    u16 repeatDelay;                /* 0x558: of a button that is held with the pen */
    u16 packCount;                  /* 0x55a: how many of the rows are used */
    int backTouched;                /* 0x55c: the pen went down there */
    int buyTouched;
    int hadStock;                   /* 0x564: there was something to buy at the start */
    int fromTome;                   /* 0x568: it is Tome who sells */
    CardFiles gameText;               /* 0x56c: the loaded texts of the game */
    PackFiles packText;                /* 0x5a8: the names and texts of the packs */
    SpriteSet spriteSets[2];        /* 0x5b4: SPRITES_... */
    u32 buttonsDown;                /* 0x634: BUTTON_..., for one frame */
    int cartTimer;                  /* 0x638: not 0: the shopping cart moves */
    int unk63c;
} PackShop;                         /* 0x640 bytes */
extern PackShop gOv008_Shop;

enum {
    BUTTON_BACK = 0x1, BUTTON_BUY = 0x2, BUTTON_ALL = 0x4, BUTTON_NONE = 0x8, BUTTON_LEFT = 0x10,
    BUTTON_RIGHT = 0x20, BUTTON_UP = 0x40, BUTTON_DOWN = 0x80, BUTTON_SCROLL_BAR = 0x100,
    BUTTON_OPEN_ALL = 0x200, BUTTON_NEXT_PAGE = 0x400
};
#define REPEAT_FRAMES 8
#define IS_BUTTON_DOWN(button) (gOv008_Shop.buttonsDown & (button))

/* The pack list. */
#define COLUMNS 6                   /* packs on the screen */
#define LIST_SLOTS 8                /* pictures of packs in the video memory */
#define NO_PACK PACKS
typedef struct {
    int unk00;
    u16 first : 8;                  /* the pack on the left */
    u16 column : 8;                 /* the cursor */
    u16 selected : 8;               /* the pack where the pen went down, or that was opened */
    u16 : 8;
} PackList;                         /* 8 bytes */
extern PackList gOv008_PackList;

/* The copies page. */
#define COPIES_IN_ROW 5
#define COPY_ROWS 2                 /* on the screen */
#define SCROLL_STEPS 4
typedef struct {
    int unk00;
    u16 firstRow : 8;
    u16 cursor : 8;                 /* 0 to 9 */
    u16 rows : 8;
    u16 selected : 8;               /* the last copy that was touched */
    u16 scroll;                     /* a signed byte: steps left, down (over 0) or up */
    u16 unk0a;
    u32 marks[2];                   /* 0x0c: a bit for each copy that is ordered */
    u32 buttonsDown;                /* 0x14: PackShop.buttonsDown while it scrolls */
    u32 total;                      /* 0x18: the price of everything; the other pages use it too */
} CopiesPage;                       /* 0x1c bytes */
extern CopiesPage gOv008_CopiesPage;

/* The opening page. */
#define OPENING_ROWS 3
#define OPENING_SLOTS 5             /* pictures of packs in the video memory */
typedef struct {
    u16 first;                      /* the copy at the top */
    u16 row;                        /* the cursor */
    u16 card;                       /* the cursor: 1 to 5, 0: the pack */
    u16 rarity;                     /* RARITY_ of the pack that was opened last */
    char paths[CARDS_IN_PACK][32];  /* 0x08: the pictures of its cards, for the script */
    u16 count;                      /* 0xa8: copies that were bought */
    u16 timer;                      /* 0xaa: while the script runs, from OPENING_FRAMES to 0 */
    int openingAll;                 /* opens one copy in each frame */
    int next;                       /* 0xb0: the one to be opened then */
    int allOpen;
    int openAllTouched;             /* no script any more, either */
    int nextPage;                   /* 0xbc: of the text of the card */
    u16 *cards;                     /* 0xc0: CARDS_IN_PACK for each copy */
    u16 opened;                     /* 0xc4: how many */
    u16 unkc6;
} OpeningPage;                      /* 0xc8 bytes */
extern OpeningPage gOv008_OpeningPage;
#define OPENING_FRAMES 0x1db
#define OPENING_FRAMES_RARE 0x19f

/* The upper screen. */
typedef struct PackInfo {
    Script *background;
    Script *picture;                /* of the pack or the card */
    Script *opening;                /* a pack that opens */
    int card;
    int pack;                       /* 0x10: Pack.id */
    int percent;
    int nameWidth;                  /* 0x18: pixels */
    int nameAreaWidth;
    int nameTimer;                  /* 0x20: counts up to the width + 96; nothing shows it */
    int frame;                      /* for the sign of the next page */
    TextState text;                 /* 0x28: of the pack */
    int morePages;                  /* 0x5c: the text goes on */
    int unk60[2];
    int drawing;                    /* 0x68: the text is being drawn, line by line */
    int shown;                      /* 0x6c */
    char path[0x20];                /* 0x70: of the picture */
} PackInfo;                         /* 0x90 bytes */
extern PackInfo gOv008_Info;
extern PackInfo *gOv008_InfoPointer;    /* always &gOv008_Info; most of the code uses this one */
#define PACK_TEXT_TILE 0x127
#define PACK_TEXT_COLUMNS 19
#define PACK_TEXT_ROWS 19
#define SIGN_TILE_OFFSET (0x290 * TILE_SIZE)        /* the sign for the next page */
#define PATH_PICTURE 0x29           /* the number of PackInfo.path for the scripts */
#define TEXT_PERCENT_COLLECTED 0x1c8        /* "%d%% collected" */

/* The scripts of the upper screen, in main. */
extern u32 gCardInfoPictureScript[];         /* a card */
extern u32 gShopInfoBackgroundScript[];         /* the background */
extern u32 gShopPackPictureScript[];         /* a pack */
extern u32 gPackOpeningScript[];         /* a pack that opens and its cards */
/* The first value that all scripts share. */
#define SHARED_FLAGS 0
enum { SHARED_FLAG_END = 1, SHARED_FLAG_OPENING = 2 };
#define SHARED_RARITY 2             /* the third one */

/* The sprites. Ov008_AddSprites wants the place of the pictures and colours of a set again. */
enum { SPRITES_BUTTONS, SPRITES_RARITY };
#define BUTTONS_PICTURE 2           /* 128 bytes each */
#define BUTTONS_COLOURS 0x400
#define RARITY_PICTURE 0x1f2
#define RARITY_COLOURS 0x40
enum { ANIMATION_BUTTONS, ANIMATION_CART, ANIMATION_NEW };  /* the last: two for each language */
enum { ANIMATION_RARE, ANIMATION_SUPER_RARE, ANIMATION_ULTRA_RARE, ANIMATION_NEW_CARD };

/* The cells of ANIMATION_BUTTONS; one more for a button that is held down. */
enum {
    CELL_BUY = 0,
    CELL_ALL = 2,
    CELL_NONE = 4,
    CELL_BACK = 7,
    CELL_LEFT = 9,
    CELL_RIGHT = 11,
    CELL_UP = 13,
    CELL_DOWN = 15,
    CELL_KNOB = 17,                 /* of the scroll bar */
    CELL_KNOB_VERTICAL = 19,
    CELL_BAR = 21,
    CELL_BAR_VERTICAL,
    CELL_NEXT_PAGE,
    CELL_STOCK = 25,                /* the frame of the stock: enough, 15 or less, sold out */
    CELL_TICK = 28,
    CELL_COINS,
    CELL_PACK,
    CELL_MORE_LEFT,
    CELL_MORE_RIGHT,
    CELL_OPEN_ALL = 36
};
#define DRAW_CELL(x, y, cell) \
    Ov008_AddSprites(x, y, SPRITES_BUTTONS, ANIMATION_BUTTONS, cell, BUTTONS_PICTURE, \
        BUTTONS_COLOURS, 0)
#define DRAW_CELL_BEHIND(x, y, cell) \
    Ov008_AddSprites(x, y, SPRITES_BUTTONS, ANIMATION_BUTTONS, cell, BUTTONS_PICTURE, \
        BUTTONS_COLOURS, 1)

/* Where the buttons are, for Ov008_IsTouched: left, top, right and bottom. */
#define TOUCH_BUY 2, 164, 44, 190
#define TOUCH_BACK 227, 164, 253, 190
#define TOUCH_ALL 46, 164, 72, 190
#define TOUCH_NONE 74, 164, 100, 190
#define TOUCH_LEFT 19, 126, 40, 150
#define TOUCH_RIGHT 214, 126, 235, 150
#define TOUCH_SCROLL_BAR 40, 126, 214, 150
#define TOUCH_UP 220, 25, 244, 46
#define TOUCH_DOWN 220, 133, 244, 154
#define TOUCH_SCROLL_BAR_VERTICAL 220, 46, 244, 133
#define TOUCH_STRIP_ABOVE 12, 12, 212, 20
#define TOUCH_STRIP_UNDER 12, 156, 212, 164
#define TOUCH_OPEN_ALL 86, 164, 170, 191
#define TOUCH_NEXT_PAGE 227, 0, 256, 20

/* Pictures for sprites in the video memory of the lower screen, in steps of 128 bytes. */
enum {
    TILE_STOCK_DIGITS = 0x242,      /* ten each for enough, 15 or less, sold out */
    TILE_COUNT_DIGITS = 0x260,
    TILE_PACK_CURSOR = 0x26a,
    TILE_SMALL_PACK_CURSOR = 0x27e,
    TILE_CARD_CURSOR = 0x284,
    TILE_POINTS_DIGITS = 0x288,
    TILE_POINTS_SIGN = 0x292,       /* "DP" */
    TILE_PACKS = 0x293,             /* 16 for each of LIST_SLOTS */
    TILE_OPENING = 0x293,           /* the sign while all packs open, in the same place */
    TILE_SMALL_PACKS = 0x2ab,       /* 12 for each of OPENING_SLOTS */
    TILE_CARDS = 0x2f3              /* 8 for each card */
};
#define TILES(n) ((n) << 7)         /* the address */
#define ATTR01_WINDOW 0x800         /* not shown: the layers get darker there */
#define ATTR01_256_COLOURS 0x2000
#define COPY_SPRITE(sprite) \
    MIi_CpuCopy16(sprite, SpriteList_Add(ENGINE_SUB, 0), sizeof(Sprite))

extern u32 Ov008_CountBits(u32 bits);
extern int Ov008_Rand(void);
extern int Ov008_IsTouched(int left, int top, int right, int bottom);

/* The scene: the steps in order, and what they use. */
extern SceneStep gOv008_PackShopSteps[];
extern int Ov008_InitPackShop(void);
extern int Ov008_UpdatePackShop(void);
extern int Ov008_FinishPackShop(void);
extern void Ov008_FindPacksOnSale(void);
extern void Ov008_LoadPacks(void);
extern void Ov008_CountCollected(void);
extern void Ov008_RemoveBoughtCopies(void);
extern int Ov008_GetOrderedCount(int row);
extern int Ov008_GetTotalPrice(void);
extern void Ov008_UpdateTotalPrice(void);

/* Graphics */
extern void Ov008_InitScreens(void);
extern void Ov008_LoadGraphics(void);
extern void Ov008_LoadSprites(void);
extern void Ov008_FreeSprites(SpriteSet *set);
extern void Ov008_PulseColours(u16 *dest, const u16 *colours, int count, int unused);
extern void Ov008_AddSprites(int x, int y, int set, int animation, int cell, int picture,
    int colours, int priority);
extern void Ov008_DrawFrame(void);
extern void Ov008_DrawPoints(int x, int y, int points, int palette);
extern void Ov008_DrawPackCursor(int x, int y);
extern void Ov008_DrawSmallPackCursor(int x, int y);
extern void Ov008_DrawCardCursor(int x, int y);
extern void Ov008_DrawScrollBar(int position, int max, int enabled);
extern void Ov008_GetTouchedScroll(int y, int *position, int max);

/* The pack list */
extern int Ov008_InitPackList(void);
extern int Ov008_UpdatePackList(void);          /* returns LIST_... */
extern void Ov008_TouchPackList(void);
extern void Ov008_ScrollPackList(int x);
extern void Ov008_ChooseTouchedColumn(int x);
extern void Ov008_OrderAll(void);
extern void Ov008_OrderNone(void);
extern void Ov008_LoadPackPicture(int row, int slot);
extern void Ov008_LoadPackPictures(void);
extern void Ov008_LoadScrolledPacks(int count, int right);
extern void Ov008_DrawPackList(void);
extern void Ov008_DrawPacks(void);
extern void Ov008_DrawNewSign(int x, int y, int state);
extern void Ov008_DrawStock(int x, int y, int stock, int look);
extern void Ov008_DrawOrderedCount(int x, int y, int count);
extern void Ov008_DrawListScrollBar(int position, int max);
extern void Ov008_DrawListCursor(int column);
enum { LIST_NOTHING, LIST_OPEN_COPIES, LIST_LEAVE, LIST_BUY, LIST_TOO_EXPENSIVE };

/* The copies page */
extern void Ov008_InitCopiesPage(int reset);
extern int Ov008_UpdateCopiesPage(void);        /* returns COPIES_... */
extern void Ov008_TouchCopiesPage(void);
extern void Ov008_ScrollCopiesPage(int y);
extern void Ov008_DrawCopiesPage(void);
extern void Ov008_DrawCopies(int scroll);
enum { COPIES_NOTHING, COPIES_BACK = 4, COPIES_BUY, COPIES_TOO_EXPENSIVE };

/* The opening page. The copies that were bought are numbered through all packs, from the last
 * row of PackShop.packs to the first. */
extern int Ov008_GetBoughtPack(int number);     /* the row of its pack */
extern int Ov008_GetBoughtCopy(int number);     /* its number in that pack */
#define IS_OPENED(number) \
    (gOv008_Shop.packs[Ov008_GetBoughtPack(number)].opened[Ov008_GetBoughtCopy(number) / 32] \
        & (1 << (Ov008_GetBoughtCopy(number) % 32)))
#define MARK_OPENED(number) \
    (gOv008_Shop.packs[Ov008_GetBoughtPack(number)].opened[Ov008_GetBoughtCopy(number) / 32] \
        |= 1 << (Ov008_GetBoughtCopy(number) % 32))
#define CHOSEN_COPY (gOv008_OpeningPage.first + gOv008_OpeningPage.row)
extern int Ov008_InitOpeningPage(void);
extern int Ov008_UpdateOpeningPage(void);       /* returns 1 when the player leaves it */
extern void Ov008_FinishOpeningPage(void);
extern void Ov008_TouchOpeningPage(void);
extern void Ov008_ScrollOpeningPage(int y);
extern void Ov008_OpenPack(int number);
extern void Ov008_DealCards(u16 *cards, int number);
extern int Ov008_TakeCopyRarity(int number);
extern int Ov008_ListPackCards(int row, int *cards, int kinds);
enum {
    CARDS_COMMON = 1 << RARITY_COMMON, CARDS_RARE = 1 << RARITY_RARE,
    CARDS_SUPER_RARE = 1 << RARITY_SUPER_RARE, CARDS_ULTRA_RARE = 1 << RARITY_ULTRA_RARE,
    CARDS_MISSING = 16              /* only those that the player does not have */
};
extern void Ov008_StartOpeningScript(void);
extern void Ov008_EndOpeningScript(void);
extern void Ov008_LoadSmallPackPicture(int row, int slot);
extern void Ov008_LoadCardPictures(int number, int slot);
extern void Ov008_LoadPacksAndCards(void);
extern void Ov008_LoadScrolledPacksAndCards(int count, int down);
extern void Ov008_DrawOpeningPage(void);
extern void Ov008_DrawBoughtPacks(void);
extern void Ov008_DrawCards(int packX, int packY, int number);
extern void Ov008_DrawOpeningCursor(int row);

/* The upper screen */
extern void Ov008_InitInfo(void);
extern void Ov008_FreeInfo(void);
extern void Ov008_UpdateInfoForPack(void);      /* for the pack that the cursor is on */
extern void Ov008_UpdateInfoForCard(void);
extern void Ov008_ShowPackInfo(int shown);
extern void Ov008_UpdatePackInfo(int nextPage);
extern void Ov008_SetInfoPack(int pack, int always);
extern void Ov008_SetInfoPercent(int percent);
extern void Ov008_DrawPackName(void);
extern void Ov008_StartPackText(int nextPage);
extern void Ov008_DrawPackText(void);
extern int Ov008_HasMorePackText(void);
extern void Ov008_TurnPackTextPage(void);
extern void Ov008_DrawPercent(void);
extern void Ov008_DrawNextPageSign(int shown);
extern void Ov008_ShowCardInfo(int shown);
extern void Ov008_SetInfoCard(int card, int always);
extern void Ov008_UpdateCardText(int nextPage);
extern void Ov008_DrawCardText(void);
extern int Ov008_HasMoreCardText(void);

/* Files */
extern const u16 gOv008_CursorColours[4];
extern const int gOv008_NextPageFrames[20];
extern const SpriteFiles gOv008_ButtonFiles, gOv008_RarityFiles;
extern char gOv008_PathBgUe[], gOv008_PathBgFrameOutExt[], gOv008_PathBgFrameOutAlt[];
extern char gOv008_PathBgBackground[], gOv008_PathPack01[], gOv008_PathObjStockNumeric[];
extern char gOv008_PathObjNumUe[], gOv008_PathObjStockCursor[], gOv008_PathObjSpackCursor[];
extern char gOv008_PathObjScardCursor[], gOv008_PathObjNumDp[], gOv008_PathTanka[];
extern char gOv008_PathObjAnime[], gOv008_PathPageLr[], gOv008_PathNoCard[];
/* With a number, and once more for the Japanese version of the game. */
extern char gOv008_PathPack[], gOv008_PathPackJapanese[];               /* a pack */
extern char gOv008_PathSmallPack[], gOv008_PathSmallPackJapanese[];
extern char gOv008_PathPackTexture[], gOv008_PathPackTextureJapanese[];
extern char gOv008_PathCardTexture[], gOv008_CardPicturePathFormat[];                /* a card, twice */
extern char gOv008_CompleteSign[], gOv008_CompleteSignJapanese[];       /* "!" and a star */

/* Main: the saved packs and the cards. PACK is a Pack.id. */
extern int Store_GetClerk(void);                 /* who is in the store now: 1 is Tome */
extern u32 PackShop_GetPacksOnSale(void);                 /* PackShop.packsOnSale */
extern int Pack_TakeNewMark(int pack);             /* brings SavedPack.state up to date */
extern void Pack_DrawRarities(int pack);            /* draws lots for SavedPack.rarities */
extern void PackShop_PlanDelivery(void);                /* plans a delivery */
extern void PackShop_TakeDelivery(void);                /* and here it comes */
extern void PackShop_SellSome(void);                /* other customers buy something */
extern u16 SysWork_GetDay(void);                 /* the day */
extern u32 SysWork_GetTime(void);                 /* the time of the day, up to 255 */
extern int Time_GetSlot(int time);             /* in 16 parts */
extern void PackText_SetWork(PackFiles *files);       /* gives the names and texts a place to live */
extern void PackText_Load(int language);        /* loads them */
extern void PackText_Free(void);                /* frees them */
extern char *PackText_GetName(int index);           /* the name */
extern char *PackText_GetText(int index);           /* the text */
extern int Pack_ListCards(int pack, int *out, int capacity);    /* its cards, with a 0 at the end */
extern u32 Card_GetRarity(int id);             /* its kind: 4, 3, 2 and 1 are special */
extern int Card_WasObtained(int id);             /* not 0: the player has obtained it */
extern void Card_Give(int id, int count); /* both give it to the player */
extern void Card_SetPackMark(int card, int enabled);
extern void *Card_LoadSmallPicture(int id);           /* loads its small picture; 0: the colours */

/* SHOP_FLAG_: the stock went down already at that time of the day. */
#define SHOP_FLAG_TIME_8 0x8000
#define SHOP_FLAG_TIME_11 0x4000

/* The 3D engine of the upper screen, for the scripts */
extern void Object3d_Update(void);                /* one frame */
extern void Object3d_Draw(void);                /* draws */
extern void Object3d_Init(int count);           /* makes room for objects */
extern void Object3d_Finish(void);                /* frees it */
extern int TextureVram_Init(u16 textureBanks, u16 paletteBanks, u32 size, u32 source, u32 unk4);
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

/* The card text of main (/Duel2D/page_lr) */
extern void CardText_Init(int background, int foreground);          /* sets it up */
extern void CardText_SetVisible(int active);
extern void CardText_SetCard(int id);
extern int CardText_HasMore(void);                 /* is there more text? */
extern void CardText_TurnPage(void);                /* turns the page */
extern int CardText_Update(void);                 /* updates */
extern int CardText_Draw(void);                 /* draws */

#endif /* GAME_OV008_CORE_H_ */
