/* game/ov006_core.h: overlay 6, everything that shows lists of cards. It runs on top of overlay 5.
 *
 * It has eight scenes, each in a file of its own (ov006_deck_edit.c and so on): deck building, the
 * exchange with the side deck between two duels, the cards for a wireless trade, deck tuning, the
 * recipes (to look at, to send, and one that was received), the lists of limited cards, the card
 * list with its packs, and saving when the game is cleared.
 *
 * What they share:
 *  - CardStore: the cards themselves, as five lists, sorted and filtered, and the saved recipes;
 *  - the pages of the lower screen: ListPage, RecipePage and PackPage;
 *  - the upper screen: CardInfo with ModelView, and PackInfo;
 *  - what comes on top of a page: Popup (a menu), Dialog (a question) and Drag (a card on the pen).
 *
 * The names of the scenes are from the table of scenes in main (gSceneTable, gSceneTable). Most
 * functions return 1, and nothing looks at that.
 *
 * "Related" cards belong together with the chosen one; main has the lists. */
#ifndef GAME_OV006_CORE_H_
#define GAME_OV006_CORE_H_

#include "game/card_tables.h"

#include "card_monster.h"
#include "game/script_lists.h"
#include "ov005_core.h"
#include "scene2d.h"
#include "script_player.h"

/* ---- The cards ---- */

/* The five lists. The numbers of the last four are also those of the lists of limited cards:
 * forbidden, limited and semi-limited, with 0 for all of them. */
enum { LIST_TRUNK, LIST_DECK, LIST_SIDE, LIST_FUSION, LIST_RELATED, LISTS };
#define NO_LIST (-1)

enum { MAX_DECK = 80, MIN_DECK = 40, MAX_SIDE = 15, MAX_FUSION = 30 };

/* A deck, as it is in the saved game, in a recipe and on the wireless link. */
typedef struct NamedDeck {
    u8 language;                    /* of the name: LANGUAGE_... */
    char name[25];
    u8 pad1a[2];
    int deckCount;                  /* 0x1c */
    int sideCount;
    int fusionCount;
    u16 deck[80];                   /* 0x28: card numbers */
    u16 side[15];                   /* 0xc8 */
    u16 fusion[31];                 /* 0xe6 */
} Deck;                             /* 0x124 bytes */
extern Deck data_02105a4c;          /* the player's deck in the saved game */

/* One kind of card in a list. */
typedef union {
    struct {
        u16 id;
        u8 amount;
        u8 pad3;
    };
    u32 all;
} CardEntry;

#define TRUNK_SIZE 1520
#define LIST_SIZE 128
#define RELATED_SIZE 64
#define MAX_AMOUNT 9                /* of one card in a list */

/* How a list is sorted. */
enum {
    SORT_NAME, SORT_FRAME, SORT_ATTACK, SORT_DEFENCE, SORT_ATTRIBUTE, SORT_TYPE, SORT_LEVEL,
    SORT_ICON, SORT_LIMIT, SORT_NEW
};

/* What a list can leave out: each filter has a value, and -1 lets everything through. */
enum {
    FILTER_MARK, FILTER_FRAME, FILTER_LEVEL, FILTER_ATTRIBUTE, FILTER_TYPE, FILTER_ICON,
    FILTER_GENRE, FILTERS
};
#define NO_FILTER (-1)

/* Card_GetFrame: the frame of a card, which says what it is. */
enum {
    FRAME_NORMAL, FRAME_EFFECT, FRAME_RITUAL, FRAME_FUSION, FRAME_SPELL = 7, FRAME_TRAP = 8,
    /* only as the value of a filter */
    FRAMES_NORMAL_AND_EFFECT = 0xf0, FRAMES_SPELL_AND_TRAP
};

/* CardStore.kindCounts */
enum {
    KIND_NORMAL, KIND_EFFECT, KIND_RITUAL, KIND_FUSION, KIND_SPELL, KIND_TRAP,
    KIND_LEVEL_1_TO_4, KIND_LEVEL_5_AND_6, KIND_LEVEL_7_UP, KINDS
};

/* Where a recipe is. */
typedef enum {
    RECIPE_OWN,                     /* the player's: "My Recipe" */
    RECIPE_SAMPLE,                  /* received from a duelist: "Sample Recipe" */
    RECIPE_DECK,                    /* the player's deck */
    RECIPE_DUEL                     /* a deck for a duel, Duel_GetDeck */
} RecipeKind;
#define OWN_RECIPES 50
#define SAMPLE_RECIPES 32
#define MAX_SECTIONS 52             /* first letters, ranges of points, ...: what "jump" offers */

typedef struct CardStore {
    Deck deck;                      /* 0x0000: the name; the cards are in the lists */
    Deck packed;                    /* 0x0124: the lists as a deck, by Ov006_PackDeck */
    Deck ownRecipes[OWN_RECIPES];   /* 0x0248 */
    Deck sampleRecipes[SAMPLE_RECIPES];     /* 0x3b50: those that the player has, in order */
    short ownPercents[OWN_RECIPES];   /* 0x5fd0: of its cards that the player has */
    short samplePercents[SAMPLE_RECIPES];     /* 0x6034 */
    short sampleNumbers[SAMPLE_RECIPES];      /* 0x6074: where main has them */
    u32 hasOwn[64];                 /* 0x60b4: a bit for each */
    u32 hasSample[32];              /* 0x61b4 */
    int ownCount;                   /* 0x6234 */
    int sampleCount;
    int shownKind;                  /* 0x623c: RECIPE_... on the page */
    int shownNumber;                /* 0x6240: of the recipe, or the pack in the card list */
    short keptSorts[LISTS];           /* 0x6244: while a recipe is on the page */
    short keptFilters[LISTS][FILTERS];        /* 0x624e */
    int anyCard;                    /* 0x6294: a card can go to a list without being in another */
    int dropEmpty;                  /* 0x6298: the last copy takes the card out of the trunk */
    int onlySeen;                   /* 0x629c: cards that were never obtained stay unknown */
    CardEntry trunk[TRUNK_SIZE];    /* 0x62a0: the lists, by card number */
    CardEntry deckCards[LIST_SIZE]; /* 0x7a60 */
    CardEntry sideCards[LIST_SIZE]; /* 0x7c60 */
    CardEntry fusionCards[LIST_SIZE];       /* 0x7e60 */
    CardEntry relatedCards[RELATED_SIZE];   /* 0x8060 */
    u16 counts[LISTS];              /* 0x8160: different cards */
    u16 amounts[LISTS];             /* 0x816a: all copies */
    u16 firstAmounts[LISTS];        /* 0x8174: when the scene started */
    u16 kindCounts[LISTS][KINDS];   /* 0x817e: copies on the page */
    /* Each list three more times: what the filters let through, the same sorted for the page, and
     * the same with an entry for each copy. */
    CardEntry trunkFiltered[TRUNK_SIZE];    /* 0x81d8 */
    CardEntry trunkShown[TRUNK_SIZE];       /* 0x9998 */
    CardEntry deckFiltered[LIST_SIZE];      /* 0xb158 */
    CardEntry deckShown[LIST_SIZE];         /* 0xb358 */
    CardEntry deckCopies[LIST_SIZE];        /* 0xb558 */
    CardEntry sideFiltered[LIST_SIZE];      /* 0xb758 */
    CardEntry sideShown[LIST_SIZE];         /* 0xb958 */
    CardEntry sideCopies[LIST_SIZE];        /* 0xbb58 */
    CardEntry fusionFiltered[LIST_SIZE];    /* 0xbd58 */
    CardEntry fusionShown[LIST_SIZE];       /* 0xbf58 */
    CardEntry fusionCopies[LIST_SIZE];      /* 0xc158 */
    CardEntry relatedFiltered[RELATED_SIZE];        /* 0xc358 */
    CardEntry relatedShown[RELATED_SIZE];   /* 0xc458 */
    CardEntry relatedCopies[RELATED_SIZE];  /* 0xc558 */
    u16 filteredCounts[LISTS];      /* 0xc658 */
    u16 shownCounts[LISTS];         /* 0xc662 */
    u16 copyCounts[LISTS];          /* 0xc66c */
    short sections[LISTS][MAX_SECTIONS];      /* 0xc676: the first card of each, or -1 */
    short copySections[LISTS][MAX_SECTIONS];  /* 0xc87e: the same among the copies */
    u16 padca86;
    int (*readingIndex)[2];         /* 0xca88: where the reading of a card is in the next file */
    char *readings;                 /* 0xca8c: how the Japanese names are read */
    u16 *related;                   /* 0xca90 */
    int relatedCount;               /* 0xca94 */
} CardStore;                        /* 0xca98 bytes */
extern CardStore gOv006_CardStore;

