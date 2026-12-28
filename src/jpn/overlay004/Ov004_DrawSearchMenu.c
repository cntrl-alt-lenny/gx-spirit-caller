#include "../game/ov004_core.h"

#define BUTTON_TOP(row) ((row) * SEARCH_ROW_HEIGHT + SEARCH_TOP)

/* Three wide buttons. While the settings are shown they are small ones at the right edge. */
void Ov004_DrawSearchMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    int right = 0;                  /* 256: they are at the edge */
    int down = 0;                   /* 256: they are below the screen */
    int i, x, y, frame, textX;

    switch (scene->step) {
    case STEP_SEARCH_OFF:
    case STEP_SEARCH_WAIT:
        return;
    case STEP_SEARCH_COMING:
        down = 256 - scene->transition;
        break;
    case STEP_SEARCH_MENU:
        if (scene->cursor >= 0 && scene->isCursorHidden == 0) {
            Ov004_DrawSearchCursor(20, BUTTON_TOP(scene->cursor), 216, 45);
        }
        break;
    case STEP_SEARCH_GOING:
        down = scene->transition;
        break;
    case STEP_SEARCH_TO_SETTINGS:
        right = scene->transition;
        if (right < 0) {
            right = -right;
        }
        break;
    case STEP_SEARCH_SETTINGS:
        right = 256;
        break;
    }
    x = ((256 - right) * 20 + right * 208) / 256;
    for (i = 0; i < SEARCH_ROWS; i++) {
        y = (down * SCREEN_HEIGHT + (256 - down) * BUTTON_TOP(i)) / 256;
        if (right == 256) {
            frame = i * 2;
        } else {
            frame = i + 6;
        }
        if (right == 0 && i == scene->cursor) {
            if (scene->pressed != 0) {
                frame = i + 9;
            }
        }
        if (right == 256 && i != 0 && i == scene->pressedPart) {
            frame = i * 2 + 1;
        }
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, x, y, 3, frame);
        if (right == 0) {
            textX = 12;
            if (scene->textWidths[i] > 128) {
                textX += (scene->textWidths[i] - 128) / 2;
            }
            Ov004_DrawSearchText(x + textX, y + 17, i, 2, 192);
        }
        /* blinks when a friend waits */
        if (i == 1 && Wifi_HasWaitingFriend() != 0 && (gSharedState.frame & 32)) {
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, x + 2, y + 2, 2, 28);
        }
    }
}
