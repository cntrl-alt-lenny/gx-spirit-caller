/* Deck building. Three pages take turns: the lists of cards, the recipes of the player, and the
 * cards of a recipe. The keyboard of overlay 5 comes in between, for the name of the deck or a
 * recipe. */
#include "game/scene.h"
#include "game/ov006_scene.h"

/* Names are up to this long on the keyboard, with the 0 at the end. */
#define TYPED_NAME_SIZE 28

enum {
    STEP_INIT, STEP_FINISH,
    STEP_OPEN_CARDS, STEP_CLOSE_CARDS, STEP_CARDS,
    STEP_OPEN_RECIPES, STEP_CLOSE_RECIPES, STEP_RECIPES,
    STEP_OPEN_DECK_NAME, STEP_CLOSE_DECK_NAME, STEP_DECK_NAME,
    STEP_OPEN_RECIPE_NAME, STEP_CLOSE_RECIPE_NAME, STEP_RECIPE_NAME,
    STEP_OPEN_RECIPE_CARDS, STEP_CLOSE_RECIPE_CARDS, STEP_RECIPE_CARDS,
    STEP_END
};

/* scene.option: the recipes start with their list, not with their menu. */
typedef struct {
    CardScene scene;
    int recipeKind;                 /* RECIPE_... */
    int recipeNumber;
} DeckEdit;                         /* 0x18 bytes */
char gOv006_TypedName[TYPED_NAME_SIZE];
DeckEdit gOv006_DeckEdit;

