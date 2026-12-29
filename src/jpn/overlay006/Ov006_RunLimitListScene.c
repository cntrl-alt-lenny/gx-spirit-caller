/* The forbidden, limited and semi-limited cards. */
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH, STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS, STEP_END
};

extern CardScene gOv006_LimitListScene;
extern SceneStep gOv006_LimitListSteps[];

int Ov006_RunLimitListScene(void) {
    SceneStep step = gOv006_LimitListSteps[gOv006_LimitListScene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_LimitListScene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

int Ov006_InitLimitList(void) {
    CardData_SetWork(&gOv006_LimitListTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForLimitList(&gOv006_CardStore);
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_LimitListScene.step = STEP_OPEN_CARDS;
    return 1;
}

int Ov006_FinishLimitList(void) {
    Ov006_FinishStoreForLimitList(&gOv006_CardStore);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_LimitListScene.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitLimitListScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_LimitListScene.uses3d = use3d;
    return 1;
}

int Ov006_CloseLimitListScreens(void) {
    CloseScreens(&gOv006_LimitListScene.uses3d);
    return 1;
}

int Ov006_UpdateLimitListScripts(void) {
    UpdateScripts(&gOv006_LimitListScene.uses3d);
    return 1;
}

int Ov006_DrawLimitListScripts(void) {
    DrawScripts(&gOv006_LimitListScene.uses3d);
    return 1;
}

int Ov006_OpenLimitListPage(void) {
    Ov006_InitLimitListScreens(1);
    OpenCards(PAGE_LIMIT_LIST, 0);
    gOv006_LimitListScene.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseLimitListPage(void) {
    CloseCards();
    Ov006_CloseLimitListScreens();
    gOv006_LimitListScene.step = STEP_FINISH;
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateLimitListPage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateLimitListScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawLimitListScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_LimitListScene.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_LimitListSteps[STEP_END + 1] = {
    Ov006_InitLimitList, Ov006_FinishLimitList,
    Ov006_OpenLimitListPage, Ov006_CloseLimitListPage, Ov006_UpdateLimitListPage,
    0,
};
