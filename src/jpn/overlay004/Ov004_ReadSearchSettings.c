#include "../game/ov004_core.h"

/* Each setting has two values, so that both arrows do the same. */
void Ov004_ReadSearchSettings(void) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y;

    if (scene->chosen != 0) {
        return;
    }
    switch (gOv004_Dialog.state != DIALOG_CLOSED) {
    case 0:
        break;
    default:
        return;
    }
    if (scene->cursor < 0) {
        scene->cursor = 0;
    }
    scene->isCursorHidden = 0;
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetPoint(&x, &y);
        scene->isCursorHidden = 1;
        if (x >= 4 && x < 202 && y >= 8 && y < 148 && (y - 8) % 35 < 32) {
            scene->isCursorHidden = 0;
            scene->cursor = (y - 8) / 35;
            if (x < 25 || x >= 181) {
                scene->pressed = x < 33 ? -1 : 1;
                if (Touch_IsReleased() != 0) {
                    if (scene->cursor != SEARCH_LIMIT || scene->hasForbiddenCard == 0) {
                        PLAY_SOUND(SOUND_CURSOR);
                        scene->settings[scene->cursor] ^= 1;
                        Ov004_LoadSearchSettingText(scene->cursor);
                    }
                }
            }
        }
        /* the buttons "friend" and "deck" */
        if (x >= 208 && x < 253 && y >= SEARCH_TOP + SEARCH_ROW_HEIGHT &&
            y < SEARCH_TOP + SEARCH_ROWS * SEARCH_ROW_HEIGHT &&
            (y - SEARCH_TOP) % SEARCH_ROW_HEIGHT < 45) {
            scene->pressedPart = (y - SEARCH_TOP) / SEARCH_ROW_HEIGHT;
            if (Touch_IsReleased() != 0) {
                PLAY_SOUND(SOUND_DECIDE);
                scene->chosen = (y - SEARCH_TOP) / SEARCH_ROW_HEIGHT + 1;
            }
        }
        if (x >= 24 && x < 182 && y >= 150 && y < 174) {
            scene->isCursorHidden = 0;
            scene->cursor = SEARCH_SETTINGS;
            scene->pressed = 1;
            if (Touch_IsReleased() != 0) {
                PLAY_SOUND(SOUND_DECIDE);
                scene->chosen = SEARCH_MENU_SEARCH;
            }
        }
        if (x >= 224 && x < 250 && y >= 164 && y < 190) {
            scene->isReturnPressed = 1;
            if (Touch_IsReleased() != 0) {
                PLAY_SOUND(SOUND_RETURN);
                scene->isReturnPressed = 1;
                scene->step--;
                scene->transition = -256;
            }
        }
    } else {
        if (scene->cursor != 0 && (gKeys.pressed & KEY_UP)) {
            scene->cursor--;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (scene->cursor < SEARCH_SETTINGS && (gKeys.pressed & KEY_DOWN)) {
            scene->cursor++;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gKeys.pressed & (KEY_LEFT | KEY_RIGHT)) {
            if (scene->cursor == SEARCH_LIMIT && scene->hasForbiddenCard != 0) {
                return;
            }
            PLAY_SOUND(SOUND_CURSOR);
            scene->pressed = (gKeys.pressed & KEY_LEFT) ? -1 : 1;
            scene->settings[scene->cursor] ^= 1;
            Ov004_LoadSearchSettingText(scene->cursor);
        } else if (scene->cursor == SEARCH_SETTINGS && (gKeys.pressed & KEY_A)) {
            PLAY_SOUND(SOUND_DECIDE);
            scene->chosen = SEARCH_MENU_SEARCH;
        } else if (gKeys.pressed & KEY_B) {
            PLAY_SOUND(SOUND_RETURN);
            scene->isReturnPressed = 1;
            scene->step--;
            scene->transition = -256;
        }
    }
}
