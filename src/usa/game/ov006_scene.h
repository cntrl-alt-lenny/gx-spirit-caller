/* game/ov006_scene.h: what the eight scenes of overlay 6 do in the same way. Each has its own
 * copies in the ROM, so these are inline. */
#ifndef GAME_OV006_SCENE_H_
#define GAME_OV006_SCENE_H_

#include "../game/scene.h"
#include "../game/card_files.h"
#include "ov006_core.h"

/* The state of a scene starts like this; some have more. */
typedef struct {
    int step;
    int unk4;                       /* 0 at the start of each step */
    int uses3d;                     /* the 3D engine has the upper screen */
    int option;                     /* see the scene */
} CardScene;

/* The same for a scene that has no option. */
typedef struct {
    int step;
    int unk4;
    int uses3d;
} PlainCardScene;                   /* 0xc bytes */

/* scene.option: the recipes start with their list, not with their menu. */
typedef struct {
    CardScene scene;
    int use;                        /* 0x10: USE_... */
    int recipeKind;                 /* RECIPE_..., or -1 when the link was lost */
    int recipeNumber;
} RecipeView;                       /* 0x1c bytes */
extern RecipeView gOv006_RecipeView;

/* scene.option: returning from the card page restores the pack position. */
typedef struct {
    CardScene scene;
    int pack;                       /* 0 for all cards */
} CardList;                         /* 0x14 bytes */
extern CardList gOv006_CardList;

/* The fonts: one bit for each. FONT_IN_MEMORY goes to gOv006_FontMemory. */
enum { FONT_IN_MEMORY = 0x4, FONTS = 0xa0, FONTS_NOT_JAPANESE = 0xa2 };
#define MUSIC 0x24                  /* that of all these scenes */

/* Ov004_RunWirelessScene  the scene of the wireless link */

/* The texts of the game, which each scene loads for itself (CardData_SetWork). */
#define TEXTS_WORDS 15
extern CardFiles gOv006_DeckEditTexts, gOv006_SideExchangeTexts;
extern CardFiles gOv006_TradeListTexts, gOv006_DeckTuneTexts;
extern CardFiles gOv006_RecipeViewTexts, gOv006_LimitListTexts;
extern CardFiles gOv006_CardListTexts, gOv006_ClearSaveTexts;

/* Clears the video memory and sets both screens up. */
static inline void InitScreens(int use3d) {
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();

    if (use3d) {
        GX_SetBankForBG(VRAM_F | VRAM_G);
        GX_SetBankForTex(VRAM_A | VRAM_B);
        GX_SetBankForTexPltt(VRAM_E);
        GX_SetBankForSubBG(VRAM_C);
        GX_SetBankForSubOBJ(VRAM_D);
        GX_SetBankForSubBGExtPltt(VRAM_H);
        GX_SetBankForSubOBJExtPltt(VRAM_I);
        GX_SetGraphicsMode(1, 0, 1);
        GXS_SetGraphicsMode(0);
    } else {
        GX_SetBankForBG(VRAM_A);
        GX_SetBankForOBJ(VRAM_B);
        GX_SetBankForBGExtPltt(VRAM_F);
        GX_SetBankForOBJExtPltt(VRAM_G);
        GX_SetBankForSubBG(VRAM_C);
        GX_SetBankForSubOBJ(VRAM_D);
        GX_SetBankForSubBGExtPltt(VRAM_H);
        GX_SetBankForSubOBJExtPltt(VRAM_I);
        GX_SetGraphicsMode(1, 0, 0);
        GXS_SetGraphicsMode(0);
    }

    REG_POWCNT1 |= LCD_SWAP;
    REG_DISPCNT &= ~PLANES_MASK;
    GX_DispOn();
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT |= DISPLAY_ON;
    gManualSort = 1;
    gDepthBufferW = 0;

    ScriptPlayer_Init();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetOption(1, use3d == 0 ? 1 : 0);
}

