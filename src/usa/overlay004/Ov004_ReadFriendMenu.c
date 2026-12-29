#include "../game/ov004_core.h"

#define ROW_AT(y) (((y) - FRIEND_MENU_TOP) / FRIEND_MENU_ROW_HEIGHT)
#define MENU_BOTTOM (FRIEND_MENU_TOP + FRIEND_MENU_ROWS * FRIEND_MENU_ROW_HEIGHT)

/* B or another row cancels a decision only while the choices do not match. */
void Ov004_ReadFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->fade) {
        return;
    }
    scene->isChoicePressed = 0;
    scene->isReturnPressed = 0;
    if (scene->decided == 0) {
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x, y;

            Touch_GetPoint(&x, &y);
            if (y >= FRIEND_MENU_TOP && y < MENU_BOTTOM && x >= 46 && x < 210) {
                int row = ROW_AT(y);

                if ((y - FRIEND_MENU_TOP) % FRIEND_MENU_ROW_HEIGHT < 21) {
                    if (Touch_IsPressed()) {
                        Ov004_MoveFriendMenuCursor(row);
                    }
                    if (scene->choice == row) {
                        scene->isChoicePressed = 1;
                        if (Touch_IsReleased()) {
                            Ov004_DecideFriendMenu();
                        }
                    }
                }
            }
        } else {
            if (gKeys.pressed & KEY_A) {
                Ov004_DecideFriendMenu();
            } else if (gKeys.repeated & (KEY_UP | KEY_DOWN)) {
                if (gKeys.repeated & KEY_UP) {
                    Ov004_MoveFriendMenuCursor(MENU_DUEL);
                } else if (gKeys.repeated & KEY_DOWN) {
                    Ov004_MoveFriendMenuCursor(MENU_MATCH);
                }
            }
        }
        scene->isReturnPressed = Ov004_ReadFriendMenuReturn();
    } else {
        if (Ov004_DoFriendChoicesFit()) {
            return;
        }
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x, y;

            Touch_GetPoint(&x, &y);
            if (y < FRIEND_MENU_TOP || y >= MENU_BOTTOM || x < 46 || x >= 210) {
                return;
            }
            if (scene->choice == ROW_AT(y)) {
                return;
            }
            if (!Touch_IsReleased()) {
                return;
            }
            Ov004_TakeBackFriendMenu();
        } else {
            if (!(gKeys.pressed & KEY_B)) {
                return;
            }
            Ov004_TakeBackFriendMenu();
        }
    }
}
