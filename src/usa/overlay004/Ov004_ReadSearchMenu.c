#include "../game/ov004_core.h"

void Ov004_ReadSearchMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y;
    int fromTop;

    if (scene->chosen) {
        return;
    }
    if ((gOv004_Dialog.state ? 1 : 0) != 0) {
        return;
    }
    if (scene->cursor < 0) {
        scene->cursor = 0;
    }
    scene->isCursorHidden = 0;
    if (Touch_IsHeld() || Touch_IsReleased()) {
        Touch_GetPoint(&x, &y);
        scene->isCursorHidden = 1;
        if (x >= 20 && x < 236 && y >= SEARCH_TOP &&
            y < SEARCH_TOP + SEARCH_ROWS * SEARCH_ROW_HEIGHT) {
            fromTop = y - SEARCH_TOP;
            if (fromTop % SEARCH_ROW_HEIGHT < 45) {
                scene->isCursorHidden = 0;
                scene->cursor = fromTop / SEARCH_ROW_HEIGHT;
                scene->pressed = 1;
                if (Touch_IsReleased()) {
                    PLAY_SOUND(SOUND_DECIDE);
                    if (scene->cursor == 0) {
                        scene->step = STEP_SEARCH_TO_SETTINGS;
                    } else {
                        scene->chosen = scene->cursor + 1;
                    }
                }
            }
        }
        if (x >= 224 && x < 250 && y >= 164 && y < 190) {
            scene->isReturnPressed = 1;
            if (Touch_IsReleased()) {
                PLAY_SOUND(SOUND_RETURN);
                scene->cursor = -1;
                scene->chosen = -1;
            }
        }
    } else {
        if (scene->cursor != 0 && (gKeys.pressed & KEY_UP)) {
            --scene->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (scene->cursor < SEARCH_ROWS - 1 && (gKeys.pressed & KEY_DOWN)) {
            ++scene->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gKeys.pressed & KEY_A) {
            PLAY_SOUND(SOUND_DECIDE);
            if (scene->cursor == 0) {
                scene->step = STEP_SEARCH_TO_SETTINGS;
            } else {
                scene->chosen = scene->cursor + 1;
            }
        } else if (gKeys.pressed & KEY_B) {
            PLAY_SOUND(SOUND_RETURN);
            scene->cursor = -1;
            scene->isReturnPressed = 1;
            scene->chosen = -1;
        }
    }
}