extern short gOv006_SortOrders[LISTS];        /* SORT_... */
extern short gOv006_Filters[LISTS][FILTERS];
/* What the functions that compare and filter need. */
typedef struct {
    u16 sortKeys;                   /* a bit for each SORT_..., and SORT_KEY_... */
    u16 filterMask;                 /* a bit for each FILTER_... that has a value */
    int (*genres)[2];               /* the genres of each card, one bit for each */
} CardOrder;
extern CardOrder gOv006_Order;
#define SORT_KEY(sort) (1 << (sort))
#define SORT_KEY_THEN_FRAME 0x4000  /* cards that are equal so far */
#define SORT_KEY_THEN_NAME 0x8000
extern u8 gOv006_CardLimits[TRUNK_SIZE];    /* copies of a card in one deck, by its index */

/* The place of each attribute, type and icon when a list is sorted. */
extern const int gOv006_AttributeOrder[10], gOv006_TypeOrder[25];
extern const int gOv006_SpellOrder[7], gOv006_TrapOrder[7];
/* The icons again, as the numbers of FILTER_ICON and of the sections: spells 0 to 5, traps 6
 * to 8. */
extern const int gOv006_SpellSections[7], gOv006_TrapSections[7];

/* Sections by the attack or defence points. */
typedef struct {
    short first;
    short last;
} PointsRange;
#define POINTS_SECTIONS 28
extern const PointsRange gOv006_PointsSections[POINTS_SECTIONS];

/* The minus follows the ten digits. Each sorted key has one signed section number. */
#define WIDE_MINUS 10
#define LETTER_COUNT 177
typedef struct { u16 glyphs[WIDE_MINUS + 1]; u16 pad; } WideDigits;
typedef struct { u16 keys[LETTER_COUNT]; u16 pad; } LetterKeys;
typedef struct { s8 numbers[LETTER_COUNT]; s8 pad[3]; } LetterSections;
typedef struct {
    const u16 *wideDigits;
    const u16 *letters;
    const u16 *plainLetters;    /* Unmarked hiragana, unused here. */
    const s8 *sections;         /* One-based. */
} LetterTables;

extern WideDigits gOv006_WideDigits;
extern LetterKeys gOv006_Letters, gOv006_PlainLetters;
extern const LetterSections gOv006_LetterSections;
extern LetterTables gOv006_LetterTables;
/* The section from 0: letters with accents count as the plain ones, 0 is for all others. */
extern const s8 gOv006_AsciiSections[];

extern void Ov006_ConstructCardStore(CardStore *store);
extern void Ov006_DestroyCardStore(CardStore *store);
extern int Ov006_InitStoreForDeckEdit(CardStore *store);
extern int Ov006_FinishStoreForDeckEdit(CardStore *store);
extern int Ov006_InitStoreForRecipes(CardStore *store);
extern int Ov006_FinishStoreForRecipes(CardStore *store);
extern int Ov006_KeepDeck(CardStore *store);
extern int Ov006_RestoreDeck(CardStore *store);
extern int Ov006_ShowRecipe(CardStore *store, int kind, int number);
extern int Ov006_ShowPackCards(CardStore *store, int pack);
extern int Ov006_InitStoreForSideExchange(CardStore *store);
extern int Ov006_FinishStoreForSideExchange(CardStore *store, int save);
extern int Ov006_InitStoreForTradeList(CardStore *store);
extern int Ov006_FinishStoreForTradeList(CardStore *store, int save);
extern int Ov006_InitStoreForDeckTune(CardStore *store);
extern int Ov006_FinishStoreForDeckTune(CardStore *store);
extern int Ov006_InitStoreForLimitList(CardStore *store);
extern int Ov006_FinishStoreForLimitList(CardStore *store);
extern int Ov006_HasRecipe(CardStore *store, int kind, int number, int askMain);
extern int Ov006_GetRecipeCount(CardStore *store, int kind);
extern Deck *Ov006_GetRecipe(CardStore *store, int kind, int number);
extern int Ov006_GetRecipePercent(CardStore *store, int kind, int number);
extern int Ov006_GetRecipeNumber(CardStore *store, int kind, int number);
extern u16 Ov006_GetShownCount(CardStore *store, int list, int copies);
extern u16 Ov006_GetShownCard(CardStore *store, int list, int index, int copies);
extern int Ov006_GetShownAmount(CardStore *store, int list, int index, int copies);
extern int Ov006_FindShownCard(CardStore *store, int list, int card, int copies);
extern short Ov006_GetSectionStart(CardStore *store, int list, int section, int copies);
extern int Ov006_GetCardAmount(CardStore *store, int list, int card);
extern int Ov006_CountSameCards(CardStore *store, int list, int card, int *found);
extern int Ov006_FindCardOverLimit(CardStore *store);
extern int Ov006_MoveCards(CardStore *store, int to, int from, int card, int amount);
extern int Ov006_MoveAndShowCards(CardStore *store, int to, int from, int card, int amount);
extern int Ov006_DeleteRecipe(CardStore *store, int number);
extern int Ov006_SaveRecipe(CardStore *store, int number);
extern int Ov006_LoadRecipeIntoDeck(CardStore *store, int kind, int number);
extern int Ov006_EmptyDeck(CardStore *store);
extern int Ov006_RebuildLists(CardStore *store);
extern int Ov006_RebuildList(CardStore *store, int list);
extern int Ov006_SetSortOrder(CardStore *store, int list, int sort);
extern int Ov006_GetSortOrder(CardStore *store, int list);
extern int Ov006_SetFilter(CardStore *store, int list, int filter, int value);
extern int Ov006_GetFilter(CardStore *store, int list, int filter);
extern int Ov006_FillTrunk(CardStore *store);
extern int Ov006_FillTrunkFromPack(CardStore *store, int pack);
extern int Ov006_TakeDeckFromTrunk(CardStore *store);
extern int Ov006_AddDeckToTrunk(CardStore *store);
extern int Ov006_PackDeck(CardStore *store);
extern int Ov006_FilterList(CardStore *store, int list);
extern int Ov006_CopyList(CardStore *store, int list, int filtered);
extern int Ov006_ClearList(CardStore *store, int list, int filtered);
extern int Ov006_IndexSections(CardStore *store, int list);
extern int Ov006_LoadRecipes(CardStore *store);
extern int Ov006_LoadCardLimits(CardStore *store);
extern int Ov006_LoadReadings(CardStore *store);
extern int Ov006_FreeReadings(CardStore *store);
extern char *Ov006_GetReading(CardStore *store, int card);
extern int Ov006_LoadGenres(CardStore *store);
extern int Ov006_FreeGenres(CardStore *store);
extern int Ov006_HasGenre(int card, int genre);
extern int Ov006_AllocRelatedCards(CardStore *store);
extern int Ov006_FreeRelatedCards(CardStore *store);
extern int Ov006_FindRelatedCards(CardStore *store, int card, int onlyAsk, int fillList);
extern int Ov006_GetRelatedCount(CardStore *store);
extern u16 Ov006_GetRelatedCard(CardStore *store, int index);
extern int Ov006_ChooseSortKeys(CardStore *store, int list);
extern int Ov006_CompareEntries(const void *a, const void *b);
extern int Ov006_CompareCards(const void *a, const void *b);
extern int Ov006_CompareCardsKnownFirst(const void *a, const void *b);
extern int Ov006_PassesFilters(int list, int card);
extern int Ov006_CompareCardIds(const void *a, const void *b);
extern int Ov006_GetLetterSection(CardStore *store, int letter);
extern int Ov006_CompareLetters(const void *a, const void *b);
extern int Ov006_GetPointsSection(CardStore *store, int points);
extern int Ov006_ComparePointsToRange(const void *points, const void *range);
extern int Ov006_PrintNumber(void *unused, char *out, int number);
extern int Ov006_PrintWideNumber(void *unused, u8 *out, int number);

/* Lets every card of a list through. */
static inline void ClearFilters(CardStore *store, int list) {
    Ov006_SetFilter(store, list, FILTER_MARK, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_FRAME, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_LEVEL, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_ATTRIBUTE, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_TYPE, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_ICON, NO_FILTER);
    Ov006_SetFilter(store, list, FILTER_GENRE, NO_FILTER);
}

/* The cards of a list, and what the page shows of them: either once for each kind of card, or once
 * for each copy. The trunk is always the first. */
static inline CardEntry *GetList(CardStore *store, int list) {
    CardEntry *entries;

    switch (list) {
    case LIST_TRUNK:
        entries = store->trunk;
        break;
    case LIST_DECK:
        entries = store->deckCards;
        break;
    case LIST_SIDE:
        entries = store->sideCards;
        break;
    case LIST_FUSION:
        entries = store->fusionCards;
        break;
    case LIST_RELATED:
        entries = store->relatedCards;
        break;
    }
    return entries;
}

static inline CardEntry *GetShownList(CardStore *store, int list, int copies) {
    CardEntry *entries;

    switch (list) {
    case LIST_TRUNK:
        entries = store->trunkShown;
        break;
    case LIST_DECK:
        entries = copies ? store->deckCopies : store->deckShown;
        break;
    case LIST_SIDE:
        entries = copies ? store->sideCopies : store->sideShown;
        break;
    case LIST_FUSION:
        entries = copies ? store->fusionCopies : store->fusionShown;
        break;
    case LIST_RELATED:
        entries = copies ? store->relatedCopies : store->relatedShown;
        break;
    }
    return entries;
}

