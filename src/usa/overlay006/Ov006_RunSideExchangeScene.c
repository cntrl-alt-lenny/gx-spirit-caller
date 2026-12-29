/* The exchange of cards between the deck and the side deck, between two duels of a match. It comes
 * from Duel_RunScene, which runs the match, and goes back there. */
#include "../game/scene.h"
#include "../game/story_events.h"
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH, STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS, STEP_END
};

/* option: the new deck counts. It does not when the time is up or the link is lost. */
extern CardScene gOv006_SideExchange;
extern SceneStep gOv006_SideExchangeSteps[];

int Ov006_RunSideExchangeScene(void) {
    SceneStep step = gOv006_SideExchangeSteps[gOv006_SideExchange.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_SideExchange.unk4 = 0;
        }
        return 0;
    }
    Scene_SetFunction(Duel_RunScene);
    return 0;
}

int Ov006_InitSideExchange(void) {
    CardData_SetWork(&gOv006_SideExchangeTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    if (gSave.language == LANGUAGE_JAPANESE) {
        Text_LoadFonts(FONTS);
    } else {
        Text_LoadSingleByteFonts(FONTS_NOT_JAPANESE);
    }
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForSideExchange(&gOv006_CardStore);
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_SideExchange.step = STEP_OPEN_CARDS;
    return 1;
}

int Ov006_FinishSideExchange(void) {
    Ov006_FinishStoreForSideExchange(&gOv006_CardStore, gOv006_SideExchange.option);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_SideExchange.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitSideExchangeScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_SideExchange.uses3d = use3d;
    return 1;
}

int Ov006_CloseSideExchangeScreens(void) {
    CloseScreens(&gOv006_SideExchange.uses3d);
    return 1;
}

int Ov006_UpdateSideExchangeScripts(void) {
    UpdateScripts(&gOv006_SideExchange.uses3d);
    return 1;
}

int Ov006_DrawSideExchangeScripts(void) {
    DrawScripts(&gOv006_SideExchange.uses3d);
    return 1;
}

int Ov006_OpenSideExchangePage(void) {
    Ov006_InitSideExchangeScreens(1);
    OpenCards(PAGE_SIDE_EXCHANGE, gSharedState.timedDuel);
    gOv006_SideExchange.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseSideExchangePage(void) {
    int result = gOv006_ListPage.result;

    CloseCards();
    Ov006_CloseSideExchangeScreens();
    switch (result) {
    case LIST_RESULT_TIME_UP:
    case LIST_RESULT_LINK_LOST:
        gOv006_SideExchange.option = 0;
        gOv006_SideExchange.step = STEP_FINISH;
        break;
    case LIST_RESULT_BACK:
    default:
        gOv006_SideExchange.option = 1;
        gOv006_SideExchange.step = STEP_FINISH;
        break;
    }
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateSideExchangePage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateSideExchangeScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawSideExchangeScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_SideExchange.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_SideExchangeSteps[STEP_END + 1] = {
    Ov006_InitSideExchange, Ov006_FinishSideExchange,
    Ov006_OpenSideExchangePage, Ov006_CloseSideExchangePage, Ov006_UpdateSideExchangePage,
    0,
};
