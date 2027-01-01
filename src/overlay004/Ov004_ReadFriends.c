#include "game/ov004_core.h"

#define SHOWN_HEIGHT 160

/* Fills the rows from the friends that are connected, and reads the stylus and the keys. */
void Ov004_ReadFriends(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isAnyone = 0;
    int i;
    int x, y, startX, startY;

    scene->pressed = 0;
    scene->isReturnPressed = 0;
    scene->pressedRow = -1;
    if (scene->slide >= 256 || scene->chosen >= 0) {
        return;
    }
    scene->requestFrames = 0;
    scene->scroll = scene->scroll < 0 ? 0 : scene->scroll;
    for (i = 0; i < MAX_ROWS; i++) {
        if (Ov004_GetFriend(i, 0)) {
            int rows = scene->rows;

            if (rows <= i + 1) {
                rows = i + 1;
            }
            scene->rows = rows;
            scene->scrollBar.total = rows * (ROW_HEIGHT / SCROLL_STEP);
            isAnyone = 1;
        }
    }
    if (isAnyone) {
        Ov004_ShowFriendsStatus(STATUS_SELECT);
    } else {
        Ov004_ShowFriendsStatus(STATUS_SEARCHING);
    }
    for (i = 0; i < LIST_ROWS; i++) {
        int row = (scene->scroll - 8) / ROW_HEIGHT + i;

        Ov004_GetFriend(row, &scene->list[row % LIST_ROWS]);
    }
    Ov000_SetScrollBarActive(&scene->scrollBar, scene->rows >= 4);
    if (scene->slide != 0) {
        return;
    }
    Ov000_UpdateScrollBar(&scene->scrollBar);
    scene->scroll = Ov000_GetScrollValue(&scene->scrollBar) * SCROLL_STEP;
    if (Touch_IsHeld() || Touch_IsReleased()) {
        Touch_GetStartPoint(&startX, &startY);
        Touch_GetPoint(&x, &y);
        if (startX >= 0 && startX < 236 && y >= 32 && startY >= 32) {
            int listY = scene->scroll + y - 32;
            int rowY = listY % ROW_HEIGHT;
            int row = listY / ROW_HEIGHT;
            int slot;
            u32 kind;

            if (rowY >= 46) {
                scene->isCursorHidden = 1;
            }
            scene->cursor = row;
            slot = row % 4;         /* a mistake of the original: the slots go by LIST_ROWS, 5 */
            kind = scene->drawn[slot].kind;
            if (kind == ROW_OLD_GAME || kind == ROW_FREE || kind >= ROW_FIRST_CARD) {
                scene->pressedRow = slot;
                if (Touch_IsReleased()) {
                    Ov004_ChooseFriend(row);
                }
            }
        }
    } else if (gKeys.pressed & KEY_A) {
        int row = scene->cursor;

        if (row < 0) {
            scene->pressed = 1;
            Ov004_SwitchFriendsWaiting();
        } else if (row * ROW_HEIGHT >= scene->scroll &&
                   (row + 1) * ROW_HEIGHT <= scene->scroll + SHOWN_HEIGHT &&
                   Ov004_GetFriend(row, 0)) {
            u32 kind;
            int slot;

            row = scene->cursor;
            slot = row % 4;         /* as above */
            scene->pressedRow = slot;
            kind = scene->drawn[slot].kind;
            if (kind == ROW_OLD_GAME || kind == ROW_FREE || kind >= ROW_FIRST_CARD) {
                Ov004_ChooseFriend(row);
            }
        }
    } else {
        int friends = 0;
        int last = 0;

        for (i = 0; i < scene->rows; i++) {
            if (Ov004_GetFriend(i, 0)) {
                last = i;
                friends++;
            }
        }
        if (friends == 0) {
            scene->cursor = -1;
        }
        if (gKeys.repeated & KEY_UP) {
            int row = scene->cursor;

            if (row == 0) {
                scene->cursor = -1;
            } else {
                scene->cursor = -1;
                for (i = row - 1; i >= 0; i--) {
                    if (Ov004_GetFriend(i, 0)) {
                        int top = i * ROW_HEIGHT;
                        int scroll = scene->scroll;

                        scene->cursor = i;
                        if (top < scroll) {
                            scene->scroll = top;
                        } else if ((i + 1) * ROW_HEIGHT > scroll + SHOWN_HEIGHT) {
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
                if (Ov004_GetFriend(i, 0)) {
                    int top = i * ROW_HEIGHT;
                    int scroll = scene->scroll;

                    scene->cursor = i;
                    if (top < scroll) {
                        scene->scroll = top;
                    } else if ((i + 1) * ROW_HEIGHT > scroll + SHOWN_HEIGHT) {
                        scene->scroll = top - (SHOWN_HEIGHT - ROW_HEIGHT);
                    }
                    Ov000_SetScrollValue(&scene->scrollBar, scene->scroll / SCROLL_STEP);
                    PLAY_SOUND(SOUND_CURSOR);
                    break;
                }
            }
        } else if (friends == 1 && scene->cursor >= 0) {
            scene->cursor = last;
        }
    }
    scene->pressed |= Ov004_ReadFriendsWaitButton();
    scene->isReturnPressed = Ov004_ReadFriendsReturn();
}