/* ---- The pages; each keeps its own time and says when it is finished ---- */

/* ListPage.mode */
enum {
    PAGE_DECK_EDIT, PAGE_SIDE_EXCHANGE, PAGE_TRADE_LIST, PAGE_DECK_TUNE, PAGE_RECIPE,
    PAGE_LIMIT_LIST, PAGE_CARD_LIST
};
/* ListPage.result */
enum { LIST_RESULT_BACK, LIST_RESULT_RECIPES, LIST_RESULT_TIME_UP, LIST_RESULT_LINK_LOST };

/* The buttons of a page with a list. */
enum {
    BUTTON_BACK, BUTTON_RECIPES, BUTTON_VIEW, BUTTON_SORT, BUTTON_JUMP, BUTTON_MORE_TEXT,
    BUTTON_CLEAR_FILTERS, BUTTON_FILTER_FRAME, BUTTON_FILTER_LEVEL, BUTTON_FILTER_ATTRIBUTE,
    BUTTON_FILTER_TYPE, BUTTON_FILTER_ICON, BUTTON_FILTER_GENRE, BUTTON_FILTER_MARK,
    BUTTON_FIRST_LIST,                          /* one for each list, LIST_TRUNK to LIST_FUSION */
    BUTTON_LAST_LIST = 17,
    BUTTON_SCROLL_BAR, BUTTON_SCROLL_BACK, BUTTON_SCROLL_ON, BUTTON_SCROLL_THUMB,
    BUTTON_FIRST_RELATED, BUTTON_LAST_RELATED = 25,     /* one for each row */
    BUTTON_FIRST_MARK, BUTTON_LAST_MARK = 29,           /* the same */
    BUTTON_TURN_INFO, BUTTON_TURN_MODEL,                /* only in the card list */
    LIST_BUTTONS
};
#define NO_BUTTON (-1)
#define LIST_ROWS 4
#define RELATED_ROWS 3              /* the chosen card is above them */
#define LIST_COLUMNS 10             /* when the list shows a picture for each card */

/* A list on the page. */
typedef struct {
    int column;                     /* the cursor */
    int row;
    int first;                      /* the row at the top */
    int count;                      /* cards, or copies in the view with pictures */
    int rows;
    int unk14;
    int unk18;
    s8 hasRelated[LIST_ROWS];       /* 0x1c: for the rows on the screen */
    u32 pictures : 1;               /* 0x20: ten in a row, not one card with its name */
    u32 scrolls : 1;
    u32 : 30;
} ListView;                         /* 0x24 bytes */

/* What the page does in the next frame. */
enum {
    LIST_REQUEST_NONE,
    LIST_REQUEST_MOVE,              /* the card at the cursor from list b to list a */
    LIST_REQUEST_RELATED,           /* shows the cards that are related to card a */
    LIST_REQUEST_MARK,              /* turns the mark of card a on or off */
    LIST_REQUEST_SORT,              /* by a */
    LIST_REQUEST_FILTER,            /* filter a gets the value b; a = -1: no filters */
    LIST_REQUEST_DIALOG             /* opens dialog a about card b */
};
typedef struct {
    int kind;
    int a;
    int b;
} ListRequest;

/* What the pen touches. */
enum {
    TOUCH_NONE,
    TOUCH_BUTTON,                   /* a: BUTTON_... */
    TOUCH_CARD,                     /* a: column, b: row */
    TOUCH_COPY,                     /* a small card at the bottom; a: its list, b: the card */
    TOUCH_LIST                      /* the area of the list, while a card is on the pen */
};
typedef struct {
    int kind;
    union {
        struct {
            int a;
            int b;
        };
        unsigned long long both;
    };
} Touched;

typedef enum { FALSE, TRUE } Bool;

/* IsSameTouch, IsPopupOpen and IsDialogOpen match the original when inlined. */
static inline Bool IsSameTouch(Touched *a, Touched *b) {
    if (a->kind == b->kind) {
        if (a->both == b->both) {
            return TRUE;
        }
    }
    return FALSE;
}

typedef struct ListPage {
    Script *script;                 /* 0x000 */
    TextState text;                 /* 0x004 */
    int step;                       /* 0x038 */
    int frame;                      /* 0x03c: of the step */
    int mode;                       /* 0x040: PAGE_... */
    int result;                     /* 0x044: LIST_RESULT_... */
    int cursorOnList;               /* 0x048: not on the buttons */
    int buttonPlace;                /* 0x04c: of the cursor among the buttons */
    int list;                       /* 0x050: LIST_... */
    int button;                     /* 0x054: the pressed one, or NO_BUTTON */
    int dragFrom;                   /* 0x058: the list of the card on the pen */
    int listBefore;                 /* 0x05c: LIST_RELATED goes back to it */
    int relatedTo;                  /* 0x060: the card at the top of LIST_RELATED */
    int startFrame;                 /* 0x064 */
    int extraFrames;                /* 0x068: SharedState.extraFrames, added up */
    int secondsLeft;                /* 0x06c */
    int rowsToLoad;                 /* 0x070: a bit for each row with new pictures; 0 for all */
    int timed;                      /* 0x074 */
    int hasFilter;                  /* 0x078: at least one */
    int ready;                      /* 0x07c: the first frames are over */
    int keepPictures;               /* 0x080: no row has new pictures */
    int drawRelatedTo;              /* 0x084: relatedTo is new */
    ListRequest request;            /* 0x088 */
    Touched touched;                /* 0x094: where the pen came down */
    ListView views[LISTS];          /* 0x0a0 */
    char noPath[32];                /* 0x154: file 0 of the script: no picture */
    char cardPaths[LIST_ROWS * LIST_COLUMNS][32];   /* 0x174: file 1 and so on */
} ListPage;                         /* 0x674 bytes */
extern ListPage gOv006_ListPage;
/* In the save, offset 8: which lists show pictures, one bit for each. The second one is for the
 * limit list, the third one for the card list. */
extern u8 gSave_ListPictureBits[3];

/* A button on the screen: where it is and its pictures. */
typedef struct {
    short x, y;
    short priority, order;
    int set;
    int picture;
    int pressedPicture;
} ButtonSprite;                     /* 0x14 bytes */

typedef struct {
    short left, top, right, bottom;
} TouchRect;
typedef struct {
    TouchRect area;
    int button;
} TouchArea;                        /* 0xc bytes */

typedef struct {
    short x, y;
} ScreenPoint;

/* Where the cursor can go among the buttons, and which cursor it is there. */
typedef struct {
    short x, y;
    int cursor;
    int button;
} ButtonPlace;                      /* 0xc bytes */
extern ButtonPlace gOv006_MenuItemsDeckEdit[12], gOv006_MenuItemsTradeList[11];
extern ButtonPlace gOv006_MenuItemsOther[3];

/* Values of a sprite, besides those in script_player.h. The first two choose the picture; the names
 * of the last three are a guess from the numbers in the tables. */
enum { VALUE_SET = 12, VALUE_SPRITE, VALUE_PALETTE, VALUE_PRIORITY = 17, VALUE_ORDER };
#define OBJECT_SHOWN 1              /* a bit of VALUE_FLAGS */
#define OBJECT_OFF 4                /* another one, for what cannot be used; its look is a guess */

/* The tiles of the text layer of the page. Tile 2 is the first of the area for texts, which has one
 * tile for each place in the map. */
#define FIRST_TEXT_TILE 2
#define TEXT_TILES(x, y) ((FIRST_TEXT_TILE + MAP_AT(x, y)) * TILE_SIZE) /* bytes to that place */
enum {                              /* info_icon */
    TILE_ATTACK = 0x322, TILE_DEFENCE, TILE_LEVEL, TILE_TRUNK, TILE_DECK, TILE_SIDE, TILE_TRADE,
    TILE_DIGITS,                    /* 0x329: info_num, as GLYPHS_LARGE */
    TILE_LIMITS = 0x339,            /* info_limit */
    TILE_ATTRIBUTES = 829,          /* four for each row */
    TILE_TYPES = 845                /* the same, for icons of spells and traps too */
};
enum {
    PALETTE_ICONS = 2, PALETTE_DIGITS, PALETTE_LIMITS, PALETTE_ATTRIBUTES,  /* one for each row */
    PALETTE_TYPES = 9
};

