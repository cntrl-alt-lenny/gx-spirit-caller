#include "../game/ov004_core.h"

/* Blinks for half a second after a decision, then stays. */
#define IS_ARROW_ON(frames) ((frames) & ~0x1b)
#define ROW_Y(row) ((row) * FRIEND_MENU_ROW_HEIGHT + FRIEND_MENU_TOP)

/* The arrows on the left are the player's, those on the right the opponent's. */
void Ov004_DrawFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i, y;

    for (i = 0, y = FRIEND_MENU_TOP; i < FRIEND_MENU_ROWS; i++, y += FRIEND_MENU_ROW_HEIGHT) {
        int isPressed = 0;

        if (scene->isChoicePressed && scene->choice == i) {
            isPressed = 1;
        }
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 46, y, 2, isPressed + 18);
    }
    if (scene->step != STEP_MENU_START && scene->step != STEP_FRIEND_NEXT_DUEL) {
        int row = scene->choice;

        if (row >= FRIEND_MENU_ROWS - 1) {
            row = FRIEND_MENU_ROWS - 1;
        }
        if (scene->decided) {
            if (IS_ARROW_ON(scene->decided)) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 14, ROW_Y(row), 1, 22);
            }
        } else {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 14, ROW_Y(row) + 2, 1, 24);
        }
        row = scene->opponentChoice;
        if (row >= FRIEND_MENU_ROWS - 1) {
            row = FRIEND_MENU_ROWS - 1;
        }
        if (scene->opponentDecided) {
            if (IS_ARROW_ON(scene->opponentDecided)) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 210, ROW_Y(row), 1, 23);
            }
        } else {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 215, ROW_Y(row) + 2, 1, 25);
        }
    }
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 228, 3, 2, scene->isReturnPressed);
}
