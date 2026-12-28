/* The card list: a page with the packs, and one with the cards of the chosen pack or all cards. */
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH,
    STEP_OPEN_PACKS, STEP_CLOSE_PACKS, STEP_PACKS,
    STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS,
    STEP_END
};

/* scene.option: the packs open where the player left them. */
typedef struct {
    CardScene scene;
    int pack;                       /* 0 for all cards */
} CardList;                         /* 0x14 bytes */
extern CardList gOv006_CardList;
extern SceneStep gOv006_CardListSteps[];
extern struct PackFiles gOv006_CardListPackTexts;

/* The names and texts of the packs: where they live, loads them, frees them. */
struct PackFiles;
extern void PackText_SetWork(struct PackFiles *files);
extern void PackText_Load(int language);
extern void PackText_Free(void);

int Ov006_RunCardListScene(void) {
    SceneStep step = gOv006_CardListSteps[gOv006_CardList.scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_CardList.scene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

int Ov006_InitCardList(void) {
    CardData_SetWork(&gOv006_CardListTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    PackText_SetWork(&gOv006_CardListPackTexts);
    PackText_Load(gSave.language);
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForRecipes(&gOv006_CardStore);
    gOv006_PackPagePlace.place = 0;
    gOv006_PackPagePlace.places[0].row = 0;
    gOv006_PackPagePlace.places[0].first = 0;
    gOv006_PackPagePlace.places[0].count = PACK_ROWS_IN_LIST;
    gOv006_PackPagePlace.places[0].scrolls = gOv006_PackPagePlace.places[0].count > PACK_ROWS;
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_CardList.scene.option = 0;
    gOv006_CardList.scene.step = STEP_OPEN_PACKS;
    return 1;
}

int Ov006_FinishCardList(void) {
    Ov006_FinishStoreForRecipes(&gOv006_CardStore);
    Text_FreeFonts();
    PackText_Free();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_CardList.scene.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitCardListScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_CardList.scene.uses3d = use3d;
    return 1;
}

int Ov006_CloseCardListScreens(void) {
    CloseScreens(&gOv006_CardList.scene);
    return 1;
}

int Ov006_UpdateCardListScripts(void) {
    UpdateScripts(&gOv006_CardList.scene);
    return 1;
}

int Ov006_DrawCardListScripts(void) {
    DrawScripts(&gOv006_CardList.scene);
    return 1;
}

int Ov006_OpenCardListPacks(void) {
    Ov006_InitCardListScreens(1);
    Ov006_InitPackPage(&gOv006_PackPage, gOv006_CardList.scene.option);
    Ov006_InitPackInfo(&gOv006_PackInfo);
    gOv006_CardList.scene.step = STEP_PACKS;
    return 1;
}

int Ov006_CloseCardListPacks(void) {
    int result = gOv006_PackPage.result;
    int pack = gOv006_PackPage.pack;

    Ov006_FinishPackInfo(&gOv006_PackInfo);
    Ov006_FinishPackPage(&gOv006_PackPage);
    Ov006_CloseCardListScreens();
    switch (result) {
    case PACK_RESULT_SHOW:
        gOv006_CardList.pack = pack;
        gOv006_CardList.scene.step = STEP_OPEN_CARDS;
        break;
    case PACK_RESULT_BACK:
    default:
        gOv006_CardList.scene.step = STEP_FINISH;
        break;
    }
    return 1;
}

int Ov006_UpdateCardListPacks(void) {
    int done = Ov006_UpdatePackPage(&gOv006_PackPage);

    Ov006_UpdatePackInfo(&gOv006_PackInfo);
    Ov006_UpdateCardListScripts();
    Ov006_DrawPackPage(&gOv006_PackPage);
    Ov006_DrawPackInfo(&gOv006_PackInfo);
    Ov006_DrawCardListScripts();
    if (done != 0) {
        gOv006_CardList.scene.step = STEP_CLOSE_PACKS;
    }
    return done;
}

int Ov006_OpenCardListPage(void) {
    Ov006_InitCardListScreens(1);
    Ov006_ShowPackCards(&gOv006_CardStore, gOv006_CardList.pack);
    OpenCards(PAGE_CARD_LIST, 0);
    gOv006_CardList.scene.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseCardListPage(void) {
    CloseCards();
    Ov006_CloseCardListScreens();
    gOv006_CardList.scene.option = 1;
    gOv006_CardList.scene.step = STEP_OPEN_PACKS;
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateCardListPage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateCardListScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawCardListScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_CardList.scene.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_CardListSteps[STEP_END + 1] = {
    Ov006_InitCardList, Ov006_FinishCardList,
    Ov006_OpenCardListPacks, Ov006_CloseCardListPacks, Ov006_UpdateCardListPacks,
    Ov006_OpenCardListPage, Ov006_CloseCardListPage, Ov006_UpdateCardListPage,
    0,
};