/* From the main menu: returns 1 at the end. */
int Ov006_RunDeckEditScene(void) {
    SceneStep step = gOv006_DeckEditSteps[gOv006_DeckEdit.scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_DeckEdit.scene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

/* From the Wi-Fi connection, and back to it. */
int Ov006_RunWifiDeckEditScene(void) {
    SceneStep step = gOv006_DeckEditSteps[gOv006_DeckEdit.scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_DeckEdit.scene.unk4 = 0;
        }
        return 0;
    }
    Overlay_Request(4, 1, Ov004_RunWifiScene);
    return 1;
}

int Ov006_InitDeckEdit(void) {
    CardData_SetWork(&gOv006_DeckEditTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    Ov006_InitStoreForDeckEdit(&gOv006_CardStore);
    Sound_PlayMusic(MUSIC, 1, 0, -1);
    gOv006_DeckEdit.scene.step = STEP_OPEN_CARDS;
    return 1;
}

int Ov006_FinishDeckEdit(void) {
    Ov006_FinishStoreForDeckEdit(&gOv006_CardStore);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_DeckEdit.scene.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitDeckEditScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    ScriptPlayer_SetObjectLimit(OBJECT_SPRITE, 168);
    Init3dAndKeys(use3d);
    gOv006_DeckEdit.scene.uses3d = use3d;
    return 1;
}

int Ov006_CloseDeckEditScreens(void) {
    CloseScreens(&gOv006_DeckEdit.scene.uses3d);
    return 1;
}

int Ov006_UpdateDeckEditScripts(void) {
    UpdateScripts(&gOv006_DeckEdit.scene.uses3d);
    return 1;
}

int Ov006_DrawDeckEditScripts(void) {
    DrawScripts(&gOv006_DeckEdit.scene.uses3d);
    return 1;
}

int Ov006_OpenDeckEditPage(void) {
    Ov006_InitDeckEditScreens(1);
    OpenCards(PAGE_DECK_EDIT, 0);
    gOv006_DeckEdit.scene.step = STEP_CARDS;
    return 1;
}

int Ov006_CloseDeckEditPage(void) {
    int result = gOv006_ListPage.result;

    CloseCards();
    Ov006_CloseDeckEditScreens();
    switch (result) {
    case LIST_RESULT_RECIPES:
        gOv006_DeckEdit.scene.option = 0;
        gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPES;
        break;
    case LIST_RESULT_BACK:
    default:
        gOv006_DeckEdit.scene.step = STEP_FINISH;
        break;
    }
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateDeckEditPage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateDeckEditScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawDeckEditScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_DeckEdit.scene.step = STEP_CLOSE_CARDS;
    }
    return done;
}

int Ov006_OpenDeckEditRecipes(void) {
    Ov006_InitDeckEditScreens(0);
    Ov006_InitRecipePage(&gOv006_RecipePage, gOv006_DeckEdit.scene.option);
    Ov006_InitDialog(&gOv006_Dialog);
    gOv006_DeckEdit.scene.step = STEP_RECIPES;
    return 1;
}

int Ov006_CloseDeckEditRecipes(void) {
    int result = gOv006_RecipePage.result;
    u32 chosen = gOv006_RecipePage.chosen;

    Ov006_FinishDialog(&gOv006_Dialog);
    Ov006_FinishRecipePage(&gOv006_RecipePage);
    Ov006_CloseDeckEditScreens();
    switch (result) {
    case RECIPE_RESULT_NAME_DECK:
        gOv006_DeckEdit.scene.step = STEP_OPEN_DECK_NAME;
        break;
    case RECIPE_RESULT_NAME_RECIPE:
        gOv006_DeckEdit.recipeNumber = chosen;
        gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPE_NAME;
        break;
    case RECIPE_RESULT_SHOW:
        gOv006_DeckEdit.recipeKind = (u16)(chosen >> 16);
        gOv006_DeckEdit.recipeNumber = (u16)chosen;
        gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPE_CARDS;
        break;
    case RECIPE_RESULT_BACK:
    default:
        gOv006_DeckEdit.scene.step = STEP_OPEN_CARDS;
        break;
    }
    return 1;
}

int Ov006_UpdateDeckEditRecipes(void) {
    int done = Ov006_UpdateRecipePage(&gOv006_RecipePage);

    Ov006_UpdateDeckEditScripts();
    Ov006_DrawRecipePage(&gOv006_RecipePage);
    Ov006_DrawDeckEditScripts();
    if (done) {
        gOv006_DeckEdit.scene.step = STEP_CLOSE_RECIPES;
    }
    return done;
}

/* The keyboard shows the old name, unless that has Japanese letters and the game has not, or the
 * other way round. */
int Ov006_OpenDeckNameEntry(void) {
    Deck *deck;

    Text_FreeFonts();
    Fill32(0, gOv006_TypedName, sizeof(gOv006_TypedName));
    deck = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_DECK, 0);
    if (((deck->language == LANGUAGE_JAPANESE)
            ^ (gSave.language == LANGUAGE_JAPANESE)) == 0) {
        sprintf(gOv006_TypedName, deck->name);
    }
    Ov005_SetKeyboardText(gOv006_TypedName, KEYBOARD_DECK);
    Ov005_SetKeyboardFontMemory(gOv006_FontMemory, FONT_MEMORY_SIZE);
    gOv006_DeckEdit.scene.step = STEP_DECK_NAME;
    return 1;
}

int Ov006_CloseDeckNameEntry(void) {
    if (Ov005_IsTextEntered() != 0) {
        Deck *deck;

        Runtime_GetStringLength(gOv006_TypedName);      /* the result is not used */
        deck = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_DECK, 0);
        MI_CpuFill8(deck->name, 0, sizeof(deck->name));
        sprintf(deck->name, gOv006_TypedName);
        deck->language = gSave.language;
    }
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPES;
    return 1;
}

int Ov006_UpdateDeckNameEntry(void) {
    int done = Ov005_RunKeyboardScene();

    if (done) {
        gOv006_DeckEdit.scene.step = STEP_CLOSE_DECK_NAME;
    }
    return done;
}

int Ov006_OpenRecipeNameEntry(void) {
    Deck *recipe;

    Text_FreeFonts();
    Fill32(0, gOv006_TypedName, sizeof(gOv006_TypedName));
    recipe = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_OWN, gOv006_DeckEdit.recipeNumber);
    if (((recipe->language == LANGUAGE_JAPANESE)
            ^ (gSave.language == LANGUAGE_JAPANESE)) == 0) {
        sprintf(gOv006_TypedName, recipe->name);
    }
    Ov005_SetKeyboardText(gOv006_TypedName, KEYBOARD_RECIPE);
    Ov005_SetKeyboardFontMemory(gOv006_FontMemory, FONT_MEMORY_SIZE);
    gOv006_DeckEdit.scene.step = STEP_RECIPE_NAME;
    return 1;
}