/* The rest of it; the scene that saves the game has fewer objects. */
static inline void Init3dAndKeys(int use3d) {
    if (use3d) {
        Object3d_Init(8);
        TextureVram_Init(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    }
    Keys_SetFastRepeat(20, 1);
}

static inline void CloseScreens(const int *uses3d) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    ScriptPlayer_Finish();
    if (*uses3d) {
        Object3d_Finish();
    }
}

static inline void UpdateScripts(const int *uses3d) {
    ScriptPlayer_Update();
    if (*uses3d) {
        Object3d_Update();
    }
}

static inline void DrawScripts(const int *uses3d) {
    ScriptPlayer_Draw();
    if (*uses3d) {
        Object3d_Draw();
        REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    }
}

/* Opens a page with a list of cards and everything around it. */
static inline void OpenCards(int mode, int timed) {
    Ov006_InitListPage(&gOv006_ListPage, mode, timed);
    Ov006_InitModelView(&gOv006_ModelView);
    Ov006_InitCardInfo(&gOv006_CardInfo);
    Ov006_InitPopup(&gOv006_Popup);
    Ov006_InitDialog(&gOv006_Dialog);
    Ov006_InitDrag(&gOv006_Drag);
    Ov006_LoadGlyphs(&gOv006_Glyphs);
}

static inline void CloseCards(void) {
    Ov006_FreeGlyphs(&gOv006_Glyphs);
    Ov006_FinishDrag(&gOv006_Drag);
    Ov006_FinishDialog(&gOv006_Dialog);
    Ov006_FinishPopup(&gOv006_Popup);
    Ov006_FinishCardInfo(&gOv006_CardInfo);
    Ov006_FinishModelView(&gOv006_ModelView);
    Ov006_FinishListPage(&gOv006_ListPage);
}

extern void Ov006_ConstructCardInfo(CardInfo *info);
extern void Ov006_ConstructDialog(Dialog *dialog);
extern void Ov006_ConstructDrag(Drag *drag);
extern void Ov006_ConstructGlyphs(Glyphs *glyphs);
extern void Ov006_ConstructListPage(ListPage *page);
extern void Ov006_ConstructModelView(ModelView *view);
extern void Ov006_ConstructPackInfo(PackInfo *info);
extern void Ov006_ConstructPackPage(PackPage *page);
extern void Ov006_ConstructPopup(Popup *popup);
extern void Ov006_ConstructRecipePage(RecipePage *page);
extern void Ov006_DestroyCardInfo(CardInfo *info);
extern void Ov006_DestroyDialog(Dialog *dialog);
extern void Ov006_DestroyDrag(Drag *drag);
extern void Ov006_DestroyGlyphs(Glyphs *glyphs);
extern void Ov006_DestroyListPage(ListPage *page);
extern void Ov006_DestroyModelView(ModelView *view);
extern void Ov006_DestroyPackInfo(PackInfo *info);
extern void Ov006_DestroyPackPage(PackPage *page);
extern void Ov006_DestroyPopup(Popup *popup);
extern void Ov006_DestroyRecipePage(RecipePage *page);
extern int Ov006_RunClearSaveRequest(void);

extern SceneStep gOv006_CardListSteps[9];
extern struct PackFiles gOv006_CardListPackTexts;
extern SceneStep gOv006_ClearSaveSteps[6];
extern SceneStep gOv006_DeckEditSteps[18];
extern PlainCardScene gOv006_DeckTune;
extern SceneStep gOv006_DeckTuneSteps[6];
extern PlainCardScene gOv006_LimitListScene;
extern SceneStep gOv006_LimitListSteps[6];
extern SceneStep gOv006_RecipeViewSteps[9];
extern CardScene gOv006_SideExchange;
extern SceneStep gOv006_SideExchangeSteps[6];
extern CardScene gOv006_TradeList;
extern SceneStep gOv006_TradeListSteps[6];

#endif /* GAME_OV006_SCENE_H_ */
