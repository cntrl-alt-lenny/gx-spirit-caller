/* The cards that the player offers for a trade over the wireless link: up to ten. It comes from the
 * wireless scene of overlay 4 and goes back there. */
#include "../game/scene.h"
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH, STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS, STEP_END
};

/* option: the cards count. They do not when the link is lost. */
extern CardScene gOv006_TradeList;
extern SceneStep gOv006_TradeListSteps[];

int Ov006_RunTradeListScene(void) {
    SceneStep step = gOv006_TradeListSteps[gOv006_TradeList.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_TradeList.unk4 = 0;
        }
        return 0;
    }
    Overlay_Request(4, 1, Ov004_RunWirelessScene);
    return 0;
}

int Ov006_InitTradeList(void) {
    CardData_SetWork(&gOv006_TradeListTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    if (gSave.language == LANGUAGE_JAPANESE) {
        Text_LoadFonts(FONTS);
    } else {
        Text_LoadSingleByteFonts(FONTS_NOT_JAPANESE);
    }
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForTradeList(&gOv006_CardStore);
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_TradeList.step = STEP_OPEN_CARDS;
    return 1;
}

int Ov006_FinishTradeList(void) {
    Ov006_FinishStoreForTradeList(&gOv006_CardStore, gOv006_TradeList.option);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_TradeList.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitTradeListScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_TradeList.uses3d = use3d;
    return 1;
}

int Ov006_CloseTradeListScreens(void) {
    CloseScreens(&gOv006_TradeList.uses3d);
    return 1;
}

int Ov006_UpdateTradeListScripts(void) {
    UpdateScripts(&gOv006_TradeList.uses3d);
    return 1;
}

int Ov006_DrawTradeListScripts(void) {
    DrawScripts(&gOv006_TradeList.uses3d);
    return 1;
}

int Ov006_OpenTradeListPage(void) {
    Ov006_InitTradeListScreens(1);
    OpenCards(PAGE_TRADE_LIST, 0);
    gOv006_TradeList.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseTradeListPage(void) {
    int result = gOv006_ListPage.result;

    CloseCards();
    Ov006_CloseTradeListScreens();
    switch (result) {
    case LIST_RESULT_LINK_LOST:
        gOv006_TradeList.option = 0;
        gOv006_TradeList.step = STEP_FINISH;
        break;
    case LIST_RESULT_BACK:
    default:
        gOv006_TradeList.option = 1;
        gOv006_TradeList.step = STEP_FINISH;
        break;
    }
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateTradeListPage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateTradeListScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawTradeListScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_TradeList.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_TradeListSteps[STEP_END + 1] = {
    Ov006_InitTradeList, Ov006_FinishTradeList,
    Ov006_OpenTradeListPage, Ov006_CloseTradeListPage, Ov006_UpdateTradeListPage,
    0,
};