/* Texts of the game */
enum {
    TEXT_ALL_CARDS = 0x1cd,         /* "All Cards" */
    TEXT_COLLECTED,                 /* "%d%% collected" */
    TEXT_CARDS,                     /* "%d cards" */
    TEXT_CARDS_COLLECTED,           /* "%d cards / %d.%d%% collected" */
    TEXT_CAN_EXCHANGE = 0x476,      /* "Can exchange cards w/your Side Deck." */
    TEXT_MOVE_TO_DECK,              /* "Move %s cards to your Deck." */
    TEXT_MOVE_TO_SIDE,              /* "Move %s cards to your Side Deck." */
    TEXT_EXCHANGE,                  /* "Exchange cards with Side Deck" */
    TEXT_TIME_REMAINING,            /* "Time Remaining:" */
    TEXT_SELECT_FOR_TRADE = 0x47f,  /* "Select cards you want to trade." */
    TEXT_CAN_SELECT_MORE,           /* "You can select %s more cards." */
    TEXT_CANNOT_SELECT_MORE,        /* "You cannot select any more cards." */
    TEXT_TRADE_TITLE,               /* "Select cards to trade" */
    TEXT_LIMIT_LISTS = 0x489,       /* four: "All Forbidden/Limited Cards" and so on */
    TEXT_FOUND_IN = 0x49b,          /* "Found in which pack:" */
    TEXT_RECEIVED_FROM,             /* "Received from:" */
    TEXT_DECK_MENU = 0x449,         /* "Deck Menu" */
    TEXT_CARD_LIST = 0x459,         /* "Card List" */
    TEXT_MY_RECIPE = 0x45b,         /* "My Recipe", and then "Sample Recipe" */
    TEXT_DUELISTS = 0x578           /* the names of the duelists */
};
#define MAX_TRADE 10                /* cards for one trade */

/* RecipePage.result */
enum {
    RECIPE_RESULT_BACK, RECIPE_RESULT_NAME_DECK, RECIPE_RESULT_NAME_RECIPE, RECIPE_RESULT_SHOW,
    RECIPE_RESULT_CHOSEN,
    RECIPE_RESULT_NONE              /* the player leaves without choosing one */
};
/* RecipePage.purpose */
enum {
    RECIPES_TO_SAVE, RECIPES_TO_READ, RECIPES_TO_DELETE, RECIPES_TO_RENAME, RECIPES_TO_VIEW,
    RECIPES_TO_SEND, RECIPES_RECEIVED
};
#define RECIPE_KINDS 2              /* on the page: RECIPE_OWN and RECIPE_SAMPLE */
#define RECIPE_ROWS 6               /* on the screen */
#define RECIPE_ROW_HEIGHT 19

/* The deck menu, which comes before the list. */
enum {
    DECK_MENU_BACK, DECK_MENU_SAVE, DECK_MENU_READ, DECK_MENU_RENAME, DECK_MENU_DELETE,
    DECK_MENU_EMPTY, DECK_MENU_RESET, DECK_MENU_NAME_DECK, DECK_MENU_BUTTONS
};
enum { DECK_MENU_COLUMNS = 4, DECK_MENU_ROWS = 2 };         /* but the last place is empty */
#define DECK_MENU_BUTTON(column, row) ((column) + ((row) * DECK_MENU_COLUMNS + 1))
/* The buttons of the list. */
enum {
    RECIPE_BUTTON_BACK, RECIPE_BUTTON_SHOW, RECIPE_BUTTON_OWN, RECIPE_BUTTON_SAMPLE,
    RECIPE_BUTTON_SCROLL_BAR, RECIPE_BUTTON_SCROLL_BACK, RECIPE_BUTTON_SCROLL_ON,
    RECIPE_BUTTON_SCROLL_THUMB, RECIPE_BUTTONS
};

/* A list with a scroll bar. */
typedef struct {
    int row;                        /* the cursor, on the screen */
    int first;                      /* the row at the top */
    int count;
    union {
        struct {
            u32 scrolls : 1;        /* there are more rows than fit */
            u32 : 31;
        };
        u32 flags;
    };
} ListPlace;

/* What the page does in the next frame. */
enum {
    RECIPE_REQUEST_NONE, RECIPE_REQUEST_SAVE, RECIPE_REQUEST_READ, RECIPE_REQUEST_DELETE,
    RECIPE_REQUEST_CHOOSE, RECIPE_REQUEST_EMPTY_DECK, RECIPE_REQUEST_RESET_DECK,
    RECIPE_REQUEST_DIALOG           /* opens dialog a about b */
};
/* What the pen touches; TOUCH_BUTTON is the same. */
enum { TOUCH_ROW = 2, TOUCH_TAB };

#define RECIPE_CARDS (MAX_DECK + MAX_SIDE + MAX_FUSION)
typedef struct RecipePage {
    Script *menu;                   /* 0x0000: the deck menu */
    Script *list;                   /* the list of recipes */
    Script *frame;                  /* behind both */
    Script *cards;                  /* those of the recipe at the cursor, on the upper screen */
    TextState text;                 /* 0x0010 */
    int step;                       /* 0x0044 */
    int stepFrame;
    int closingFrame;
    int result;                     /* 0x0050: RECIPE_RESULT_... */
    u32 chosen;                     /* 0x0054: RECIPE_CHOICE */
    int purpose;                    /* 0x0058: RECIPES_TO_... */
    int column, row;                /* 0x005c: of the cursor in the deck menu */
    int kind;                       /* 0x0064: the open tab, RECIPE_OWN or RECIPE_SAMPLE */
    int ready;                      /* 0x0068: takes input */
    int toList;                     /* from the menu to the list */
    int startsOnList;               /* 0x0070 */
    int leaves;                     /* the page ends after the list; no way back to the menu */
    int isClosing;                  /* 0x0078: the changed list stays for a moment */
    ListRequest request;            /* 0x007c: RECIPE_REQUEST_... */
    Touched touched;                /* 0x0088: where the pen came down */
    int touchedNumber;              /* 0x0094: the recipe at that time */
    int button;                     /* 0x0098: below the pen, or NO_BUTTON */
    ListPlace places[RECIPE_KINDS]; /* 0x009c */
    char cardPaths[RECIPE_CARDS][32];       /* 0x00bc */
} RecipePage;                       /* 0x105c bytes */
extern RecipePage gOv006_RecipePage;

#define RECIPE_CHOICE(kind, number) ((u16)(number) | ((u16)(kind) << 16))
static inline RecipeKind GetRecipeKind(RecipePage *page) {
    return page->kind == 0 ? RECIPE_OWN : RECIPE_SAMPLE;
}

/* The number of the recipe at the cursor. */
#define CHOSEN_RECIPE(page) \
    ((page)->places[(page)->kind].first + (page)->places[(page)->kind].row)

/* What the page keeps until it opens again. */
typedef struct {
    int purpose;
    int column, row;
    int kind;
    ListPlace places[RECIPE_KINDS]; /* 0x10 */
} RecipePagePlace;                  /* 0x30 bytes */
extern RecipePagePlace gOv006_RecipePagePlace;

/* The memory of the page, as its static variables lie one after the other. In two functions the
 * original counts from the first one. */
typedef struct {
    int destructor[3];
    RecipePagePlace place;
    RecipePage page;
} RecipePageMemory;
extern int gOv006_RecipePageDestructor[3];
#define RECIPE_PAGE_MEMORY ((RecipePageMemory *)gOv006_RecipePageDestructor)

/* For each purpose. */
enum { SHOWS_OWN, SHOWS_SAMPLES, SHOWS_BOTH };
typedef struct {
    short shows;                    /* which recipes */
    short title;                    /* a text */
} RecipePageKind;
extern RecipePageKind gOv006_RecipePageKinds[7];

/* A button that the keys can choose too. */
typedef struct {
    short x, y;
    short column, row;              /* -1: only for the pen */
    short priority, order;
    int set;
    int picture;
    int chosenPicture;              /* the cursor is on it */
    int pressedPicture;
} MenuButton;                       /* 0x1c bytes */
extern MenuButton gOv006_RecipeMenuButtons[DECK_MENU_BUTTONS];

/* The areas for texts on BG3 of the sub engine, by their first tiles. */
enum { DECK_MENU_TITLE_TILE = 2, DECK_MENU_NAME_TILE = 41, DECK_MENU_HELP_TILE = 98 };
enum {
    RECIPE_TITLE_TILE = 2, RECIPE_NAMES_TILE = 98, RECIPE_SOURCE_TILE = 674, RECIPE_TABS_TILE = 770,
    RECIPE_SECOND_TAB_TILE = 818
};

#define PACK_ROWS 6                 /* on the screen */
/* PackPage.result */
enum { PACK_RESULT_BACK, PACK_RESULT_SHOW };
#define PACK_ROW_HEIGHT 22
enum { PACKS = 26, PACK_ROWS_IN_LIST = PACKS + 1 };         /* "All Cards" is the first row */
enum {
    PACK_BUTTON_BACK, PACK_BUTTON_SHOW,
    PACK_BUTTON_MORE_TEXT,          /* on the text about the pack */
    PACK_BUTTON_SCROLL_BAR, PACK_BUTTON_SCROLL_BACK, PACK_BUTTON_SCROLL_ON,
    PACK_BUTTON_SCROLL_THUMB, PACK_BUTTONS
};

typedef struct {
    int id;                         /* 0 for all cards */
    int perMille;                   /* of its cards that the player has had */
    int owned;
    int total;
} PackRow;

