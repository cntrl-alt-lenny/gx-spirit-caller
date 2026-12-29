/* Deck tuning, "deck tune" in the table of scenes: a deck built only from the cards of two decks in
 * /deck. */
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH, STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS, STEP_END
};

extern CardScene gOv006_DeckTune;
extern SceneStep gOv006_DeckTuneSteps[];

int Ov006_RunDeckTuneScene(void) {
    SceneStep step = gOv006_DeckTuneSteps[gOv006_DeckTune.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_DeckTune.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

int Ov006_InitDeckTune(void) {
    CardData_SetWork(&gOv006_DeckTuneTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForDeckTune(&gOv006_CardStore);
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_DeckTune.step = STEP_OPEN_CARDS;
    return 1;
}

int Ov006_FinishDeckTune(void) {
    Ov006_FinishStoreForDeckTune(&gOv006_CardStore);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_DeckTune.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitDeckTuneScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_DeckTune.uses3d = use3d;
    return 1;
}

int Ov006_CloseDeckTuneScreens(void) {
    CloseScreens(&gOv006_DeckTune.uses3d);
    return 1;
}

int Ov006_UpdateDeckTuneScripts(void) {
    UpdateScripts(&gOv006_DeckTune.uses3d);
    return 1;
}

int Ov006_DrawDeckTuneScripts(void) {
    DrawScripts(&gOv006_DeckTune.uses3d);
    return 1;
}

int Ov006_OpenDeckTunePage(void) {
    Ov006_InitDeckTuneScreens(1);
    OpenCards(PAGE_DECK_TUNE, 0);
    gOv006_DeckTune.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseDeckTunePage(void) {
    CloseCards();
    Ov006_CloseDeckTuneScreens();
    gOv006_DeckTune.step = STEP_FINISH;
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateDeckTunePage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateDeckTuneScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawDeckTuneScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_DeckTune.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_DeckTuneSteps[STEP_END + 1] = {
    Ov006_InitDeckTune, Ov006_FinishDeckTune,
    Ov006_OpenDeckTunePage, Ov006_CloseDeckTunePage, Ov006_UpdateDeckTunePage,
    0,
};
