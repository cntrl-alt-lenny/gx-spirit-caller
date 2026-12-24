#include "../game/ov004_core.h"

void Ov004_DrawSearchSettings(void) {
    ConnectScene *scene = &gOv004_Scene;
    int left;
    int *textWidths;
    int away = 0;
    int x, y, arrowY, i, frame;

    switch (scene->step) {
    case STEP_SEARCH_TO_SETTINGS:
        away = scene->transition;
        if (away < 0) {
            away = -away;
        }
        away = 256 - away;
        break;
    case STEP_SEARCH_SETTINGS:
        if (scene->isCursorHidden == 0) {
            if (scene->cursor < SEARCH_SETTINGS) {
                Ov004_DrawSearchCursor(4, scene->cursor * 35 + 8, 198, 32);
            } else {
                Ov004_DrawSearchCursor(24, 150, 158, 24);
            }
        }
        break;
    default:
        return;
    }
    if (away >= 192) {
        return;
    }
    left = 5 - away;
    x = 39 - away;
    for (i = 0, y = 10, arrowY = 9; i < SEARCH_SETTINGS; y += 35, arrowY += 35, i++) {
        Ov004_DrawSearchText(x, y, i, 2, 128);
        Ov004_DrawSearchText(x, y + 16, i + SEARCH_SETTINGS + 1, 3, 128);
        frame = scene->settings[i] + ((i + (i > 0)) * 2 + 18);
        if (i == SEARCH_WORLD) {
            if (scene->settings[i] != 0) {
                frame = 20;
            } else {
                frame = gSharedState.version + 21;
            }
        }
        /* an icon at each end of the text */
        textWidths = (int *)scene + (u32)i + SCENE_WORD(textWidths);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB,
                         x + 48 - textWidths[SEARCH_SETTINGS + 1] / 2, y + 13, 2, frame);
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB,
                         x + 64 + textWidths[SEARCH_SETTINGS + 1] / 2, y + 13, 2, frame);
        if (i == scene->cursor && scene->pressed != 0) {
            if (scene->pressed < 0) {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, left, arrowY, 2, 14);
            } else {
                Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 182 - away, arrowY, 2, 15);
            }
        }
        if (i == SEARCH_LIMIT && scene->hasForbiddenCard != 0) {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, left, arrowY, 2, 16);
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 182 - away, arrowY, 2, 16);
        }
    }
    if (scene->cursor == SEARCH_SETTINGS && scene->pressed != 0) {
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 25, 151, 2, 17);
    }
    Ov004_DrawSearchText(x, 156, SEARCH_SETTINGS, 2, 128);
}
