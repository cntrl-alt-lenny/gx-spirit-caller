/* game/ov006_tables.h: the tables of overlay 6 that have a file of their own: where things are on
 * the pages, and with which pictures. */
#ifndef GAME_OV006_TABLES_H_
#define GAME_OV006_TABLES_H_

#include "ov006_core.h"

/* ---- The list page, one table for each mode or for some of them ---- */

/* By BUTTON_...; those that a mode does not have are zero. */
extern ButtonSprite gOv006_ButtonsDeckEdit[LIST_BUTTONS], gOv006_ButtonsRelated[LIST_BUTTONS];
extern ButtonSprite gOv006_ButtonsSideExchange[LIST_BUTTONS], gOv006_ButtonsTradeList[LIST_BUTTONS];
extern ButtonSprite gOv006_ButtonsRecipe[LIST_BUTTONS], gOv006_ButtonsLimitList[LIST_BUTTONS];
extern ButtonSprite gOv006_ButtonsCardList[LIST_BUTTONS];
extern ButtonSprite gOv006_TimeSprites[7];  /* four for the time, a sign and two digits */

extern TouchArea gOv006_TouchAreasDeckEdit[26], gOv006_TouchAreasRelated[9];
extern TouchArea gOv006_TouchAreasSideExchange[7], gOv006_TouchAreasTradeList[15];
extern TouchArea gOv006_TouchAreasLimitList[9], gOv006_TouchAreasCardList[7];
extern TouchArea gOv006_TouchAreasRecipe[8];

/* The small cards below the lists: where those of each list begin. */
extern ScreenPoint gOv006_CopyMarksDeckEdit[LISTS], gOv006_CopyMarksSideExchange[LISTS];
extern ScreenPoint gOv006_CopyMarksTradeList[LISTS], gOv006_CopyMarksRecipe[LISTS];
/* How many cards each list has. */
extern ScreenPoint gOv006_ListCountsDeckEdit[LISTS], gOv006_ListCountsSideExchange[LISTS];
extern ScreenPoint gOv006_ListCountsTradeList[LISTS], gOv006_ListCountsRecipe[LISTS];
/* How many cards of each KIND_... it has, and for which kinds there is only a dash. */
extern ScreenPoint gOv006_KindCounts[KINDS];
extern short gOv006_KindCountsHidden[LISTS][KINDS];

/* An icon on a button. */
typedef struct {
    short x, y;
    short priority, order;
    int button;                     /* -1 for the small cards */
} CardListIcon;                     /* 0xc bytes */
enum {                              /* which sprite of the table */
    LIST_ICON_SORT,                 /* then one for each filter */
    LIST_ICON_FIRST_SHADOW = 8,     /* of the same icons */
    LIST_ICON_FIRST_COPY = 16,      /* the small cards */
    LIST_ICONS = 25
};
extern CardListIcon gOv006_ListIconsDeckEdit[LIST_ICONS], gOv006_ListIconsTradeList[LIST_ICONS];
extern CardListIcon gOv006_ListIconsOther[LIST_ICONS];
extern int gOv006_FramePictures[10];        /* the small card for each FRAME_... */

/* Where the menu of a button opens. */
typedef struct {
    short x, y;
    int menu;
    int button;
} PopupPlace;                       /* 0xc bytes */
enum { MENU_PLACES = 9, MENU_PLACES_OTHER = 2 };
extern PopupPlace gOv006_PopupPlacesDeckEdit[MENU_PLACES];
extern PopupPlace gOv006_PopupPlacesTradeList[MENU_PLACES];
extern PopupPlace gOv006_PopupPlacesOther[MENU_PLACES_OTHER];

/* The file names of the icons, from attribute, type and icon 1. */
extern const char *const gOv006_AttributeIconNames[], *const gOv006_TypeIconNames[];
extern const char *const gOv006_SpellTrapIconNames[];
extern char gOv006_IconGod[];         /* an attribute and a type */

/* ---- The scroll bars ---- */

extern const ScrollBarAreas gOv006_ListScrollBarAreas, gOv006_RelatedScrollBarAreas;
extern const ScrollBarAreas gOv006_RecipeScrollBarAreas, gOv006_PackScrollBarAreas;

/* ---- The other pages and the upper screen ---- */