typedef struct PackPage {
    Script *list;                   /* 0x000 */
    Script *frame;                  /* the page ends when it has closed */
    TextState text;                 /* 0x008 */
    int step;                       /* 0x03c */
    int stepFrame;
    int result;                     /* 0x044: PACK_RESULT_... */
    int pack;                       /* 0x048: the chosen one, 0 for all cards */
    int place;                      /* 0x04c: an index of places, always 0 */
    int ready;                      /* 0x050: takes input */
    int keepsPlace;                 /* 0x054: takes gOv006_PackPagePlace */
    Touched touched;                /* 0x058: where the pen came down */
    int touchedRow;                 /* 0x064: the row of the list at that time */
    int button;                     /* 0x068: below the pen, or NO_BUTTON */
    ListPlace places[1];            /* 0x06c */
    PackRow rows[PACK_ROWS_IN_LIST];        /* 0x07c */
    int rowCount;                   /* 0x22c */
} PackPage;                         /* 0x230 bytes */
extern PackPage gOv006_PackPage;
/* The row of the list at the cursor. */
#define CHOSEN_PACK(page) \
    ((page)->places[(page)->place].first + (page)->places[(page)->place].row)

typedef struct {
    int place;
    ListPlace places[1];
} PackPagePlace;                    /* 0x14 bytes */
extern PackPagePlace gOv006_PackPagePlace;

enum { PACK_TITLE_TILE = 2, PACK_NAMES_TILE = 98 };         /* the areas for texts */

/* As RecipePageMemory. */
typedef struct {
    int destructor[3];
    PackPagePlace place;
    PackPage page;
} PackPageMemory;
extern int gOv006_PackPageDestructor[3];
#define PACK_PAGE_MEMORY ((PackPageMemory *)gOv006_PackPageDestructor)

/* ---- The upper screen ---- */

/* The 3D model of the chosen card. */
typedef struct ModelView {
    Script *script;
    int step;
    int frame;                      /* of the step */
    int card;                       /* 0x0c: 0 for none */
    int shownModel;                 /* 0x10: CardMonster.id, or -1 */
    int timer;                      /* no model before frame 15 */
    int isSecondView;               /* 0x18: from another place; the player changes it */
    int viewChanged;
} ModelView;                        /* 0x20 bytes */
extern ModelView gOv006_ModelView;

/* The chosen card as main draws it (CardText_Init and so on): its picture and its text. */
typedef struct CardInfo {
    Script *script;                 /* 0x00: the picture */
    int card;
    int isShown;                    /* 0x08 */
    int isUnknown;                  /* 0x0c: a card that the player does not have */
    int isSecondView;               /* 0x10: beside the 3D model */
    int viewChanged;
    char picturePath[0x20];         /* 0x18 */
} CardInfo;                         /* 0x38 bytes */
extern CardInfo gOv006_CardInfo;

/* The chosen pack: its picture, its name, a text, and how much the player has. */
typedef struct {
    Script *script;                 /* 0x00: the picture */
    TextState text;
    int pack;                       /* 0x38: 0 for all cards */
    int isShown;                    /* 0x3c */
    int hasMoreText;                /* 0x40 */
    char *moreText;                 /* 0x44 */
    int frame;                      /* 0x48 */
    int perMille;                   /* 0x4c */
    int owned;                      /* 0x50 */
    int isAllCards;                 /* 0x54 */
    char picturePath[0x20];         /* 0x58 */
} PackInfo;                         /* 0x78 bytes */
extern PackInfo gOv006_PackInfo;
/* The areas for its texts, by their first tiles; the last one is wide and high as follows. */
enum { INFO_NAME_TILE = 1, INFO_PERCENT_TILE = 97, INFO_TEXT_TILE = 161 };
enum { INFO_TEXT_WIDTH = 19, INFO_TEXT_HEIGHT = 19 };

/* ---- On top of a page ---- */

/* Popup.menu */
enum {
    /* What can be done with a card; these depend on the list and on the page. */
    MENU_MOVE, MENU_TRUNK_CARD, MENU_TRUNK_FUSION_CARD, MENU_MISSING_CARD, MENU_DECK_CARD,
    MENU_SIDE_CARD, MENU_FUSION_CARD, MENU_RELATED_CARD, MENU_RELATED_FUSION_CARD,
    MENU_EXCHANGE_DECK_CARD, MENU_EXCHANGE_SIDE_CARD, MENU_TRUNK_TRADE_CARD, MENU_TRADE_CARD,
    /* Values */
    MENU_SORT, MENU_MARK, MENU_FRAME, MENU_LEVEL, MENU_ATTRIBUTE, MENU_TYPE, MENU_ICON,
    MENU_GENRE,
    /* Where to jump to, for each sort order */
    MENU_JUMP_LETTER, MENU_JUMP_FRAME, MENU_JUMP_POINTS, MENU_JUMP_LEVEL, MENU_JUMP_ATTRIBUTE,
    MENU_JUMP_TYPE, MENU_JUMP_ICON, MENU_JUMP_LIMIT, MENU_JUMP_NEW
};
#define IS_JUMP_MENU(menu) ((u32)((menu) - MENU_JUMP_LETTER) <= MENU_JUMP_NEW - MENU_JUMP_LETTER)
/* The items of the menus about a card. */
enum {
    ITEM_TO_TRUNK, ITEM_TO_DECK, ITEM_TO_SIDE, ITEM_TO_FUSION, ITEM_TO_TRADE, ITEM_RELATED,
    ITEM_MARK_OFF, ITEM_MARK_ON
};
/* The sets of icons for the items. In those of the sort orders and filters each value has one. */
enum {
    ICONS_CARD, ICONS_SORT, ICONS_MARK, ICONS_FRAME, ICONS_LEVEL, ICONS_ATTRIBUTE, ICONS_TYPE,
    ICONS_ICON, ICONS_GENRE, ICONS_LIMIT, NO_ICONS
};
typedef struct {
    short value;                    /* SORT_..., or of a filter */
    short icon;                     /* the item */
} ValueIcon;
extern ValueIcon gOv006_SortIcons[10], gOv006_MarkIcons[3], gOv006_FrameIcons[9];
extern ValueIcon gOv006_LevelIcons[4], gOv006_AttributeIcons[10], gOv006_TypeIcons[22];
extern ValueIcon gOv006_SpellTrapIcons[10], gOv006_GenreIcons[35], gOv006_LimitIcons[4];
/* The items of the menus to jump: a letter in ASCII or Shift-JIS, or the section from 0. -1 is an
 * empty place. */
extern char gOv006_LetterJumpAscii[28];
typedef struct {
    char letters[50][2];            /* five rows of ten Shift-JIS entries */
    char pad64[4];                  /* zero up to the next text */
} LetterJumpKana;                   /* 0x68 bytes */
extern LetterJumpKana gOv006_LetterJumpKana;
extern s8 gOv006_PointsJumpSections[32], gOv006_LevelJumpSections[12], gOv006_NewJumpSections[4];
extern short gOv006_PointsJumpNumbers[30];      /* the points at the start of each; -1 is "?" */

/* Where the text about the chosen item is. */
enum { HELP_ABOVE, HELP_BELOW, HELP_LEFT, HELP_RIGHT };     /* the last two: beside its row */

/* What is in a menu. */
typedef struct {
    short icons;                    /* ICONS_...: the pictures of its items */
    short helpPlace;                /* HELP_... */
    u8 isJump;                      /* another picture for the window */
    u8 unk5;                        /* the same value; nothing reads it */
    u8 columns, rows;
    u8 anchorColumn, anchorRow;     /* the item that is at the place where the menu opens */
    u8 column, row;                 /* the item with the cursor */
    short *items;                   /* 0x0c: the icon of each, or -1 for none; can be 0 */
    short *texts;                   /* 0x10: text numbers; 0 in the menus to jump */
} PopupMenu;                        /* 0x14 bytes */
#define MENUS 30
extern PopupMenu gOv006_PopupsJapanese[MENUS], gOv006_Popups[MENUS];
enum { TOUCH_ITEM = 1 };            /* a: column, b: row */
enum { WINDOW_MAP_COLUMNS = 24, WINDOW_MAP_SIZE = 24 * WINDOW_MAP_COLUMNS * 2 };
#define ITEM_SIZE 20                /* on the screen; the window starts 8 pixels before them */

typedef struct Popup {
    Script *script;                 /* 0x000: the cursor and the icons; 0 while no menu is open */
    TextState text;                 /* 0x004 */
    u16 *windowMap;                 /* 0x038: of the file, WINDOW_MAP_COLUMNS wide */
    int windowTile, windowPalette;  /* 0x03c */
    int textTile, textPalette;      /* 0x044 */
    int list;                       /* 0x04c: LIST_... */
    int copies;                     /* 0x050: it shows each copy */
    int card;                       /* 0x054: these four are for the menus about a card */
    int withMark;                   /* 0x058: one more item, or two with the related cards */
    int hasRelated;
    int mark;                       /* 0x060: the player's own, on or off */
    u32 disabled[2];                /* 0x064: a bit for each item */
    int choice;                     /* 0x06c: the item, or -1 */
    int from;                       /* 0x070: LIST_...; only in the menus of LIST_RELATED */
    int menu;                       /* 0x074: MENU_... */
    int columns, rows;              /* 0x078 */
    int column, row;                /* 0x080: the cursor */
    int x, y;                       /* 0x088: the first item */
    int textX, textY;               /* 0x090: the layer with the texts, from there */
    int shiftX, shiftY;             /* 0x098: more of it, so that it covers the whole width */
    int oldColumn, oldRow;          /* 0x0a0 */
    int redrawHelp;                 /* 0x0a8 */
    short starts[MAX_SECTIONS];     /* 0x0ac: where to jump: the first card, or -1 */
    Touched touched;                /* 0x114: where the pen came down */
} Popup;                            /* 0x120 bytes */
extern Popup gOv006_Popup;