int Ov006_CloseRecipeNameEntry(void) {
    if (Ov005_IsTextEntered() != 0) {
        Deck *recipe;

        Runtime_GetStringLength(gOv006_TypedName);      /* the result is not used */
        recipe = Ov006_GetRecipe(&gOv006_CardStore, RECIPE_OWN, gOv006_DeckEdit.recipeNumber);
        MI_CpuFill8(recipe->name, 0, sizeof(recipe->name));
        sprintf(recipe->name, gOv006_TypedName);
        recipe->language = gSave.language;
        Recipe_Save(RECIPE_OWN, gOv006_DeckEdit.recipeNumber, recipe);
    }
    Text_LoadFonts(FONTS);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPES;
    return 1;
}

int Ov006_UpdateRecipeNameEntry(void) {
    int done = Ov005_RunKeyboardScene();

    if (done) {
        gOv006_DeckEdit.scene.step = STEP_CLOSE_RECIPE_NAME;
    }
    return done;
}

/* The cards of a recipe, on the same page as the deck, which is kept for that time. */
int Ov006_OpenDeckEditRecipePage(void) {
    Ov006_InitDeckEditScreens(1);
    Ov006_KeepDeck(&gOv006_CardStore);
    Ov006_ShowRecipe(&gOv006_CardStore, gOv006_DeckEdit.recipeKind, gOv006_DeckEdit.recipeNumber);
    OpenCards(PAGE_RECIPE, 0);
    gOv006_DeckEdit.scene.step = STEP_RECIPE_CARDS;
    return 1;
}

int Ov006_CloseDeckEditRecipePage(void) {
    CloseCards();
    Ov006_RestoreDeck(&gOv006_CardStore);
    Ov006_CloseDeckEditScreens();
    gOv006_DeckEdit.scene.option = 1;
    gOv006_DeckEdit.scene.step = STEP_OPEN_RECIPES;
    return 1;
}

/* One frame of it; returns 1 when the page and the 3D model are finished. */
int Ov006_UpdateDeckEditRecipePage(void) {
    int pageDone = Ov006_UpdateListPage(&gOv006_ListPage);
    int modelDone = Ov006_UpdateModelView(&gOv006_ModelView);
    int done;

    Ov006_UpdateCardInfo(&gOv006_CardInfo);
    Ov006_UpdateDeckEditScripts();
    Ov006_DrawListPage(&gOv006_ListPage);
    Ov006_DrawModelView(&gOv006_ModelView);
    Ov006_DrawCardInfo(&gOv006_CardInfo);
    Ov006_DrawDeckEditScripts();

    done = pageDone != 0 && modelDone != 0;
    if (done) {
        gOv006_DeckEdit.scene.step = STEP_CLOSE_RECIPE_CARDS;
    }
    return done;
}

SceneStep gOv006_DeckEditSteps[STEP_END + 1] = {
    Ov006_InitDeckEdit, Ov006_FinishDeckEdit,
    Ov006_OpenDeckEditPage, Ov006_CloseDeckEditPage, Ov006_UpdateDeckEditPage,
    Ov006_OpenDeckEditRecipes, Ov006_CloseDeckEditRecipes, Ov006_UpdateDeckEditRecipes,
    Ov006_OpenDeckNameEntry, Ov006_CloseDeckNameEntry, Ov006_UpdateDeckNameEntry,
    Ov006_OpenRecipeNameEntry, Ov006_CloseRecipeNameEntry, Ov006_UpdateRecipeNameEntry,
    Ov006_OpenDeckEditRecipePage, Ov006_CloseDeckEditRecipePage, Ov006_UpdateDeckEditRecipePage,
    0,
};