extern short gOv006_RecipeMenuTexts[DECK_MENU_BUTTONS];
extern short gOv006_RecipeMenuPalettes[DECK_MENU_BUTTONS];
extern TouchArea gOv006_RecipeMenuTouchAreas[DECK_MENU_BUTTONS];
extern TouchArea gOv006_RecipeListTouchAreas[2], gOv006_RecipeTabTouchAreas[RECIPE_KINDS];
extern MenuButton gOv006_RecipeListButtons[RECIPE_BUTTONS];
extern TouchArea gOv006_PackPageTouchAreas[3];
extern MenuButton gOv006_PackPageButtons[PACK_BUTTONS];

/* The colours of the texts. */
extern const u16 gOv006_MenuTitlePalette[16], gOv006_MenuHelpPalette[16];
extern const u16 gOv006_RecipeTitlePalette[16], gOv006_RecipeNamesPalette[16];
extern const u16 gOv006_RecipeLightPalette[16], gOv006_RecipeTabPalette[16];
extern const u16 gOv006_RecipeSecondTabPalette[16];
extern const u16 gOv006_PackTitlePalette[16], gOv006_PackNamesPalette[16];

typedef struct {
    int frames[20];                 /* -1: nothing */
} PageSignFrames;
extern const PageSignFrames gOv006_PageSignFrames;

/* ---- Menus, dialogs and glyphs ---- */

/* The items of the menus: ITEM_... or icons, and texts. */
extern short gOv006_MoveItems[3], gOv006_MoveTexts[3];
extern short gOv006_TrunkCardItems[2], gOv006_TrunkCardTexts[2];
extern short gOv006_TrunkFusionCardItems[1], gOv006_TrunkFusionCardTexts[1];
extern short gOv006_MissingCardItems[1], gOv006_MissingCardTexts[1];
extern short gOv006_DeckCardItems[2], gOv006_DeckCardTexts[2];
extern short gOv006_SideCardItems[2], gOv006_SideCardTexts[2];
extern short gOv006_FusionCardItems[1], gOv006_FusionCardTexts[1];
extern short gOv006_RelatedCardItems[9], gOv006_RelatedCardTexts[9];
extern short gOv006_RelatedFusionCardItems[4], gOv006_RelatedFusionCardTexts[4];
extern short gOv006_ExchangeDeckCardItems[1], gOv006_ExchangeDeckCardTexts[1];
extern short gOv006_ExchangeSideCardItems[1], gOv006_ExchangeSideCardTexts[1];
extern short gOv006_TrunkTradeCardItems[1], gOv006_TrunkTradeCardTexts[1];
extern short gOv006_TradeCardItems[1], gOv006_TradeCardTexts[1];
extern short gOv006_SortItems[10], gOv006_SortTexts[10];
extern short gOv006_MarkItems[3], gOv006_MarkTexts[3];
extern short gOv006_FrameItems[10], gOv006_FrameTexts[10];
extern short gOv006_LevelItems[4], gOv006_LevelTexts[4];
extern short gOv006_AttributeItems[7], gOv006_AttributeTexts[7];
extern short gOv006_TypeItems[21], gOv006_TypeTexts[21];
extern short gOv006_SpellTrapItems[12], gOv006_SpellTrapTexts[12];
extern short gOv006_GenreItems[35], gOv006_GenreTexts[35];
extern short gOv006_FrameJumpItems[6], gOv006_LevelJumpItems[12], gOv006_AttributeJumpItems[6];
extern short gOv006_TypeJumpItems[21], gOv006_SpellTrapJumpItems[9], gOv006_LimitJumpItems[4];
extern short gOv006_NewJumpItems[2];

extern short gOv006_DialogOkText[1], gOv006_DialogYesNoTexts[2];

extern char gOv006_PathGlyphsLarge[], gOv006_PathGlyphsMedium[], gOv006_PathGlyphsSmall[];
extern char gOv006_PathGlyphsLimit[], gOv006_PathGlyphsFrame[];
extern const char *gOv006_GlyphPaths[GLYPH_SETS];

/* The two characters behind 100 percent. */
extern char gOv006_StarText[4], gOv006_ExclamationText[];

#endif /* GAME_OV006_TABLES_H_ */