/* Dialog.number */
enum {
    DIALOG_THREE_COPIES, DIALOG_OVER_LIMIT, DIALOG_DECK_TOO_SMALL, DIALOG_DECK_FULL,
    DIALOG_SIDE_FULL, DIALOG_FUSION_FULL, DIALOG_OVERWRITE_RECIPE, DIALOG_SAVE_RECIPE,
    DIALOG_CANNOT_SAVE_RECIPE, DIALOG_READ_RECIPE, DIALOG_DELETE_RECIPE, DIALOG_SEND_RECIPE,
    DIALOG_CHOOSE_PLACE, DIALOG_LEAVE_UNSAVED, DIALOG_EMPTY_DECK, DIALOG_RESET_DECK,
    DIALOG_FIT_LIMITS, DIALOG_LIMITS_FIT, DIALOG_FINISH_SIDE, DIALOG_SIDE_DIFFERS,
    DIALOG_TIME_UP, DIALOG_FINISH_TRADE, DIALOG_TRADE_FULL, DIALOG_FINISH_DECK, DIALOG_SAVE_GAME,
    DIALOG_SAVING, DIALOG_SAVED, DIALOG_SAVE_FAILED, DIALOG_SAVE_AGAIN
};
/* What a dialog has. */
enum { DIALOG_NO_BUTTONS, DIALOG_YES_NO, DIALOG_OK };
enum { DIALOG_ONLY_TEXT, DIALOG_WITH_CARD, DIALOG_WITH_RECIPE };
typedef struct {
    short buttons;                  /* DIALOG_YES_NO, ... */
    short argument;                 /* DIALOG_WITH_CARD, ...: what "%s" in the text is */
    short frames;                   /* it closes after that time; 0: never */
    u8 width, height;               /* tiles */
    short x, y, textWidth, textHeight;      /* 0x08: of the text, in pixels */
    short text, secondText;         /* 0x10: text numbers; 0 for none */
} DialogLayout;                     /* 0x14 bytes */
#define DIALOGS 29
extern DialogLayout gOv006_DialogsJapanese[DIALOGS], gOv006_Dialogs[DIALOGS];
#define DIALOG_BUTTON_STEP 64       /* from one to the next */

typedef struct {
    int kind;                       /* TOUCH_NONE or TOUCH_BUTTON */
    int button;
} DialogTouch;

typedef struct {
    Script *script;                 /* 0x00: the buttons; 0 while no dialog is open */
    TextState text;                 /* 0x04 */
    int windowTile, windowPalette;  /* 0x38 */
    int textTile, textPalette;      /* 0x40 */
    int answer;                     /* 0x48: the button from 0, or -1 for B and for time up */
    int number;                     /* 0x4c: DIALOG_... */
    int argument;                   /* 0x50: a card, or the address of a recipe */
    int frame;                      /* 0x54 */
    int width, height;              /* 0x58: tiles */
    int columns, rows;              /* 0x60: of buttons */
    int column, row;                /* 0x68: the cursor */
    int oldColumn, oldRow;          /* 0x70 */
    int x, y;                       /* 0x78 */
    DialogTouch touched;            /* 0x80: where the pen came down */
    int pressed;                    /* 0x88: the button below the pen, or -1 */
} Dialog;                           /* 0x8c bytes */
extern Dialog gOv006_Dialog;

/* The card that hangs on the pen. */
typedef struct Drag {
    int list;                       /* 0x00: where it comes from; nothing reads these two */
    int pictures;
    int active;                     /* 0x08 */
    int redraw;
    int x, y;                       /* 0x10: where it began */
    int column, row;                /* 0x18: in the list; nothing reads them */
    int card;                       /* 0x20 */
    int penX, penY;                 /* 0x24: the pen at that time */
} Drag;                             /* 0x2c bytes */
extern Drag gOv006_Drag;

/* Pictures of 8 x 8 pixels that are drawn between the texts, with the colour 15 replaced by
 * another one. */
enum { GLYPHS_LARGE, GLYPHS_MEDIUM, GLYPHS_SMALL, GLYPHS_LIMIT, GLYPHS_POPUP, GLYPH_SETS };
typedef struct Glyphs {
    void *files[GLYPH_SETS];        /* 0x00 */
    TextState text;                 /* 0x14: the area to draw to; only its width counts */
    char *tiles;                    /* 0x48: of that area */
    int colour;                     /* 0x4c */
} Glyphs;                           /* 0x50 bytes */
extern Glyphs gOv006_Glyphs;

/* The sets of glyphs. The first three have the same: the digits, the numbers 10, 11 and 12 in one
 * glyph each, and three signs. GLYPHS_POPUP is the frame of the texts in a menu. */
enum { GLYPH_QUESTION_MARK = 13, GLYPH_SLASH, GLYPH_DASH };
enum { GLYPH_NEW = 3 };             /* GLYPHS_LIMIT: the limits 0, 1 and 2, and "!" */

extern int Ov006_InitListPage(ListPage *page, int mode, int timed);
extern int Ov006_FinishListPage(ListPage *page);
extern int Ov006_UpdateListPage(ListPage *page);
extern int Ov006_DrawListPage(ListPage *page);
extern int Ov006_OpenListPage(ListPage *page);
extern int Ov006_UpdateListInput(ListPage *page);
extern int Ov006_PressListButton(ListPage *page);
extern int Ov006_UpdateListBackground(ListPage *page);
extern int Ov006_UpdateListCursors(ListPage *page);
extern int Ov006_UpdateListCards(ListPage *page);
extern int Ov006_UpdateListButtons(ListPage *page, int buttons, int lists, int scrollBar, int rows);
extern int Ov006_UpdateTimeAndDifference(ListPage *page, int showTime, int showDifference);
extern int Ov006_UpdateListIcons(ListPage *page, int icons, int copies);
extern int Ov006_GetSelectedIndex(ListPage *page, int list);
extern int Ov006_SelectIndex(ListPage *page, int list, int index);
extern int Ov006_BringRowIntoView(ListPage *page, int list);
extern int Ov006_LimitMenuPosition(ListPage *page);
extern int Ov006_OpenListMenu(ListPage *page);
extern int Ov006_ToggleListView(ListPage *page);
extern int Ov006_RunListRequest(ListPage *page);
extern int Ov006_MoveSelectedCard(ListPage *page, int to, int from);
extern int Ov006_AskToFinishDeck(ListPage *page);
extern int Ov006_AskToFinishSideExchange(ListPage *page);
extern int Ov006_AskToFinishTradeList(ListPage *page);
extern int Ov006_UpdateListView(ListPage *page);
extern int Ov006_SetUpListScrollBar(ListPage *page);
extern int Ov006_UpdateHasFilter(ListPage *page);
extern int Ov006_GetSecondsLeft(ListPage *page);
extern int Ov006_GetFramesLeft(ListPage *page);
extern int Ov006_FindTouchedInList(ListPage *page, int x, int y, int copies, int listArea,
    Touched *touched);
