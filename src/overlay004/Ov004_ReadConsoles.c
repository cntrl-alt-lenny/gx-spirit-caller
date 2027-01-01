#include "game/ov004_core.h"

#define SHOWN_HEIGHT 160

/* Fills the rows from the consoles that were found, and reads the stylus and the keys. */
void Ov004_ReadConsoles(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i, j;
    int x, y, startX, startY;

    scene->pressed = 0;
    scene->isReturnPressed = 0;
    scene->pressedRow = -1;
    if (scene->slide >= 256) {
        return;
    }
    i = scene->rows;
    scene->requestFrames = 0;
    j = 0;
    if (scene->scroll >= 0) {
        j = scene->scroll;
    }
    scene->scroll = j;
    for (; i < MAX_ROWS; i++) {
        if (Ov004_GetConsole(i, 0)) {
            int rows = scene->rows > i + 1 ? scene->rows : i + 1;

            scene->rows = rows;
            scene->scrollBar.total = rows * (ROW_HEIGHT / SCROLL_STEP);
        }
    }
    for (i = 0; i < LIST_ROWS; i++) {
        j = (scene->scroll - 8) / ROW_HEIGHT + i;
        Ov004_GetConsole(j, &scene->list[j % LIST_ROWS]);
    }
    Ov000_SetScrollBarActive(&scene->scrollBar, scene->rows >= 4 ? 1 : 0);
    if (scene->slide != 0) {
        return;
    }
    Ov000_UpdateScrollBar(&scene->scrollBar);
    scene->scroll = Ov000_GetScrollValue(&scene->scrollBar) * SCROLL_STEP;
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetStartPoint(&startX, &startY);
        Touch_GetPoint(&x, &y);
        if (startX >= 0 && startX < 236 && y >= 32 && startY >= 32) {
            int listY = scene->scroll + y - 32;
            int row = listY / ROW_HEIGHT;
            int rowY = listY % ROW_HEIGHT;

            if (rowY >= 46) {
                scene->isCursorHidden = 1;
            }
            scene->cursor = row;
            j = row % 4;            /* a mistake of the original: the slots go by LIST_ROWS, 5 */
            if (scene->drawn[j].kind == ROW_OLD_GAME || scene->drawn[j].kind == ROW_FREE ||
                scene->drawn[j].kind >= ROW_FIRST_CARD) {
                scene->pressedRow = j;
                if (Touch_IsReleased() != 0) {
                    Ov004_ChooseConsole(row);
                }
            }
        }
    } else if (gKeys.pressed & KEY_A) {
        i = scene->cursor;
        if (i < 0) {
            scene->pressed = 1;
            Ov004_SwitchConsolesWaiting();
        } else if (i * ROW_HEIGHT >= scene->scroll &&
                   (i + 1) * ROW_HEIGHT <= scene->scroll + SHOWN_HEIGHT &&
                   Ov004_GetConsole(i, 0)) {
            i = scene->cursor;
            j = i % 4;              /* as above */
            scene->pressedRow = j;
            if (scene->drawn[j].kind == ROW_OLD_GAME || scene->drawn[j].kind == ROW_FREE ||
                scene->drawn[j].kind >= ROW_FIRST_CARD) {
                Ov004_ChooseConsole(i);
            }
        }
    } else {
        int consoles = 0, last = 0;

        for (i = 0; i < scene->rows; i++) {
            if (Ov004_GetConsole(i, 0)) {
                last = i;
                consoles++;
            }
        }
        if (consoles == 0) {
            scene->cursor = -1;
        }
        if (gKeys.repeated & KEY_UP) {
            i = scene->cursor;
            if (i == 0) {
                scene->cursor = -1;
            } else {
                scene->cursor = -1;
                for (j = i - 1; j >= 0; j--) {
                    if (Ov004_GetConsole(j, 0)) {
                        int top = j * ROW_HEIGHT;

                        scene->cursor = j;
                        if (top < scene->scroll) {
                            scene->scroll = top;
                        } else if ((j + 1) * ROW_HEIGHT > scene->scroll + SHOWN_HEIGHT) {
                            scene->scroll = top - (SHOWN_HEIGHT - ROW_HEIGHT);
                        }
                        Ov000_SetScrollValue(&scene->scrollBar, scene->scroll / SCROLL_STEP);
                        PLAY_SOUND(SOUND_CURSOR);
                        break;
                    }
                }
            }
        } else if (gKeys.repeated & KEY_DOWN) {
            for (i = scene->cursor + 1; i < scene->rows; i++) {
                if (Ov004_GetConsole(i, 0)) {
                    int top = i * ROW_HEIGHT;

                    scene->cursor = i;
                    if (top < scene->scroll) {
                        scene->scroll = top;
                    } else if ((i + 1) * ROW_HEIGHT > scene->scroll + SHOWN_HEIGHT) {
                        scene->scroll = top - (SHOWN_HEIGHT - ROW_HEIGHT);
                    }
                    Ov000_SetScrollValue(&scene->scrollBar, scene->scroll / SCROLL_STEP);
                    PLAY_SOUND(SOUND_CURSOR);
                    break;
                }
            }
        } else if (consoles == 1 && scene->cursor >= 0) {
            scene->cursor = last;
        }
    }
    scene->pressed |= Ov004_ReadConsolesWaitButton();
    scene->isReturnPressed = Ov004_ReadConsolesReturn();
}
