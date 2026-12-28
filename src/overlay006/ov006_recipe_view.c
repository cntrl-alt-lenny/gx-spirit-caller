/* The recipes: a page with their names, and one with the cards of the chosen recipe. The same steps
 * also run from the wireless scene of overlay 4, to choose a recipe to send and to look at one that
 * was received. */
#include "game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH,
    STEP_OPEN_RECIPES, STEP_CLOSE_RECIPES, STEP_RECIPES,
    STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS,
    STEP_END
};

/* RecipeView.use */
enum { USE_VIEW, USE_SEND, USE_RECEIVED };
/* scene.option: the recipes start with their list, not with their menu. */
typedef struct {
    CardScene scene;
    int use;                        /* 0x10: USE_... */
    int recipeKind;                 /* RECIPE_..., or -1 when the link was lost */
    int recipeNumber;
} RecipeView;                       /* 0x1c bytes */
extern RecipeView gOv006_RecipeView;
extern SceneStep gOv006_RecipeViewSteps[];

/* gOv006_RecipePagePlace.places: the original also has this address by itself. */
extern ListPlace gOv006_RecipePagePlace_Places[2];

/* From the main menu. */
int Ov006_RunRecipeViewScene(void) {
    SceneStep step;

    gOv006_RecipeView.use = USE_VIEW;
    step = gOv006_RecipeViewSteps[gOv006_RecipeView.scene.step];
    if (step != 0) {
        if (step() != 0) {
            gOv006_RecipeView.scene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

/* Leaves the number of the chosen recipe in SharedState.result, or -1. */
int Ov006_RunSendRecipeScene(void) {
    SceneStep step;

    gOv006_RecipeView.use = USE_SEND;
    step = gOv006_RecipeViewSteps[gOv006_RecipeView.scene.step];
    if (step != 0) {
        if (step() != 0) {
            gOv006_RecipeView.scene.unk4 = 0;
        }
        return 0;
    }
    gSharedState.result = gOv006_RecipeView.recipeNumber;
    Overlay_Request(4, 1, Ov004_RunWirelessScene);
    return 1;
}

int Ov006_RunReceiveRecipeScene(void) {
    SceneStep step;

    gOv006_RecipeView.use = USE_RECEIVED;
    step = gOv006_RecipeViewSteps[gOv006_RecipeView.scene.step];
    if (step != 0) {
        if (step() != 0) {
            gOv006_RecipeView.scene.unk4 = 0;
        }
        return 0;
    }
    Overlay_Request(4, 1, Ov004_RunWirelessScene);
    return 1;
}

/* Both lists of recipes start at the top. */
static inline void ResetPlace(void) {
    long i;

    gOv006_RecipePagePlace.purpose = RECIPES_TO_VIEW;
    gOv006_RecipePagePlace.column = 0;
    gOv006_RecipePagePlace.row = 0;
    gOv006_RecipePagePlace.kind = 0;
    for (i = 0; i < 2; i++) {
        gOv006_RecipePagePlace.places[i].row = 0;
        gOv006_RecipePagePlace.places[i].first = 0;
        if ((i ? 1 : 0) != RECIPE_OWN) {
            gOv006_RecipePagePlace.places[i].count =
                Ov006_GetRecipeCount(&gOv006_CardStore, RECIPE_SAMPLE);
        } else {
            gOv006_RecipePagePlace.places[i].count = OWN_RECIPES;
        }
        gOv006_RecipePagePlace_Places[i].scrolls =
            (gOv006_RecipePagePlace.places[i].count > RECIPE_ROWS) ? 1 : 0;
    }
}

int Ov006_InitRecipeView(void) {
    CardData_SetWork(&gOv006_RecipeViewTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    Ov006_InitStoreForRecipes(&gOv006_CardStore);

    if (gOv006_RecipeView.use == USE_RECEIVED) {
        Ov006_ShowRecipe(&gOv006_CardStore, RECIPE_DUEL, 0);
    }
    if (gOv006_RecipeView.use == USE_SEND) {
        ResetPlace();
        gOv006_RecipePagePlace.purpose = RECIPES_TO_SEND;
    } else if (gOv006_RecipeView.use == USE_RECEIVED) {
        ResetPlace();
        gOv006_RecipePagePlace.purpose = RECIPES_RECEIVED;
    } else {
        ResetPlace();
    }

    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_RecipeView.scene.option = 1;
    gOv006_RecipeView.scene.step = STEP_OPEN_RECIPES;
    return 1;
}

int Ov006_FinishRecipeView(void) {
    Ov006_FinishStoreForRecipes(&gOv006_CardStore);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_RecipeView.scene.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitRecipeViewScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_RecipeView.scene.uses3d = use3d;
    return 1;
}

int Ov006_CloseRecipeViewScreens(void) {
    CloseScreens(&gOv006_RecipeView.scene);
    return 1;
}

int Ov006_UpdateRecipeViewScripts(void) {
    UpdateScripts(&gOv006_RecipeView.scene);
    return 1;
}

int Ov006_DrawRecipeViewScripts(void) {
    DrawScripts(&gOv006_RecipeView.scene);
    return 1;
}

int Ov006_OpenRecipeViewRecipes(void) {
    Ov006_InitRecipeViewScreens(0);
    Ov006_InitRecipePage(&gOv006_RecipePage, gOv006_RecipeView.scene.option);
    Ov006_InitDialog(&gOv006_Dialog);
    gOv006_RecipeView.scene.step = STEP_RECIPES;
    return 1;
}

int Ov006_CloseRecipeViewRecipes(void) {
    int result = gOv006_RecipePage.result;
    u32 chosen = gOv006_RecipePage.chosen;

    Ov006_FinishDialog(&gOv006_Dialog);
    Ov006_FinishRecipePage(&gOv006_RecipePage);
    Ov006_CloseRecipeViewScreens();
    switch (result) {
    case RECIPE_RESULT_SHOW:
        gOv006_RecipeView.recipeKind = (u16)(chosen >> 16);
        gOv006_RecipeView.recipeNumber = (u16)chosen;
        gOv006_RecipeView.scene.step = STEP_OPEN_CARDS;
        break;
    case RECIPE_RESULT_CHOSEN:
        gOv006_RecipeView.recipeKind = (u16)(chosen >> 16);
        gOv006_RecipeView.recipeNumber = (u16)chosen;
        gOv006_RecipeView.scene.step = STEP_FINISH;
        break;
    case RECIPE_RESULT_NONE:
        gOv006_RecipeView.recipeKind = -1;
        gOv006_RecipeView.recipeNumber = -1;
        gOv006_RecipeView.scene.step = STEP_FINISH;
        break;
    case RECIPE_RESULT_BACK:
    case RECIPE_RESULT_NAME_DECK:
    case RECIPE_RESULT_NAME_RECIPE:
    default:
        gOv006_RecipeView.scene.step = STEP_FINISH;
        break;
    }
    return 1;
}

int Ov006_UpdateRecipeViewRecipes(void) {
    int done = Ov006_UpdateRecipePage(&gOv006_RecipePage);

    Ov006_UpdateRecipeViewScripts();
    Ov006_DrawRecipePage(&gOv006_RecipePage);
    Ov006_DrawRecipeViewScripts();
    if (done) {
        gOv006_RecipeView.scene.step = STEP_CLOSE_RECIPES;
    }
    return done;
}

int Ov006_OpenRecipeViewPage(void) {
    Ov006_InitRecipeViewScreens(1);
    Ov006_KeepDeck(&gOv006_CardStore);
    Ov006_ShowRecipe(&gOv006_CardStore, gOv006_RecipeView.recipeKind,
        gOv006_RecipeView.recipeNumber);
    OpenCards(PAGE_RECIPE, 0);
    gOv006_RecipeView.scene.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseRecipeViewPage(void) {
    CloseCards();
    Ov006_RestoreDeck(&gOv006_CardStore);
    Ov006_CloseRecipeViewScreens();
    gOv006_RecipeView.scene.option = 1;
    gOv006_RecipeView.scene.step = STEP_OPEN_RECIPES;
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateRecipeViewPage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateRecipeViewScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawRecipeViewScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_RecipeView.scene.step = STEP_CLOSE_CARDS;
    }
    return done;
}

SceneStep gOv006_RecipeViewSteps[STEP_END + 1] = {
    Ov006_InitRecipeView, Ov006_FinishRecipeView,
    Ov006_OpenRecipeViewRecipes, Ov006_CloseRecipeViewRecipes, Ov006_UpdateRecipeViewRecipes,
    Ov006_OpenRecipeViewPage, Ov006_CloseRecipeViewPage, Ov006_UpdateRecipeViewPage,
    0,
};