extern int Ov006_ShowListText(ListPage *page, int show);
extern int Ov006_InitListText(ListPage *page);
extern int Ov006_DrawListDeckName(ListPage *page);
extern int Ov006_DrawSideDifference(ListPage *page);
extern int Ov006_DrawTradeCount(ListPage *page);
extern int Ov006_DrawLimitName(ListPage *page);
extern int Ov006_DrawListPackName(ListPage *page);
extern int Ov006_DrawCardPack(ListPage *page);
extern int Ov006_DrawListRows(ListPage *page);
extern int Ov006_DrawKindCounts(ListPage *page);
extern int Ov006_DrawListCounts(ListPage *page);
extern int Ov006_LoadListIcons(ListPage *page);
extern int Ov006_LoadAttributeIcon(ListPage *page, int attribute, int row);
extern int Ov006_LoadTypeIcon(ListPage *page, int type, int row);
extern int Ov006_LoadSpellTrapIcon(ListPage *page, int icon, int row);
extern int Ov006_InitRecipePage(RecipePage *page, int startOnList);
extern int Ov006_FinishRecipePage(RecipePage *page);
extern int Ov006_UpdateRecipePage(RecipePage *page);
extern int Ov006_DrawRecipePage(RecipePage *page);
extern int Ov006_OpenRecipeMenu(RecipePage *page);
extern int Ov006_UpdateRecipeMenu(RecipePage *page);
extern int Ov006_PressRecipeMenuButton(RecipePage *page);
extern int Ov006_OpenRecipeList(RecipePage *page);
extern int Ov006_UpdateRecipeList(RecipePage *page);
extern int Ov006_ChooseRecipe(RecipePage *page);
extern int Ov006_UpdateRecipeBackground(RecipePage *page);
extern int Ov006_UpdateRecipeMenuCursor(RecipePage *page);
extern int Ov006_UpdateRecipeMenuButtons(RecipePage *page);
extern int Ov006_UpdateSignalStrength(RecipePage *page);
extern int Ov006_UpdateRecipeCursor(RecipePage *page);
extern int Ov006_UpdateRecipeButtons(RecipePage *page, int buttons, int tabs, int scrollBar);
extern int Ov006_UpdateRecipePercents(RecipePage *page);
extern int Ov006_UpdateRecipeCards(RecipePage *page, int load);
extern int Ov006_BringRecipeIntoView(RecipePage *page);
extern int Ov006_RunRecipeRequest(RecipePage *page);
extern int Ov006_SetUpRecipeScrollBar(RecipePage *page);
extern int Ov006_FindTouchedInRecipeMenu(RecipePage *page, int x, int y, Touched *touched);
extern int Ov006_FindTouchedInRecipeList(RecipePage *page, int x, int y, Touched *touched);
extern int Ov006_ShowRecipeText(RecipePage *page, int show);
extern int Ov006_InitRecipeMenuText(RecipePage *page);
extern int Ov006_DrawRecipeMenuTitle(RecipePage *page);
extern int Ov006_DrawRecipeMenuDeckName(RecipePage *page);
extern int Ov006_DrawRecipeMenuHelp(RecipePage *page);
extern int Ov006_InitRecipeListText(RecipePage *page);
extern int Ov006_DrawRecipeListTitle(RecipePage *page);
extern int Ov006_DrawRecipeNames(RecipePage *page);
extern int Ov006_DrawRecipeSource(RecipePage *page);
extern int Ov006_DrawRecipeTabNames(RecipePage *page);
extern int Ov006_InitPackPage(PackPage *page, int keepPlace);
extern int Ov006_FinishPackPage(PackPage *page);
extern int Ov006_UpdatePackPage(PackPage *page);
extern int Ov006_DrawPackPage(PackPage *page);
extern int Ov006_OpenPackPage(PackPage *page);
extern int Ov006_UpdatePackInput(PackPage *page);
extern int Ov006_ChoosePack(PackPage *page);
extern int Ov006_CountPackCards(PackPage *page);
extern int Ov006_UpdatePackBackground(PackPage *page);
extern int Ov006_LoadPackBackground(PackPage *page);
extern int Ov006_ShowPackBackground(PackPage *page, int show);
extern int Ov006_UpdatePackCursor(PackPage *page);
extern int Ov006_UpdatePackButtons(PackPage *page);
extern int Ov006_UpdatePackPercents(PackPage *page);
extern int Ov006_BringPackIntoView(PackPage *page);
extern int Ov006_SetUpPackScrollBar(PackPage *page);
extern int Ov006_FindTouchedInPackPage(PackPage *page, int x, int y, Touched *touched);
extern int Ov006_ShowPackText(PackPage *page, int show);
extern int Ov006_InitPackText(PackPage *page);
extern int Ov006_DrawPackPageTitle(PackPage *page);
extern int Ov006_DrawPackNames(PackPage *page);

extern int Ov006_InitModelView(ModelView *view);
extern int Ov006_FinishModelView(ModelView *view);
extern int Ov006_UpdateModelView(ModelView *view);
extern int Ov006_DrawModelView(ModelView *view);
extern int Ov006_SetModelCard(ModelView *view, int card);
extern int Ov006_SetModelSecondView(ModelView *view, int second);
extern int Ov006_IsModelSecondView(ModelView *view);
extern int Ov006_OpenModelView(ModelView *view);
extern int Ov006_UpdateModelScript(ModelView *view);
extern int Ov006_LoadModelBackground(ModelView *view);
extern int Ov006_ShowModelBackground(ModelView *view, int show);
extern int Ov006_UpdateModel(ModelView *view);
extern CardMonster *Ov006_FindCardModel(ModelView *view, int card);

extern int Ov006_InitCardInfo(CardInfo *info);
extern int Ov006_FinishCardInfo(CardInfo *info);
extern int Ov006_UpdateCardInfo(CardInfo *info);
extern int Ov006_DrawCardInfo(CardInfo *info);
extern int Ov006_ShowCardInfo(CardInfo *info, int show);
extern int Ov006_IsCardInfoShown(CardInfo *info);
extern int Ov006_SetInfoCard(CardInfo *info, int card, int again);
extern int Ov006_SetInfoUnknown(CardInfo *info, int unknown);
extern int Ov006_SetInfoSecondView(CardInfo *info, int second);
extern int Ov006_IsInfoSecondView(CardInfo *info);
extern int Ov006_HasMoreCardText(CardInfo *info);
extern int Ov006_TurnCardTextPage(CardInfo *info);

extern int Ov006_InitPackInfo(PackInfo *info);
extern int Ov006_FinishPackInfo(PackInfo *info);
extern int Ov006_UpdatePackInfo(PackInfo *info);
extern int Ov006_DrawPackInfo(PackInfo *info);

extern int Ov006_ShowPackInfo(PackInfo *info, int show);
extern int Ov006_SetInfoPack(PackInfo *info, int pack, int again);
extern int Ov006_HasMorePackText(PackInfo *info);
extern int Ov006_TurnPackTextPage(PackInfo *info);
extern int Ov006_SetInfoPercent(PackInfo *info, int perMille);
extern int Ov006_SetInfoOwned(PackInfo *info, int owned);
extern int Ov006_SetInfoAllCards(PackInfo *info, int isAllCards);
extern int Ov006_ShowPackInfoText(PackInfo *info, int show);
extern int Ov006_InitPackInfoText(PackInfo *info);
extern int Ov006_DrawInfoPackName(PackInfo *info);
extern int Ov006_DrawInfoPackText(PackInfo *info, int nextPage);
extern int Ov006_DrawInfoPercent(PackInfo *info);
extern int Ov006_LoadNextPageSign(PackInfo *info);

extern int Ov006_InitPopup(Popup *popup);
extern int Ov006_FinishPopup(Popup *popup);
extern int Ov006_UpdatePopup(Popup *popup);
extern int Ov006_OpenPopup(Popup *popup, int number, int item, int x, int y);
extern int Ov006_ClosePopup(Popup *popup);
extern int Ov006_SelectPopupItem(Popup *popup, int item);
extern int Ov006_GetValueOfIcon(Popup *popup, int icons, int icon);
extern int Ov006_GetIconOfValue(Popup *popup, int icons, int value);
extern int Ov006_SetPopupWindowTiles(Popup *popup, int tile, int palette);
extern int Ov006_SetPopupTextTiles(Popup *popup, int tile, int palette);
extern int Ov006_SetPopupList(Popup *popup, int list, int copies);
extern int Ov006_SetPopupCard(Popup *popup, int card, int withMark, int hasRelated, int mark);
extern int Ov006_PlacePopup(Popup *popup, int x, int y);
extern int Ov006_ShowPopupWindow(Popup *popup, int show);
extern int Ov006_ShowPopupText(Popup *popup, int show);
extern int Ov006_InitPopupWindow(Popup *popup);
extern int Ov006_DrawPopupSections(Popup *popup);
extern int Ov006_DrawPopupWindow(Popup *popup);
extern int Ov006_LoadPopupWindow(Popup *popup);
extern int Ov006_UpdatePopupCursor(Popup *popup);
extern int Ov006_UpdatePopupItems(Popup *popup);
extern int Ov006_DrawPopupHelp(Popup *popup);
extern void Ov006_FindTouchedPopupItem(Popup *popup, int x, int y, Touched *touched);
extern int Ov006_GetPopupItem(Popup *popup, int column, int row);
extern int Ov006_GetPopupChoice(Popup *popup, int column, int row);

static inline Bool IsPopupOpen(Popup *popup) {
    return popup->script != 0;
}

static inline Bool IsDialogOpen(Dialog *dialog) {
    return dialog->script != 0;
}

extern int Ov006_InitDialog(Dialog *dialog);
extern int Ov006_FinishDialog(Dialog *dialog);
extern int Ov006_UpdateDialog(Dialog *dialog);
extern int Ov006_OpenDialog(Dialog *dialog, int number, int argument);
extern int Ov006_CloseDialog(Dialog *dialog);
extern int Ov006_SetDialogWindowTiles(Dialog *dialog, int tile, int palette);
extern int Ov006_SetDialogTextTiles(Dialog *dialog, int tile, int palette);
extern int Ov006_ShowDialogWindow(Dialog *dialog, int show);
extern int Ov006_ShowDialogText(Dialog *dialog, int show);
extern int Ov006_InitDialogWindow(Dialog *dialog);
extern int Ov006_InitDialogText(Dialog *dialog);
extern int Ov006_DrawDialogWindow(Dialog *dialog);
extern int Ov006_LoadDialogWindow(Dialog *dialog);
extern int Ov006_DrawDialogTexts(Dialog *dialog);
extern int Ov006_UpdateDialogButtons(Dialog *dialog);
extern void Ov006_FindTouchedDialogButton(Dialog *dialog, int x, int y, DialogTouch *touched);

