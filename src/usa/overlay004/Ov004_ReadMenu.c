#include "../game/ov004_core.h"

#define MENU_TOP 62
#define MENU_ROW_HEIGHT 26
#define MENU_LAST_ROW 3                 /* one of the two for recipes */

/* The four rows. After a decision, the B Button or another row takes it back. */
void Ov004_ReadMenu(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->fade != 0) {
        return;
    }
    scene->isChoicePressed = 0;
    if (scene->decided == 0) {
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < MENU_TOP) {
                return;
            }
            if (y >= MENU_TOP + 4 * MENU_ROW_HEIGHT) {
                return;
            }
            if (x < 46) {
                return;
            }
            if (x >= 210) {
                return;
            }
            row = (y - MENU_TOP) / MENU_ROW_HEIGHT;
            if ((y - MENU_TOP) % MENU_ROW_HEIGHT >= 21) {
                return;
            }
            if (row == MENU_LAST_ROW) {
                row += Ov004_IsRecipeOffered();
            }
            if (Touch_IsPressed()) {
                Ov004_MoveMenuCursor(row);
            }
            if (scene->choice != row) {
                return;
            }
            scene->isChoicePressed = 1;
            if (Touch_IsReleased()) {
                Ov004_DecideMenu();
            }
        } else {
            if (gKeys.pressed & KEY_A) {
                Ov004_DecideMenu();
            } else {
                u32 keys = gKeys.repeated;

                if (keys & (KEY_UP | KEY_DOWN)) {
                    if (keys & KEY_UP) {
                        int choice = scene->choice;

                        Ov004_MoveMenuCursor(choice - 1 - (choice == MENU_RECEIVE_RECIPE));
                    } else if (keys & KEY_DOWN) {
                        Ov004_MoveMenuCursor(scene->choice + 1);
                    }
                }
            }
        }
    } else {
        if (Ov004_DoMenuChoicesFit()) {
            return;
        }
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < MENU_TOP) {
                return;
            }
            if (y >= MENU_TOP + 4 * MENU_ROW_HEIGHT) {
                return;
            }
            if (x < 46) {
                return;
            }
            if (x >= 210) {
                return;
            }
            row = (y - MENU_TOP) / MENU_ROW_HEIGHT;
            if (row == MENU_LAST_ROW) {
                row += Ov004_IsRecipeOffered();
            }
            if (scene->choice == row) {
                return;
            }
            if (Touch_IsReleased()) {
                Ov004_TakeBackMenu();
            }
        } else {
            if (gKeys.pressed & KEY_B) {
                Ov004_TakeBackMenu();
            }
        }
    }
}
