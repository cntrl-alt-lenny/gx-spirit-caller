#include "../game/ov004_core.h"

/* Blinks for half a second after a decision, then stays. */
#define IS_ARROW_ON(frames) ((frames) & ~0x1b)
#define RECIPE_TILES ((20 * 12 - 60) * TILE_SIZE)

/* The arrows on the left are the player's, those on the right the opponent's. */
void Ov004_DrawMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    int returnFrame = Ov004_ReadMenuReturn();
    int i, y;

    for (i = 0, y = 62; i < 4; i++, y += 26) {
        int isPressed;

        if (scene->isChoicePressed != 0 && scene->choice == i) {
            isPressed = 1;
        } else {
            isPressed = 0;
        }
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 46, y, 2, isPressed + 18);
    }
    if (scene->step != STEP_MENU_START) {
        if (scene->isCursorHidden == 0) {
            int row = scene->choice;
            int decided = scene->decided;

            if (row >= 3) {
                row = 3;
            }
            if (decided != 0) {
                if (IS_ARROW_ON(decided)) {
                    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 14, row * 26 + 62, 2, 22);
                }
            } else {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 14, row * 26 + 64, 2, 24);
            }
        }
        {
            int row = scene->opponentChoice;
            int decided = scene->opponentDecided;

            if (row >= 3) {
                row = 3;
            }
            if (decided != 0) {
                if (IS_ARROW_ON(decided)) {
                    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 210, row * 26 + 62, 2, 23);
                }
            } else {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 215, row * 26 + 64, 2, 25);
            }
        }
    }
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 228, 3, 2, returnFrame);
    if (scene->canReceiveRecipe != Ov004_IsRecipeOffered()) {
        char *text;
        char *tiles;
        int x;

        scene->canReceiveRecipe = Ov004_IsRecipeOffered();
        /* The text's 20 x 12 tiles start at tile 241; only the last three rows are cleared. */
        Text_InitArea(&gTextState, 20, 12);
        tiles = (char *)G2S_GetBG2CharPtr() + 113 * TILE_SIZE;
        MIi_CpuClearFast(0, tiles + 0x1000 + RECIPE_TILES, 60 * TILE_SIZE);
        text = GameText_Get(scene->canReceiveRecipe + TEXT_RECIPE);
        x = (160 - Text_GetWidth(text, 12)) / 2;
        if (x <= 0) {
            x = 0;
        }
        Text_Draw(&gTextState, text, tiles + 0x1000, x + 1, 81, 12);
    }
}
