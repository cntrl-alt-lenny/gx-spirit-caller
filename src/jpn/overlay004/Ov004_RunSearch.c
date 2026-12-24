/* JPN: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

int Ov004_RunSearch(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i;
    int away;

    scene->isReturnPressed = 0;
    scene->pressed = 0;
    gOv004_Scene.pressedPart = 0;
    switch (scene->step) {
    case STEP_SEARCH_COMING:
        scene->transition += 8;
        if (scene->transition >= 256) {
            scene->step = STEP_SEARCH_MENU;
            scene->transition = 0;
        }
        break;
    case STEP_SEARCH_MENU:
        Ov004_ShowStatusText(TEXT_SELECT_ACTION);
        Ov004_ReadSearchMenu();
        break;
    case STEP_SEARCH_GOING:
        scene->transition += 8;
        if (scene->transition >= 256) {
            scene->step = STEP_SEARCH_OFF;
            scene->transition = 0;
        }
        break;
    case STEP_SEARCH_TO_SETTINGS:
        /* from 0 to 256, and on the way back from -256 to 0 */
        scene->transition += 8;
        if (scene->transition == -64) {
            for (i = 0; i < SEARCH_ROWS; i++) {
                Ov004_LoadSearchText(i, GameText_Get(i + TEXT_SEARCH_MENU), 192);
            }
        }
        if (scene->transition == 64) {
            Ov004_LoadSearchSettingText(-1);
        }
        scene->cursor = -1;
        if (scene->transition == 0) {
            scene->step = STEP_SEARCH_MENU;
        } else if (scene->transition >= 256) {
            scene->step = STEP_SEARCH_SETTINGS;
            scene->transition = 0;
        }
        break;
    case STEP_SEARCH_SETTINGS:
        Ov004_ShowStatusText(TEXT_DUEL_SETTINGS);
        Ov004_ReadSearchSettings();
        break;
    }
    Ov004_DrawSearchMenu();
    Ov004_DrawSearchSettings();
    switch (scene->step) {
    case STEP_SEARCH_OFF:
    case STEP_SEARCH_WAIT:
        away = 256;
        break;
    case STEP_SEARCH_COMING:
        away = 256 - scene->transition;
        break;
    case STEP_SEARCH_GOING:
        away = scene->transition;
        break;
    default:
        away = 0;
        break;
    }
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 224, 164 + (away * 32) / 256, 2,
                     12 + (scene->isReturnPressed == 1));
    switch (scene->step) {
    case STEP_SEARCH_TO_SETTINGS:
        away = scene->transition;
        if (away < 0) {
            away = -away;
        }
        REG_DB_BG3OFS = SCROLL_X(-away);
        break;
    case STEP_SEARCH_SETTINGS:
        REG_DB_BG3OFS = 256;
        break;
    default:
        REG_DB_BG3OFS = 0;
        break;
    }
    Ov004_PulsePalette(DB_OBJ_PALETTE(1) + 12, &scene->cursorPalette[12], 4, 0x00600100);
    return 0;
}