extern int Ov006_InitDrag(Drag *drag);
extern int Ov006_FinishDrag(Drag *drag);
extern int Ov006_UpdateDrag(Drag *drag);
extern int Ov006_StartDrag(Drag *drag, int x, int y, int column, int row, int card);
extern int Ov006_StopDrag(Drag *drag);
extern int Ov006_SetDragSource(Drag *drag, int list, int pictures);
extern int Ov006_ShowDrag(Drag *drag, int show);
extern int Ov006_InitDragLayer(Drag *drag);
extern int Ov006_DrawDraggedCard(Drag *drag);

extern int Ov006_LoadGlyphs(Glyphs *glyphs);
extern int Ov006_FreeGlyphs(Glyphs *glyphs);
extern int Ov006_SetGlyphTarget(Glyphs *glyphs, TextState *text, char *tiles);
extern int Ov006_SetGlyphColour(Glyphs *glyphs, int colour);
extern int Ov006_DrawGlyph(Glyphs *glyphs, int set, int glyph, int x, int y);

#define KEY_CROSS (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)

/* More sound effects, named after the archives in sound_data.sdat. */
enum {
    SOUND_CARD_OPEN = 0x35, SOUND_DECIDE2 = 0x46, SOUND_TAB = 0x56, SOUND_CARD_CATCH = 0x83,
    SOUND_CARD_DIVIDE, SOUND_RECIPE_DELETE, SOUND_TIME_HURRY = 0x8e, SOUND_CANCEL = 0x91
};

/* ---- Main, without a name so far ---- */

/* The view of a card, with its text, on two layers of the main engine. */
extern void CardText_Init(int background, int foreground);      /* sets it up */
extern void CardText_SetVisible(int active);
extern void CardText_SetView(int mode);            /* 0 for all; 1 and 2 leave some of it out */
extern void CardText_SetCard(int id);
extern int CardText_HasMore(void);                 /* is there more text? */
extern void CardText_TurnPage(void);                /* turns the page */
extern int CardText_Update(void);                 /* updates */
extern int CardText_Draw(void);                 /* draws */

extern char *PackText_GetText(int index);           /* the text about a pack */
extern int Pack_ListCards(int pack, int *out, int capacity);    /* its cards, with a 0 at the end */
extern int Card_IsToken(int id);             /* it is a token */
extern u32 Card_GetId(int index);            /* the card number of an index, from 1 */
extern u16 Card_GetIndex(int id);             /* and back */
extern char *Card_GetName(int id);           /* the name */
extern u16 Card_GetSortOrder(int id);             /* its place when all cards are sorted by name */
extern int Card_GetFrame(int id);             /* FRAME_... */
extern u32 Card_GetLevel(int id);             /* the level */
extern unsigned int Card_GetAttribute(int id);    /* bits 7 to 4 of the second word */
extern u32 Card_GetType(int id);             /* card type, including Spell (0x16) and Trap (0x17) */
extern u32 Card_GetIcon(int id);             /* the icon of a spell or trap; 0 for none */
extern int Card_GetAttackOrUnknown(int id);             /* attack points; 0xffff is "?" */
extern int Card_GetDefenceOrUnknown(int id);             /* defence points */
extern int Card_GetDeckLimit(int id);             /* how many copies a deck may have: 0 to 3 */
extern u32 Card_GetPack(int id);             /* the pack it comes from */
extern int Card_WasObtained(int id);             /* not 0: the player has obtained it */
extern u8 Card_GetOwnedCount(int id);              /* how many copies the player has */
extern int Card_IsNew(int id);             /* not 0: it is new */
extern int Card_HasListMark(int card);             /* the player's own mark, "Change to ON/OFF" */
extern void Card_SetListMark(int card, int enabled);  /* sets it */
extern int Card_HasDuelUseMark(int card);             /* the player has used it; not certain */
extern int Card_HasPackMark(int card);             /* flag 5 of a card; not clear */
extern int Save_TestPackFlag(u32 pack);            /* a flag of a pack, from 0; not clear */
extern int Card_IsMonster(int id);             /* it is a monster */
extern int Card_GetAttack(int id), Card_GetDefence(int id);    /* attack, defence; 0 for "?" */
extern char *PackText_GetName(int index);           /* the name of a pack */
extern int Link_GetKind(void);                 /* the kind of link: 1 or 2, 0 for none */
extern int Link_IsConnected(void);                 /* the link still works */
extern int Link_GetSignalStrength(void);                 /* how strong the signal is */
extern int LoadQueue_Reset(void);                 /* frees files that the scripts have loaded */
extern int Card_HasSameName(int first, int second);  /* do they count as the same in a deck? */
extern void Card_LoadLinks(void);                /* prepares the lists of related cards */
/* Writes the cards that belong together with one, and returns how many; list can be 0. */
extern int Card_ListLinked(int cardId, u16 *out);
extern u32 Save_IsGameCleared(void);                 /* not 0: one forbidden card is allowed */
extern int Recipe_IsAvailable(int group, int index);             /* is there a recipe? */
struct NamedDeck;
extern int Recipe_Load(int group, int index, struct NamedDeck *recipe);           /* reads one */
extern int Recipe_Save(int group, int slot, const struct NamedDeck *recipe);     /* saves one */
extern int Recipe_Delete(int group, int slot);             /* deletes one */
extern int Deck_GetOwnedPercent(const int *deck); /* how many percent of a deck the player has */
struct NamedDeck;
extern void Duel_GetDeck(int player, struct NamedDeck *destination); /* gets one of the decks for a duel */
struct NamedDeck;
extern void Duel_SetDeck(int player, const struct NamedDeck *source);    /* puts it back */
extern int Deck_Load(int *deck, const char *path);     /* a deck from a ydc file */
/* A search in a sorted list: the index, or count when nothing is equal. */
extern int Array_FindSorted(const void *key, const void *base, u16 count, int size,
    int (*compare)(const void *, const void *));
extern void Runtime_SortArray(void *base, u32 count, u32 size,
    int (*compare)(const void *, const void *));            /* sorts */
/* Takes equal neighbours out of a sorted list and returns how many are left. */
extern int Array_RemoveDuplicates(void *base, u16 count, int size,
    int (*compare)(const void *, const void *));
/* Draws text in the colour set by Text_SetOwnColours. */
extern void Text_DrawOwn(TextState *text, char *string, char *tiles, int x, int y, int size);
/* Looks for a string in another one; the index, or -1. */
extern int String_Find(const char *text, const char *pattern);
struct GraphicsFile;
extern void *GraphicsFile_GetMap(struct GraphicsFile *file);          /* the map in the file of a background */
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);         /* its tiles */
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);         /* the tiles of a sprite file */
struct GraphicsFile;
extern unsigned short *GraphicsFile_GetPalette(struct GraphicsFile *file);          /* the colours of either */
extern void *Card_LoadSmallPicture(int id);           /* loads its small picture; 0: the colours */
extern int Runtime_GetStringLength(const char *string);   /* the length */
extern void func_02094688(const void *from, void *to, u32 size);        /* copies bytes */
/* For Japanese text the overlay sets the advance with Text_SetSpacing. For other languages
 * it uses 5 here, 4 for wide text and -1 to reset. */
extern void Text_SetSpaceWidth(TextState *text, int width);
/* width using Text_SetSpacing */
extern int Text_GetWidthWithAdvance(char *string, int size, int advance);
/* width using Text_SetSpaceWidth */
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);

extern int gDepthBufferW, gManualSort;        /* the buffer mode and the order of the 3D engine */
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define OBJECT_SPRITE 5                         /* of the script player */
extern void Object3d_Update(void);                /* 3D objects: one frame */
extern void Object3d_Draw(void);                /* draws them */
extern void Object3d_Init(int count);           /* makes room for them */
extern void Object3d_Finish(void);                /* frees it */
extern int TextureVram_Init(u16 textureBanks, u16 paletteBanks, u32 compressedEnd,
        u32 compressedStart, u32 paletteStart);
extern void Text_LoadFonts(int mask);           /* loads fonts, one bit for each */
extern void Text_LoadSingleByteFonts(int mask); /* only the first of the two files of each */
extern void Text_LoadFontsTo(int mask, char *dst, int unused);   /* loads fonts to a given place */
/* The next scene, with the overlays that it needs, and the next one with these overlays. */
extern void Overlay_Request(int first, int second, SceneStep start);
extern void Scene_SetFunction(SceneStep scene);

/* The memory for the fonts, of all scenes. */
#define FONT_MEMORY_SIZE 0x80000
extern char gOv006_FontMemory[FONT_MEMORY_SIZE];

#endif /* GAME_OV006_CORE_H_ */
